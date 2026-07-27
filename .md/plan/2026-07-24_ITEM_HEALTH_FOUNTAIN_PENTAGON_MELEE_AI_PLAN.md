Session - 후속: 3클라 로딩 시간차에도 첫 권위 스냅샷 전 게임 화면·입력·카메라를 열지 않고, 전원이 우물 오각형 권위 좌표에서 첫 프레임을 시작하게 한다.
좌표: 서버 권위 초기 스폰·Loading→InGame 배리어·첫 Snapshot 표시 경계 · 축: C7 권위·상태 정합성, C8 Release 실기 검증
관련: `2026-07-24_ITEM_HEALTH_FOUNTAIN_PENTAGON_MELEE_AI_RESULT.md`, `.md/plan/2026-07-19_RELEASE_AUTHENTICATED_ACCOUNT_REPLAY_E2E_PLAN.md`

# 2026-07-24 아이템 체력 동기화 + 우물 오각형 스폰 + 근접 AI 공격 계약 계획서

## 1. 결정 기록

```text
① 문제·제약: BuyItem 뒤 StatSystem은 hpMax만 올려 full HP도 1000/1400처럼 만든다. 스폰은 포탑 기준 직선이고 nav 초기화 전 stageSpawn도 fallback으로 버린다. 근접 AI는 raw 공격 사거리 1.5로 선검사하지만 권위 executor/AttackChase는 양쪽 반경을 더한 3.0을 쓴다.
② 직진 해법·실패: UI 비율 보정은 서버 truth를 숨기므로 금지한다. 스폰/서버 오브젝트 생성 순서 교환은 후속 초기화 전제를 흔드므로 채택하지 않는다. Fiora/Yone aggression은 1.2/1.1로 Sylas 1.05보다 이미 높아 수치 상향은 1.55 이동 충돌 경계와 1.5 AI 선검사의 교착을 해결하지 못한다.
③ 메커니즘: 살아 있는 유닛은 양의 max-HP 증가분을 current에도 더해 잃은 체력 절대량을 보존하고 dead는 0을 유지한다. Map11 우물 중심에서 2π/5·반지름 4.0으로 배치한다. 공용 effective basic-attack range query로 AI/Executor/AttackChase의 중심거리 계약을 통일한다.
④ 대조: 스냅샷/클라이언트 체력바와 챔피언별 aggression JSON은 고치지 않는다. HealthComponent와 공용 gameplay radius가 truth다. AI는 GameCommand만 만들고 executor가 최종 판정한다. 기존 Sylas smoke 전용 스폰 예외는 유지한다.
⑤ 이관: StageData에는 fountain center/radius가 없어 이번에는 Map11 좌표를 명시한다. 맵 교체 때 StageData 스키마로 승격한다. 반지름 4.0과 Yone/Fiora/Sylas 체감은 Release 화면·AI trace로 최종 판독한다.
예산: 바닥 70%=권위 상태·공용 공격 사거리·스폰 수정과 회귀 probe/Release build, 천장 30%=1서버·3클라이언트에서 체력바·5인 대형·근접 AI 교전 증거를 얻는다.
```

## 2. 반영해야 하는 코드

### 2-1. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/Stat/StatSystem.cpp`

`ApplyRuntimeModifiers` 끝의 기존 `HealthComponent` 블록:

```cpp
    if (world.HasComponent<HealthComponent>(entity))
    {
        auto& hp = world.GetComponent<HealthComponent>(entity);
        hp.fMaximum = stat.hpMax;
        if (hp.fCurrent > hp.fMaximum)
            hp.fCurrent = hp.fMaximum;
        hp.bIsDead = (hp.fCurrent <= 0.f);
    }
```

아래로 교체:

```cpp
    if (world.HasComponent<HealthComponent>(entity))
    {
        auto& hp = world.GetComponent<HealthComponent>(entity);
        const f32_t previousMaximum = hp.fMaximum;
        hp.fMaximum = stat.hpMax;
        if (!hp.bIsDead &&
            hp.fCurrent > 0.f &&
            hp.fMaximum > previousMaximum)
        {
            hp.fCurrent += hp.fMaximum - previousMaximum;
        }
        if (hp.fCurrent > hp.fMaximum)
            hp.fCurrent = hp.fMaximum;
        hp.bIsDead = (hp.fCurrent <= 0.f);

        if (world.HasComponent<ChampionComponent>(entity))
        {
            auto& champion = world.GetComponent<ChampionComponent>(entity);
            champion.hp = hp.fCurrent;
            champion.maxHp = hp.fMaximum;
        }
    }
```

의도:

- full HP 구매자는 늘어난 최대 체력만큼 현재 체력도 늘어 full 상태를 유지한다.
- 피격 상태 구매자는 잃은 체력의 절대량을 유지한다.
- 사망 상태는 max HP만 갱신되고 current HP 0을 유지해 부활하지 않는다.
- `SnapshotBuilder -> SnapshotApplier -> Scene_InGame/UI_Manager`는 이미 `current/maximum`을 그대로 전달하므로 클라이언트 표시 코드는 수정하지 않는다.

### 2-2. `C:/Users/user/Desktop/Winters/Server/Private/Game/GameRoomInternal.cpp`

include 앵커:

```cpp
#include <limits>
```

아래로 교체:

```cpp
#include <cmath>
#include <limits>
```

익명 namespace의 기존 스폰 상수:

```cpp
    constexpr f32_t kDefaultStructureRadius = 1.5f;
    constexpr f32_t kStageFountainForwardFromTwin = -0.4f;
    constexpr f32_t kStageFountainSideFromTwin = -6.5f;
    constexpr f32_t kStageFountainSlotSpacing = 3.f;
```

아래로 교체:

```cpp
    constexpr f32_t kDefaultStructureRadius = 1.5f;
    constexpr f32_t kStageBlueFountainCenterX = 6.045763f;
    constexpr f32_t kStageBlueFountainCenterZ = -0.473762f;
    constexpr f32_t kStageRedFountainCenterX = 203.158859f;
    constexpr f32_t kStageRedFountainCenterZ = -0.360624f;
    constexpr f32_t kStageFountainFormationRadius = 4.f;
    constexpr f32_t kFullCircleRadians = 6.28318530718f;
```

`TryResolveStageFountainSpawn` 전체:

```cpp
bool_t TryResolveStageFountainSpawn(
    const Winters::Map::StageData& stage,
    u8_t slotId,
    eTeam team,
    Vec3& outSpawn)
{
    StageBaseAnchors anchors{};
    if (!TryResolveStageBaseAnchors(stage, team, anchors))
        return false;

    const Vec3 forward = WintersMath::NormalizeXZ(
        Vec3{
            anchors.twinCenter.x - anchors.nexus.x,
            0.f,
            anchors.twinCenter.z - anchors.nexus.z
        },
        Vec3{ 1.f, 0.f, 0.f },
        std::numeric_limits<f32_t>::epsilon());
    const Vec3 right{ -forward.z, 0.f, forward.x };
    const f32_t slotOffset =
        kStageFountainForwardFromTwin +
        static_cast<f32_t>(slotId % 5u) * kStageFountainSlotSpacing;

    outSpawn = Vec3{
        anchors.twinCenter.x + forward.x * slotOffset + right.x * kStageFountainSideFromTwin,
        1.f,
        anchors.twinCenter.z + forward.z * slotOffset + right.z * kStageFountainSideFromTwin
    };
    return true;
}
```

아래로 교체:

```cpp
bool_t TryResolveStageFountainSpawn(
    const Winters::Map::StageData& stage,
    u8_t slotId,
    eTeam team,
    Vec3& outSpawn)
{
    StageBaseAnchors anchors{};
    if (!TryResolveStageBaseAnchors(stage, team, anchors))
        return false;

    const Vec3 forward = WintersMath::NormalizeXZ(
        Vec3{
            anchors.twinCenter.x - anchors.nexus.x,
            0.f,
            anchors.twinCenter.z - anchors.nexus.z
        },
        Vec3{ 1.f, 0.f, 0.f },
        std::numeric_limits<f32_t>::epsilon());
    const Vec3 right{ -forward.z, 0.f, forward.x };
    const Vec3 fountainCenter = team == eTeam::Red
        ? Vec3{ kStageRedFountainCenterX, 1.f, kStageRedFountainCenterZ }
        : Vec3{ kStageBlueFountainCenterX, 1.f, kStageBlueFountainCenterZ };
    const f32_t slotAngle =
        kFullCircleRadians * static_cast<f32_t>(slotId % 5u) / 5.f;
    const f32_t forwardOffset =
        kStageFountainFormationRadius * std::cos(slotAngle);
    const f32_t rightOffset =
        kStageFountainFormationRadius * std::sin(slotAngle);

    outSpawn = Vec3{
        fountainCenter.x +
            forward.x * forwardOffset +
            right.x * rightOffset,
        fountainCenter.y,
        fountainCenter.z +
            forward.z * forwardOffset +
            right.z * rightOffset
    };
    return true;
}
```

근거:

- Map11 원본의 `__Spawn_T1(394, 461)`, `__Spawn_T2(14340, 14391)`를 현재 stage 변환식 `(x+z, x-z) * 0.01 * sqrt(0.5)`에 넣은 우물 중심이다.
- 반지름 4.0이면 오각형 인접점 거리는 약 4.70으로 `ChampionGameplayDefs`의 공간 반경 0.75 두 개보다 충분히 크다.
- `Data/Stage1.navgrid`에서 위 공식의 양 팀 10개 위치를 반경 0.75 샘플로 확인했고 모두 walkable이다.

### 2-3. `C:/Users/user/Desktop/Winters/Server/Private/Game/GameRoomSpawn.cpp`

`GetSpawnPositionForLobbySlot`의 stage spawn 성공 블록:

```cpp
        if (TryResolveStageFountainSpawn(
            stage,
            slot.slotId,
            static_cast<eTeam>(slot.team),
            stageSpawn))
        {
            Vec3 walkableStageSpawn = stageSpawn;
            if (TryResolveServerWalkablePosition(
                stageSpawn,
                kStageChampionSpawnWalkableSearchRadius,
                walkableStageSpawn))
            {
                return walkableStageSpawn;
            }
        }
```

아래로 교체:

```cpp
        if (TryResolveStageFountainSpawn(
            stage,
            slot.slotId,
            static_cast<eTeam>(slot.team),
            stageSpawn))
        {
            Vec3 walkableStageSpawn = stageSpawn;
            if (TryResolveServerWalkablePosition(
                stageSpawn,
                kStageChampionSpawnWalkableSearchRadius,
                walkableStageSpawn))
            {
                return walkableStageSpawn;
            }
            if (!m_pNavGrid && !m_pPathNavGrid)
                return stageSpawn;
        }
```

의도:

- 현재 `ApplyLobbyAuthorityResult`는 `SpawnChampionsFromLobby` 뒤에 `SpawnServerGameplayObjects`를 호출하므로 최초 스폰 시 nav 포인터가 없다.
- 이때 검증 전 stage 위치를 fallback으로 버리지 않는다.
- 서버 오브젝트/nav 생성 뒤 기존 `SanitizeServerMoversOnNavGrid`가 실제 보행 지점과 `RespawnComponent::spawnPos`를 함께 보정한다.
- nav가 이미 있는데도 해석에 실패한 경우에는 기존 shared fallback을 유지한다.

### 2-4. 공용 effective basic-attack range 계약

#### 2-4-1. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/GameplayStateQuery/GameplayStateQuery.h`

기존 선언:

```cpp
    f32_t ResolveGameplayRadius(CWorld& world, EntityID entity);
```

아래로 교체:

```cpp
    f32_t ResolveGameplayRadius(CWorld& world, EntityID entity);
    f32_t ResolveEffectiveBasicAttackRange(
        CWorld& world,
        EntityID source,
        EntityID target,
        f32_t attackRange);
```

#### 2-4-2. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/GameplayStateQuery/GameplayStateQuery.cpp`

기존 코드:

```cpp
    f32_t ResolveGameplayRadius(CWorld& world, EntityID entity)
    {
        if (entity != NULL_ENTITY && world.HasComponent<SpatialAgentComponent>(entity))
            return (std::max)(0.2f, world.GetComponent<SpatialAgentComponent>(entity).radius);
        if (entity != NULL_ENTITY && world.HasComponent<ChampionComponent>(entity))
            return 1.2f;
        if (entity != NULL_ENTITY &&
            (world.HasComponent<MinionComponent>(entity) ||
                world.HasComponent<MinionStateComponent>(entity)))
        {
            return 0.5f;
        }
        if (entity != NULL_ENTITY && world.HasComponent<StructureComponent>(entity))
            return 1.5f;
        if (entity != NULL_ENTITY && world.HasComponent<JungleComponent>(entity))
            return 1.25f;
        return 0.5f;
    }
```

아래에 추가:

```cpp
    f32_t ResolveEffectiveBasicAttackRange(
        CWorld& world,
        EntityID source,
        EntityID target,
        f32_t attackRange)
    {
        return (std::max)(0.f, attackRange) +
            ResolveGameplayRadius(world, source) +
            ResolveGameplayRadius(world, target);
    }
```

이 함수는 공격자·대상의 중심거리 판정을 위한 유일한 반경 합성식이다. 공격 애니메이션이나 투사체 사거리를 바꾸지 않고 기존 executor truth를 이름 있는 공용 query로 승격한다.
콤보가 저마다 authored한 `ChampionAIComboStep::maxRange`(세 챔피언의 해당 BA step은 1.75)는 별도 정책 상한으로 유지되며, 이 helper는 그 상한을 넓히지 않는다.

### 2-5. 공용 사거리 query 소비자 통일

#### 2-5-1. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`

`HandleBasicAttack`의 기존 effective range 계산:

```cpp
    const f32_t effectiveRange =
        range +
        GameplayStateQuery::ResolveGameplayRadius(world, cmd.issuerEntity) +
        GameplayStateQuery::ResolveGameplayRadius(world, cmd.targetEntity);
```

아래로 교체:

```cpp
    const f32_t effectiveRange =
        GameplayStateQuery::ResolveEffectiveBasicAttackRange(
            world,
            cmd.issuerEntity,
            cmd.targetEntity,
            range);
```

#### 2-5-2. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/AttackChase/AttackChaseSystem.cpp`

기존 fallback 계산:

```cpp
        const f32_t effectiveRange = (chase.effectiveRange > 0.f)
            ? chase.effectiveRange
            : ResolveAttackRange(world, entity) +
                GameplayStateQuery::ResolveGameplayRadius(world, entity) +
                GameplayStateQuery::ResolveGameplayRadius(world, chase.target);
```

아래로 교체:

```cpp
        const f32_t effectiveRange = (chase.effectiveRange > 0.f)
            ? chase.effectiveRange
            : GameplayStateQuery::ResolveEffectiveBasicAttackRange(
                world,
                entity,
                chase.target,
                ResolveAttackRange(world, entity));
```

#### 2-5-3. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`

`EmitBasicAttackCommand`의 기존 raw range 선검사:

```cpp
        const f32_t attackRange = ResolveAttackRange(world, self, tc, champion);
        if (attackRange > 0.f &&
            WintersMath::DistanceSqXZ(selfPos, targetPos) > attackRange * attackRange)
        {
            SetChampionAIBlockReason(ai, eChampionAIDecisionBlockReason::TargetOutOfRange);
            return false;
        }
```

아래로 교체:

```cpp
        const f32_t attackRange = ResolveAttackRange(world, self, tc, champion);
        const f32_t effectiveRange =
            GameplayStateQuery::ResolveEffectiveBasicAttackRange(
                world,
                self,
                target,
                attackRange);
        if (attackRange > 0.f &&
            WintersMath::DistanceSqXZ(selfPos, targetPos) >
                effectiveRange * effectiveRange)
        {
            SetChampionAIBlockReason(ai, eChampionAIDecisionBlockReason::TargetOutOfRange);
            return false;
        }
```

근거:

- Fiora/Yone/Sylas의 raw 기본 공격 사거리는 1.5, 공간 반경은 각각 0.75다.
- `MoveSystem::IsCandidateClear`는 적과 `0.75 + 0.75 + 0.05 = 1.55` 중심거리에서 더 접근하지 못하게 한다.
- 기존 AI 선검사는 1.55에서 영원히 실패하지만 executor와 AttackChase의 유효 사거리는 `1.5 + 0.75 + 0.75 = 3.0`이다.
- Sylas는 E2/W로 안쪽에 들어갈 수 있어 상대적으로 적극적으로 보일 수 있으나, Fiora/Yone combo의 BA 단계는 `EmitBasicAttackCommand` 실패 후 같은 step에 남아 무명령 고착할 수 있다.
- profile aggression(Fiora 1.2, Yone 1.1, Sylas 1.05)은 이미 소극성 순서와 반대라 이번에는 조절하지 않는다.

### 2-6. `C:/Users/user/Desktop/Winters/Tools/SimLab/main.cpp`

#### 2-6-1. 아이템 체력 불변식

`RunItemMoveSpeedScaleProbe` 끝의 기존 PASS 출력 바로 위:

```cpp
        std::printf(
            "[SimLab][ItemCoreStats] PASS: purchase path + core stat matrix + move scaling\n");
        return true;
```

아래로 교체:

```cpp
        struct HealthPurchaseCase
        {
            f32_t missingHealth = 0.f;
            bool_t bDead = false;
            const char* pLabel = nullptr;
        };

        static constexpr HealthPurchaseCase kHealthCases[] =
        {
            { 0.f, false, "full" },
            { 125.f, false, "wounded" },
            { 0.f, true, "dead" },
        };

        for (u32_t caseIndex = 0u;
            caseIndex < static_cast<u32_t>(
                sizeof(kHealthCases) / sizeof(kHealthCases[0]));
            ++caseIndex)
        {
            const HealthPurchaseCase& testCase = kHealthCases[caseIndex];
            CWorld world;
            DeterministicRng rng(0x306500u + caseIndex);
            EntityIdMap entityMap;
            FlatWalkable walkable;
            auto executor = CDefaultCommandExecutor::Create();
            const EntityID championEntity = SpawnChampion(
                world,
                entityMap,
                eChampion::ASHE,
                static_cast<u8_t>(eTeam::Blue),
                0u);

            CStatSystem::Execute(
                world,
                ServerData::GetLoLGameplayDefinitionPack());
            auto& health =
                world.GetComponent<HealthComponent>(championEntity);
            auto& champion =
                world.GetComponent<ChampionComponent>(championEntity);
            const f32_t baselineMaximum = health.fMaximum;
            health.fCurrent =
                baselineMaximum - testCase.missingHealth;
            health.bIsDead = false;
            champion.hp = health.fCurrent;
            champion.maxHp = health.fMaximum;

            world.GetComponent<GoldComponent>(championEntity).amount = 10000u;
            GameCommand buyItem{};
            buyItem.kind = eCommandKind::BuyItem;
            buyItem.issuerEntity = championEntity;
            buyItem.itemId = 3065u;
            buyItem.sequenceNum = caseIndex + 1u;
            TickContext tc = MakeProbeTickContext(
                caseIndex + 1u,
                rng,
                entityMap,
                walkable);
            executor->ExecuteCommand(world, tc, buyItem);
            const InventoryComponent& inventory =
                world.GetComponent<InventoryComponent>(championEntity);
            const StatComponent& dirtyStat =
                world.GetComponent<StatComponent>(championEntity);
            if (inventory.count != 1u ||
                inventory.itemIds[0] != buyItem.itemId ||
                !dirtyStat.bDirty)
            {
                std::printf(
                    "[SimLab][ItemHealth] FAIL: purchase path label=%s count=%u slot0=%u dirty=%u\n",
                    testCase.pLabel,
                    static_cast<u32_t>(inventory.count),
                    static_cast<u32_t>(inventory.itemIds[0]),
                    dirtyStat.bDirty ? 1u : 0u);
                return false;
            }

            if (testCase.bDead)
            {
                health.fCurrent = 0.f;
                health.bIsDead = true;
                champion.hp = 0.f;
            }

            CStatSystem::Execute(
                world,
                ServerData::GetLoLGameplayDefinitionPack());
            constexpr f32_t kExpectedHealthDelta = 400.f;
            const f32_t expectedMaximum =
                baselineMaximum + kExpectedHealthDelta;
            const f32_t expectedCurrent = testCase.bDead
                ? 0.f
                : expectedMaximum - testCase.missingHealth;
            const StatComponent& stat =
                world.GetComponent<StatComponent>(championEntity);
            if (std::fabs(stat.hpMax - expectedMaximum) > 0.001f ||
                std::fabs(health.fMaximum - expectedMaximum) > 0.001f ||
                std::fabs(health.fCurrent - expectedCurrent) > 0.001f ||
                health.bIsDead != testCase.bDead ||
                std::fabs(champion.maxHp - health.fMaximum) > 0.001f ||
                std::fabs(champion.hp - health.fCurrent) > 0.001f)
            {
                std::printf(
                    "[SimLab][ItemHealth] FAIL: label=%s statMax=%.3f hp=%.3f/%.3f champion=%.3f/%.3f dead=%u\n",
                    testCase.pLabel,
                    stat.hpMax,
                    health.fCurrent,
                    health.fMaximum,
                    champion.hp,
                    champion.maxHp,
                    health.bIsDead ? 1u : 0u);
                return false;
            }
        }

        std::printf(
            "[SimLab][ItemCoreStats] PASS: purchase path + core stat matrix + move scaling + health invariants\n");
        return true;
```

#### 2-6-2. 근접 AI 기본 공격 사거리 계약

기존 코드:

```cpp
    bool_t RunChampionAIAggressionTraceProbe()
```

아래로 교체:

```cpp
    bool_t RunMeleeBasicAttackRangeContractProbe()
    {
        static constexpr eChampion kMeleeChampions[] =
        {
            eChampion::FIORA,
            eChampion::SYLAS,
            eChampion::YONE,
        };
        constexpr f32_t kStableMeleeCenterDistance = 1.60f;

        for (u32_t championIndex = 0u;
            championIndex < static_cast<u32_t>(
                sizeof(kMeleeChampions) / sizeof(kMeleeChampions[0]));
            ++championIndex)
        {
            const eChampion meleeChampion = kMeleeChampions[championIndex];
            const ChampionAIComboPlan& combo =
                GetChampionAIComboPlan(meleeChampion);
            if (combo.stepCount <= 3u ||
                combo.steps[3].slot !=
                    static_cast<u8_t>(eSkillSlot::BasicAttack))
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: champion=%u combo step 3 is not BA\n",
                    static_cast<u32_t>(meleeChampion));
                return false;
            }

            CWorld world;
            DeterministicRng rng(2026072401ull + championIndex);
            EntityIdMap entityMap;
            FlatWalkable walkable;
            auto executor = CDefaultCommandExecutor::Create();
            const EntityID bot = SpawnChampion(
                world,
                entityMap,
                meleeChampion,
                static_cast<u8_t>(eTeam::Blue),
                0u);
            const EntityID enemy = SpawnChampion(
                world,
                entityMap,
                eChampion::ASHE,
                static_cast<u8_t>(eTeam::Red),
                5u);
            world.GetComponent<TransformComponent>(bot).SetPosition(Vec3{});
            world.GetComponent<TransformComponent>(enemy).SetPosition(
                Vec3{ kStableMeleeCenterDistance, 0.f, 0.f });
            world.GetComponent<GoldComponent>(bot).amount = 0u;

            ChampionAIComponent meleeAI{};
            meleeAI.champion = meleeChampion;
            meleeAI.team = eTeam::Blue;
            meleeAI.difficulty = 2u;
            meleeAI.brainType = eChampionAIBrainType::PlayerLike;
            meleeAI.lane = static_cast<u8_t>(Winters::Map::eLane::Mid);
            meleeAI.activeLane = meleeAI.lane;
            meleeAI.state = eChampionAIState::LaneCombat;
            meleeAI.intent = eChampionAIIntent::AttackChampion;
            meleeAI.lockedChampion = enemy;
            meleeAI.comboTarget = enemy;
            meleeAI.comboStep = 3u;
            meleeAI.decisionTimer = 0.f;
            world.AddComponent<ChampionAIComponent>(bot, meleeAI);

            const StatComponent& stat =
                world.GetComponent<StatComponent>(bot);
            const f32_t effectiveRange =
                GameplayStateQuery::ResolveEffectiveBasicAttackRange(
                    world,
                    bot,
                    enemy,
                    stat.attackRange);
            if (!(stat.attackRange < kStableMeleeCenterDistance) ||
                effectiveRange < kStableMeleeCenterDistance)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: invalid boundary champion=%u raw=%.3f effective=%.3f\n",
                    static_cast<u32_t>(meleeChampion),
                    stat.attackRange,
                    effectiveRange);
                return false;
            }

            TickContext tc = MakeProbeTickContext(
                championIndex + 1u,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> commands;
            CChampionAISystem::Execute(world, tc, commands);
            const ChampionAIComponent& resolvedAI =
                world.GetComponent<ChampionAIComponent>(bot);
            if (commands.size() != 1u ||
                commands[0].issuerEntity != bot ||
                commands[0].targetEntity != enemy ||
                commands[0].kind != eCommandKind::BasicAttack ||
                resolvedAI.comboStep != 4u)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: champion=%u commands=%zu step=%u\n",
                    static_cast<u32_t>(meleeChampion),
                    commands.size(),
                    static_cast<u32_t>(resolvedAI.comboStep));
                return false;
            }

            const CommandExecutionResult result =
                executor->ExecuteCommand(world, tc, commands[0]);
            if (result.state != eCommandExecutionState::Accepted)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: champion=%u executor state=%u reason=%u\n",
                    static_cast<u32_t>(meleeChampion),
                    static_cast<u32_t>(result.state),
                    static_cast<u32_t>(result.reason));
                return false;
            }
        }

        std::printf(
            "[SimLab][ChampionAI][MeleeRange] PASS: Fiora/Sylas/Yone BA emit and executor share effective range\n");
        return true;
    }

    bool_t RunChampionAIAggressionTraceProbe()
```

`--ai-live-tuning-only` 분기의 기존 probe 체인:

```cpp
        const bool_t bPass = RunChampionAILiveTuningContractProbe() &&
            RunAIDebugEvidenceDecoderProbe();
```

아래로 교체:

```cpp
        const bool_t bPass = RunMeleeBasicAttackRangeContractProbe() &&
            RunChampionAILiveTuningContractProbe() &&
            RunAIDebugEvidenceDecoderProbe();
```

이 fixture의 1.60 중심거리는 raw 1.50보다 멀고, MoveSystem 충돌 하한 1.55보다 멀며, 콤보 BA 허용 거리 1.75와 authoritative effective range 3.00 안이다. 수정 전에는 명령 0개·combo step 3 고착, 수정 후에는 BA 1개·step 4·executor Accepted를 기대한다.

## 3. 검증

```text
예측:
- `Tools/Bin/Release/SimLab.exe --item-move-speed-only`는 full/wounded/dead 구매 케이스와 기존 아이템 스탯 행렬을 모두 PASS한다.
- `Tools/Bin/Release/SimLab.exe --ai-live-tuning-only`는 Fiora/Sylas/Yone를 중심거리 1.60에 둔 BA fixture에서 명령 1개, combo step 3→4, executor Accepted를 모두 PASS한다.
- Release x64 aggregate build는 스키마/공용 소스 소유권 충돌 없이 `/m:1`로 완료된다.
- Blue/Red 각각 slot 0~4는 동일 우물 중심에서 반지름 4.0, 각도 72도 간격이며 모든 점의 nav 반경 0.75 검사가 true다.
- Release 1서버·3클라이언트 입장 시 나머지 봇을 포함한 팀별 5명이 우물 안 오각형으로 보이고, 체력 아이템 구매 직후 full HP 바가 줄지 않으며 Yone/Fiora가 안정 근접거리에서 BA를 낸다.

명령:
- `git diff --check -- Shared/GameSim/Systems/Stat/StatSystem.cpp Shared/GameSim/Systems/GameplayStateQuery/GameplayStateQuery.h Shared/GameSim/Systems/GameplayStateQuery/GameplayStateQuery.cpp Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp Shared/GameSim/Systems/AttackChase/AttackChaseSystem.cpp Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp Server/Private/Game/GameRoomInternal.cpp Server/Private/Game/GameRoomSpawn.cpp Tools/SimLab/main.cpp`
- `python Tools/LoLData/Build-LoLDefinitionPack.py --root . --check`
- `python Tools/ChampionData/build_champion_game_data.py --root . --check`
- `& 'C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe' Winters.sln /p:Configuration=Release /p:Platform=x64 /m:1`
- `Tools/Bin/Release/SimLab.exe --item-move-speed-only`
- `Tools/Bin/Release/SimLab.exe --ai-live-tuning-only`
- `powershell -ExecutionPolicy Bypass -File Tools/Harness/StartReleaseAccountReplayCapture.ps1 -HumanPlayers 3 -SkipBackendBuild`
- `1..3 | ForEach-Object { Start-Process -FilePath 'C:/Users/user/Desktop/Winters/Client/Bin/Release/WintersGame.exe' -WorkingDirectory 'C:/Users/user/Desktop/Winters/Client/Bin/Release' -WindowStyle Normal }`

미검증:
- 실제 우물 렌더 메시 대비 반지름 4.0의 시각 여백은 사용자의 Release 인게임 판독이 최종 증거다.
- 실제 full match에서 Fiora의 0.50/0.65 후퇴·재진입 임계값과 Yone E 복귀 타이밍이 추가 체감 조절을 요구하는지는 사거리 계약 수정 후 AI trace가 최종 증거다.
- 3개 클라이언트의 서로 다른 계정 로그인/커스텀 로비 입장은 사용자 인터랙션이 필요하다.

handoff 증거:
- RESULT의 예측 vs 실측에 Blue/Red slot 0~4의 계산 좌표와 `Stage1.navgrid` 반경 0.75 walkable 판정을 표로 남긴다.

확인 필요:
- 없음. “Release 모드”는 Release에서만 갈라지는 `#if`가 아니라 정상 서버 스폰 규칙을 수정하고 Release 실행으로 검증한다는 뜻으로 해석한다.
```

## 서브 에이전트 비평

- 조사: `/root/code_recon`이 아이템 구매→StatSystem→snapshot/UI와 lobby spawn→nav 초기화 순서를 읽기 전용 추적했다. `/root/melee_ai_recon`이 Fiora/Sylas/Yone의 profile·combo·MoveSystem·AI emit·executor 계약을 대조했다.
- 독립 계획 비평: `/root/plan_critic`.
- P1 `BuyItem` 성공 반환을 `Accepted`로 기대하면 실제 `Unknown` 반환 때문에 잘못 실패한다 — **수용**. 반환값 대신 inventory count/itemId와 `StatComponent::bDirty`를 확인하도록 수정했다.
- P1 dead issuer는 구매 전 command precheck에서 차단된다 — **수용**. 살아 있을 때 구매 성공을 확인한 뒤 dead 상태를 만들고 stat recompute를 검증하도록 수정했다.
- P1 현재 셸은 `msbuild`가 PATH에 없다 — **수용**. 확인된 VS2022 Community `MSBuild.exe` 절대 경로로 검증 명령을 수정했다.
- P2 필수 머리 3줄이 문서 최상단이어야 한다 — **수용**. H1보다 앞에 이동했다.
- P2 client의 Release working directory가 명령에 명시돼야 한다 — **수용**. 절대 `FilePath`/`WorkingDirectory`와 visible `WindowStyle Normal`을 기록했다.
- P2 공용 effective range와 authored combo `maxRange=1.75`의 역할을 구분하라 — **수용**. 공용 helper가 콤보 정책 상한을 넓히지 않음을 §2-4에 기록했다.
- P2 nav 10점 검증을 재현 가능한 handoff 증거로 남겨라 — **수용**. RESULT에 양 팀 10개 좌표·반경 0.75 판정 표를 남기도록 §3에 추가했다.
- 재비평 판정: 위 수정 뒤 **P0 0, P1 0, 보류 0 — 구현 게이트 PASS**. 1.60 fixture는 수정 전 명령 0/step 3 고착, 수정 후 BA 1개/step 4/executor Accepted를 구분한다.

## 4. 후속 수정 결정 기록 — 3클라 첫 화면 권위 배리어

```text
① 문제·제약: 빠른 2클라는 서버 Snapshot 0개인 Loading 동안 Blue `(27+3*n, 1, -6)` 구형 임시 좌표와 그 좌표에 붙은 카메라를 먼저 렌더한다. 3번째 Ready 뒤 첫 30 Hz Snapshot이 서버 우물 오각형 Transform을 덮어써 “마지막 클라 입장 때 중앙 집결”처럼 보인다.
② 순진한 해법의 실패: `GetGameSimRosterSpawnPosition`을 Map11 좌표로 전역 변경하면 SimLab 합성 경기장과 stage-missing fallback까지 바뀐다. 챔피언만 숨기면 provisional Transform에 먼저 바인딩된 카메라가 옛 위치를 보여준다. MatchLoading에서 OnEnter 완료 전 Ready를 보내면 현재 ready 의미를 약화하고 callback 부재 중 Snapshot 보관 수명까지 새로 만든다.
③ 메커니즘: network-roster InGame은 map/callback/UI resource만 준비하고 roster 생성·플레이어 바인딩을 첫 실제 Snapshot으로 미룬다. OnEnter 끝에서 Ready는 그대로 보내되, Snapshot과 local player entity/Transform/renderer/camera bind가 모두 유효할 때까지 loading presenter·cursor만 보이고 network Pump 외 world update/input/render를 열지 않는다.
④ 대조: MatchLoading에 최신 Snapshot 버퍼를 추가하는 대안은 callback 미등록 구간·다음 매치 stale buffer 초기화 계약이 필요해 기각한다. 서버는 기존 Loading→모든 Ready→InGame→Snapshot 순서를 유지하고, disconnect가 locked human 배리어를 축소하지 않게만 고친다.
⑤ 대가: 빠른 클라이언트 내부에는 InGame scene/resource가 먼저 만들어지지만 첫 화면은 최대 “가장 느린 클라 bootstrap + 첫 30 Hz Snapshot”만큼 loading으로 남는다. loading 배경 texture를 잠시 중복 소유한다. 복수 계정이 동시에 끊긴 뒤 역순 재접속하는 slot 식별은 별도 후속 범위다.
예산: 바닥 70%=클라 첫 Snapshot 표시 게이트·locked human ready 계약·회귀 probe, 천장 30%=3클라 영상에서 first visible frame 3개와 우물 오각형 좌표를 함께 증거화한다.
```

### 4-1. `C:/Users/user/Desktop/Winters/Client/Public/Scene/Scene_InGame.h`

기존 include:

```cpp
#include "Resource/Texture.h"
```

아래에 추가:

```cpp
#include "UI/ImageScenePresenter.h"
```

기존 네트워크 상태:

```cpp
    CClientNetwork* m_pNetworkView = nullptr;
    bool_t m_bUsingSharedNetwork = false;
    bool_t m_bNetworkAuthoritativeGameplay = false;
    unique_ptr<CSnapshotApplier> m_pSnapshotApplier;
```

아래로 교체:

```cpp
    CClientNetwork* m_pNetworkView = nullptr;
    bool_t m_bUsingSharedNetwork = false;
    bool_t m_bNetworkAuthoritativeGameplay = false;
    bool_t m_bAwaitingInitialAuthoritativeSnapshot = false;
    bool_t m_bAuthoritativeStartPresenterReady = false;
    CImageScenePresenter m_AuthoritativeStartPresenter{};
    unique_ptr<CSnapshotApplier> m_pSnapshotApplier;
```

이 상태는 shared-network 정상 경기의 첫 권위 Snapshot 표시 배리어만 소유한다. replay와 local-only smoke는 기존 흐름을 유지한다.

### 4-2. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGameLifecycle.cpp`

`CScene_InGame::OnEnter`의 기존 네트워크 초기화 블록:

```cpp
    InitializeNetworkSession();
    m_bNetworkAuthoritativeGameplay =
        m_bUsingSharedNetwork || m_bReplayPlaybackMode;
    Winters::DevSmoke::Log("[InGameBootstrap] network initialized\n");
    Winters::DevSmoke::Log(
        "[InGameBootstrap] network authoritative gameplay=%u\n",
        m_bNetworkAuthoritativeGameplay ? 1u : 0u);
```

아래로 교체:

```cpp
    InitializeNetworkSession();
    m_bNetworkAuthoritativeGameplay =
        gameContext.bUseNetworkRoster || m_bReplayPlaybackMode;
    m_bAwaitingInitialAuthoritativeSnapshot =
        gameContext.bUseNetworkRoster && !m_bReplayPlaybackMode;
    m_bAuthoritativeStartPresenterReady = false;
    if (m_bAwaitingInitialAuthoritativeSnapshot)
    {
        m_bAuthoritativeStartPresenterReady =
            m_AuthoritativeStartPresenter.Initialize(
            L"Texture/UI/MatchLoadingBackground.png",
            g_iWinSizeX,
            g_iWinSizeY);
        if (!m_bAuthoritativeStartPresenterReady)
        {
            Winters::DevSmoke::Log(
                "[InGameBootstrap] authoritative start presenter unavailable; world remains hidden\n");
        }
    }
    Winters::DevSmoke::Log("[InGameBootstrap] network initialized\n");
    Winters::DevSmoke::Log(
        "[InGameBootstrap] network authoritative gameplay=%u startBarrier=%u\n",
        m_bNetworkAuthoritativeGameplay ? 1u : 0u,
        m_bAwaitingInitialAuthoritativeSnapshot ? 1u : 0u);
```

`CreateECSEntities` 시작의 기존 코드:

```cpp
void CScene_InGame::CreateECSEntities()
{
    m_PlayerEntity = NULL_ENTITY;
    if (m_bReplayPlaybackMode)
    {
        CreateMapEntity();
        Winters::DevSmoke::Log(
            "[ECS:ReplayBootstrap] roster spawn deferred to authoritative replay snapshot\n");
        return;
    }

    MatchContext& context = Client::CLoLMatchContextRuntime::Instance().Context();
    CInGameRosterSpawner::EnsureLocalRosterFallback(context);
```

아래로 교체:

```cpp
void CScene_InGame::CreateECSEntities()
{
    m_PlayerEntity = NULL_ENTITY;
    MatchContext& context = Client::CLoLMatchContextRuntime::Instance().Context();
    const bool_t bDeferRosterToAuthority =
        m_bNetworkAuthoritativeGameplay && context.bUseNetworkRoster;
    if (m_bReplayPlaybackMode || bDeferRosterToAuthority)
    {
        CreateMapEntity();
        Winters::DevSmoke::Log(
            "[ECS:AuthoritativeBootstrap] roster spawn deferred mode=%s\n",
            m_bReplayPlaybackMode ? "replay" : "network");
        return;
    }

    CInGameRosterSpawner::EnsureLocalRosterFallback(context);
```

`OnEnter`의 기존 초기 플레이어 바인딩:

```cpp
    if (Client::CLoLMatchContextRuntime::Instance().Context().bUseNetworkRoster
        || selectedChampion == eChampion::RIVEN
        || selectedChampion == eChampion::EZREAL
        || selectedChampion == eChampion::FIORA
        || selectedChampion == eChampion::JAX
        || selectedChampion == eChampion::ANNIE
        || selectedChampion == eChampion::ASHE
        || selectedChampion == eChampion::YONE)
    {
        BindPlayerToECSChampion(m_PlayerEntity);
    }
```

아래로 교체:

```cpp
    if (m_PlayerEntity != NULL_ENTITY &&
        (Client::CLoLMatchContextRuntime::Instance().Context().bUseNetworkRoster
            || selectedChampion == eChampion::RIVEN
            || selectedChampion == eChampion::EZREAL
            || selectedChampion == eChampion::FIORA
            || selectedChampion == eChampion::JAX
            || selectedChampion == eChampion::ANNIE
            || selectedChampion == eChampion::ASHE
            || selectedChampion == eChampion::YONE))
    {
        BindPlayerToECSChampion(m_PlayerEntity);
    }
```

네트워크 path에서는 `SnapshotApplier::OnSnapshot`이 entity/net-id/Transform을 만든 뒤 기존 `ApplyAuthoritativePlayerNetId`가 처음으로 `BindPlayerToECSChampion`을 호출한다. 따라서 camera `SnapToTarget`도 우물 권위 좌표에서만 일어난다.

`OnEnter` 끝의 기존 Ready/cursor 블록:

```cpp
    SendServerInGameReady();
    // Loading scenes intentionally keep the responsive native cursor visible
    // through all synchronous bootstrap work. Switch back only after the client
    // has completed its final ready/replay step and can render the next frame.
    CGameInstance::Get()->SetLoadingCursorMode(false);
    return true;
```

아래로 교체:

```cpp
    SendServerInGameReady();
    // Network clients keep the loading presentation until the first real
    // authoritative snapshot proves that every locked human finished loading.
    if (!m_bAwaitingInitialAuthoritativeSnapshot)
        CGameInstance::Get()->SetLoadingCursorMode(false);
    return true;
```

`OnExit` 시작의 기존 코드:

```cpp
void CScene_InGame::OnExit()
{
    ClearNetworkRecallFx();
```

아래로 교체:

```cpp
void CScene_InGame::OnExit()
{
    m_AuthoritativeStartPresenter.Shutdown();
    m_bAwaitingInitialAuthoritativeSnapshot = false;
    m_bAuthoritativeStartPresenterReady = false;
    CGameInstance::Get()->SetLoadingCursorMode(false);
    ClearNetworkRecallFx();
```

### 4-2a. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGameNetwork.cpp`

Hello는 local net/session identity만 저장하고, network-roster 첫 Snapshot 대기 중에는
`Vec3{}` provisional entity를 플레이어·카메라에 결속하지 않는다. 기존 Hello
handler 끝:

```cpp
                if (localNetEntity != NULL_ENTITY)
                    ApplyAuthoritativePlayerNetId(bindNetId);
```

아래로 교체:

```cpp
                if (localNetEntity != NULL_ENTITY &&
                    !m_bAwaitingInitialAuthoritativeSnapshot)
                {
                    ApplyAuthoritativePlayerNetId(bindNetId);
                }
```

Snapshot handler는 `snapshotApplier.OnSnapshot(...)`이 authoritative Transform을
적용한 다음 `ApplyAuthoritativePlayerNetId(...)`를 호출한다. 따라서 network-roster
최초 실질 bind와 `BindPlayerToECSChampion`의 `SyncPlayerEntityTransformFromECS()` /
`m_pCamera->SnapToTarget()`은 우물 Transform이 들어온 뒤에만 실행된다. 이 순서를
우회하는 로컬 skill/FX bind 경로는 추가하지 않는다.

### 4-3. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGame.cpp`

`CScene_InGame::OnUpdate`의 기존 network Pump/첫 Snapshot 블록:

```cpp
    if (m_bNetworkAuthoritativeGameplay && m_bNetworkActorInterpolationEnabled)
        CaptureNetworkActorInterpolationStarts();

    const bool_t bNetworkActive = m_bReplayPlaybackMode
        ? false
        : PumpNetwork();

    if (m_bReplayPlaybackMode)
        UpdateReplayPlayback(dt);

    const u64_t appliedSnapshotTick = m_pSnapshotApplier
        ? m_pSnapshotApplier->GetLastAppliedServerTick()
        : 0ull;
    if (appliedSnapshotTick != 0ull)
        WINTERS_PROFILE_GAUGE("Net::LatestServerTick", appliedSnapshotTick);
    if (m_bNetworkAuthoritativeGameplay &&
        bNetworkActive &&
        appliedSnapshotTick != 0 &&
        appliedSnapshotTick != m_uNetworkActorInterpSnapshotTick)
    {
        BeginNetworkActorInterpolationForSnapshot(appliedSnapshotTick);
        m_uNetworkActorInterpSnapshotTick = appliedSnapshotTick;
    }
```

아래로 교체:

```cpp
    if (m_bNetworkAuthoritativeGameplay &&
        m_bNetworkActorInterpolationEnabled &&
        !m_bAwaitingInitialAuthoritativeSnapshot)
    {
        CaptureNetworkActorInterpolationStarts();
    }

    const bool_t bNetworkActive = m_bReplayPlaybackMode
        ? false
        : PumpNetwork();

    if (m_bReplayPlaybackMode)
        UpdateReplayPlayback(dt);

    const u64_t appliedSnapshotTick = m_pSnapshotApplier
        ? m_pSnapshotApplier->GetLastAppliedSnapshotTick()
        : 0ull;
    if (m_bAwaitingInitialAuthoritativeSnapshot)
    {
        if (!bNetworkActive || appliedSnapshotTick == 0ull)
            return;

        const NetEntityId localNetId = m_pSnapshotApplier
            ? m_pSnapshotApplier->GetLocalNetId()
            : NULL_NET_ENTITY;
        const bool_t bLocalPlayerBound =
            localNetId != NULL_NET_ENTITY &&
            ApplyAuthoritativePlayerNetId(localNetId) &&
            m_PlayerEntity != NULL_ENTITY &&
            m_World.HasComponent<TransformComponent>(m_PlayerEntity) &&
            m_pPlayerRenderer != nullptr &&
            m_pPlayerTransform != nullptr &&
            m_pCamera != nullptr;
        if (!bLocalPlayerBound)
            return;

        m_bAwaitingInitialAuthoritativeSnapshot = false;
        m_AuthoritativeStartPresenter.Shutdown();
        m_bAuthoritativeStartPresenterReady = false;
        CGameInstance::Get()->SetLoadingCursorMode(false);
        Winters::DevSmoke::Log(
            "[InGameBootstrap] authoritative start barrier released snapshot=%llu\n",
            static_cast<unsigned long long>(appliedSnapshotTick));
    }

    if (appliedSnapshotTick != 0ull)
        WINTERS_PROFILE_GAUGE("Net::LatestServerTick", appliedSnapshotTick);
    if (m_bNetworkAuthoritativeGameplay &&
        bNetworkActive &&
        appliedSnapshotTick != 0 &&
        appliedSnapshotTick != m_uNetworkActorInterpSnapshotTick)
    {
        BeginNetworkActorInterpolationForSnapshot(appliedSnapshotTick);
        m_uNetworkActorInterpSnapshotTick = appliedSnapshotTick;
    }
```

첫 Snapshot 전 provisional entity는 내부 identity placeholder로만 존재하고 플레이어·카메라에
bind되지 않으며 interpolation start도 수집하지 않는다. 첫 Snapshot의 entity는
target==start로 baseline이 잡히고 카메라가 그 authoritative Transform에 snap한 뒤
barrier가 열린다. 다음 Snapshot부터 기존 30 Hz interpolation을 그대로 사용한다.

### 4-4. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGameRender.cpp`

`OnRender` 시작:

```cpp
void CScene_InGame::OnRender()
{
    WINTERS_PROFILE_SCOPE("Scene_InGame::OnRender");
    Mat4 vp = m_pCamera->GetViewProjection();
```

아래로 교체:

```cpp
void CScene_InGame::OnRender()
{
    WINTERS_PROFILE_SCOPE("Scene_InGame::OnRender");
    if (m_bAwaitingInitialAuthoritativeSnapshot)
    {
        if (m_bAuthoritativeStartPresenterReady &&
            m_AuthoritativeStartPresenter.Begin())
        {
            m_AuthoritativeStartPresenter.DrawBackground();
            m_AuthoritativeStartPresenter.End();
        }
        return;
    }

    Mat4 vp = m_pCamera->GetViewProjection();
```

### 4-5. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGameImGui.cpp`

`OnImGui` 시작:

```cpp
void CScene_InGame::OnImGui()
{
    auto& input = CInput::Get();
```

아래로 교체:

```cpp
void CScene_InGame::OnImGui()
{
    if (m_bAwaitingInitialAuthoritativeSnapshot)
        return;

    auto& input = CInput::Get();
```

### 4-6. `C:/Users/user/Desktop/Winters/Server/Private/Game/LobbyAuthority.cpp`

기존 ready 배리어:

```cpp
bool CLobbyAuthority::AreAllActiveHumanSlotsReady() const
{
    for (const LobbySlotState& slot : m_slots)
    {
        if (slot.bHuman && slot.sessionId != 0 && !slot.bReady)
            return false;
    }

    return true;
}
```

아래로 교체:

```cpp
bool CLobbyAuthority::AreAllActiveHumanSlotsReady() const
{
    for (const LobbySlotState& slot : m_slots)
    {
        if (slot.bHuman && slot.bLocked && !slot.bReady)
            return false;
    }

    return true;
}
```

`TryStartGame`이 lock한 human roster가 배리어 모집단이다. Loading 중 disconnect는 `OnSessionLeave`에서 `bReady=false`가 되므로 인원 수가 줄지 않고, 재접속한 같은 slot이 다시 Ready를 보내야 시작한다.

### 4-7. `C:/Users/user/Desktop/Winters/Tools/Harness/GameRoomBotMatchSoak.cpp`

`CGameRoomIntegrationProbeAccess` 시작:

```cpp
class CGameRoomIntegrationProbeAccess
{
public:
    static bool_t RunPracticeControlProbe(
```

아래로 교체:

```cpp
class CGameRoomIntegrationProbeAccess
{
public:
    static bool_t RunThreeHumanLoadingBarrierProbe(std::string& outError)
    {
        constexpr u32_t kFirstSession = 8101u;
        constexpr u32_t kReconnectSession = 8203u;

        const auto initializeThreeHumans =
            [=](CLobbyAuthority& authority)
            {
                authority.InitializeSlots();
                authority.m_phase = eRoomPhase::Loading;
                authority.m_sessionToSlot.clear();
                for (u32_t i = 0u; i < 3u; ++i)
                {
                    LobbySlotState& slot = authority.m_slots[i];
                    slot.bHuman = true;
                    slot.bBot = false;
                    slot.sessionId = kFirstSession + i;
                    slot.netId = 9101u + i;
                    slot.champion = eChampion::ASHE;
                    slot.bReady = false;
                    slot.bLocked = true;
                    authority.m_sessionToSlot[slot.sessionId] =
                        static_cast<u8_t>(i);
                }
            };

        outError.clear();

        CLobbyAuthority delayedReady(91001u);
        initializeThreeHumans(delayedReady);
        for (u32_t i = 0u; i < 2u; ++i)
        {
            LobbyAuthorityResult result{};
            if (!delayedReady.TrySetReady(
                    kFirstSession + i,
                    true,
                    result) ||
                result.bBeginInGame ||
                delayedReady.GetPhase() != eRoomPhase::Loading)
            {
                outError =
                    "loading advanced before all three humans were ready";
                return false;
            }
        }

        LobbyAuthorityResult finalReady{};
        if (!delayedReady.TrySetReady(
                kFirstSession + 2u,
                true,
                finalReady) ||
            !finalReady.bBeginInGame ||
            delayedReady.GetPhase() != eRoomPhase::InGame)
        {
            outError = "third ready did not begin the game exactly once";
            return false;
        }

        LobbyAuthorityResult repeatedReady{};
        if (!delayedReady.TrySetReady(
                kFirstSession + 2u,
                true,
                repeatedReady) ||
            repeatedReady.bBeginInGame ||
            delayedReady.GetPhase() != eRoomPhase::InGame)
        {
            outError = "ready transition fired more than once";
            return false;
        }

        CLobbyAuthority reconnectReady(91002u);
        initializeThreeHumans(reconnectReady);
        (void)reconnectReady.OnSessionLeave(kFirstSession + 2u);
        for (u32_t i = 0u; i < 2u; ++i)
        {
            LobbyAuthorityResult result{};
            if (!reconnectReady.TrySetReady(
                    kFirstSession + i,
                    true,
                    result) ||
                result.bBeginInGame ||
                reconnectReady.GetPhase() != eRoomPhase::Loading)
            {
                outError =
                    "disconnected locked human was removed from the barrier";
                return false;
            }
        }

        const LobbyAuthorityResult attach =
            reconnectReady.AttachDisconnectedHumanSlot(
                kReconnectSession,
                2u);
        if (!attach.bSendHello ||
            reconnectReady.m_slots[2].sessionId != kReconnectSession ||
            reconnectReady.m_slots[2].bReady)
        {
            outError = "loading reconnect did not restore an unready slot";
            return false;
        }

        LobbyAuthorityResult reconnectFinalReady{};
        if (!reconnectReady.TrySetReady(
                kReconnectSession,
                true,
                reconnectFinalReady) ||
            !reconnectFinalReady.bBeginInGame ||
            reconnectReady.GetPhase() != eRoomPhase::InGame)
        {
            outError = "reconnected third human did not release the barrier";
            return false;
        }

        return true;
    }

    static bool_t RunPracticeControlProbe(
```

`main`의 기존 probe 시작:

```cpp
    const ProcessMemorySample processStart = QueryProcessMemory();
    std::string error;
#if defined(_DEBUG)
```

아래로 교체:

```cpp
    const ProcessMemorySample processStart = QueryProcessMemory();
    std::string error;
    if (!CGameRoomIntegrationProbeAccess::RunThreeHumanLoadingBarrierProbe(
            error))
    {
        std::cerr
            << "RESULT status=FAIL reason=three_human_loading_barrier"
            << " detail=\"" << error << "\"\n";
        return 1;
    }
    std::cout
        << "THREE_HUMAN_LOADING_BARRIER status=PASS"
        << " ready_2=loading ready_3=ingame"
        << " disconnect=loading reconnect_ready=ingame\n";
#if defined(_DEBUG)
```

## 5. 후속 검증

```text
예측:
- harness에서 active human 3명 중 Ready 2개까지 `CLobbyAuthority` phase가 Loading이고 `bBeginInGame=false`이며, 3번째 Ready에서만 `bBeginInGame=true`가 한 번 나온다. 3번째 slot disconnect 뒤에도 두 Ready만으로 시작하지 않고, 같은 slot reconnect+Ready 뒤 시작한다. GameRoom tick/snapshot 0은 이 probe가 직접 계측하지 않으며 Release 수동 로그 대상으로 남긴다.
- network-roster client는 연결 순간 상태와 무관하게 첫 실제 Snapshot 전 `m_PlayerEntity==NULL_ENTITY`, player/camera bind 0회, world/input/game render 0회다. presenter 성공 시 loading background, 실패 시 명시 로그와 빈 world frame만 유지한다.
- 첫 실제 Snapshot이 all-ready 서버의 우물 오각형 Transform을 만든 뒤 local net id/entity/Transform/renderer/player transform/camera bind가 모두 성공한 frame에만 barrier를 해제한다. 각 클라이언트의 첫 visible champion frame은 authoritative spawn이고 interpolation start==target이며 구형 `(27+3*n, -6)` 위치가 0 frame 노출된다. 세 창의 벽시계 동시 전환은 보장하지 않는다.
- 3번째 Ready 뒤 `bBeginInGame`은 한 번만 true이고 같은 slot의 반복 Ready는 재전이를 만들지 않는다. Loading 중 끊긴 3번째 slot은 새로운 session id로 attach+Ready한 뒤에만 barrier를 연다.
- Bot AI는 계속 GameCommand 생산자이며 이 후속 수정은 GameSim gameplay truth를 직접 변경하지 않는다.

검증 명령:
- `git diff --check -- Client/Public/Scene/Scene_InGame.h Client/Private/Scene/Scene_InGameLifecycle.cpp Client/Private/Scene/Scene_InGameNetwork.cpp Client/Private/Scene/Scene_InGame.cpp Client/Private/Scene/Scene_InGameRender.cpp Client/Private/Scene/Scene_InGameImGui.cpp Server/Private/Game/LobbyAuthority.cpp Tools/Harness/GameRoomBotMatchSoak.cpp`
- `powershell -ExecutionPolicy Bypass -File Tools/Harness/RunGameRoomBotMatchSoak.ps1 -TickCount 1 -Runs 1 -Configuration Release -SkipServerBuild`
- `& 'C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe' Winters.sln /p:Configuration=Release /p:Platform=x64 /m:1`
- 통합 계획의 단일 정본 launcher
  `powershell -ExecutionPolicy Bypass -File Tools/Harness/StartReleaseAccountReplayCapture.ps1 -HumanPlayers 3 -SkipBackendBuild`
  로 Docker와 **보이는 CMD 서버 1개**를 준비한다. raw server exe나 두 번째 server를
  별도로 실행하지 않는다. 이후 Release client 3개를 서로 다른 계정으로 같은
  locked roster에 입장시켜 한 client의 loading 완료를 의도적으로 늦춘다.

Release 영상 판독:
- 세 창 모두 loading background를 유지하다 첫 게임 화면에서 바로 각자 우물 오각형 권위 위치를 보여야 한다.
- 앞선 두 창에 넥서스/쌍둥이 포탑 쪽 임시 챔피언·카메라 frame이 없어야 한다.
- 세 client 로그에 `[InGameBootstrap] authoritative start barrier released snapshot=N`이 각각 한 번만 있고 `N > 0`이어야 한다. UDP 도착 순서 때문에 세 창의 N 자체는 달라도 된다.
- presenter 초기화 실패 로그가 0건이어야 하며, 강제 실패 smoke에서는 구형 world 대신 빈 frame을 유지해야 한다.

미검증:
- 서로 다른 PC/공인망에서 first visible frame의 벽시계 동시성이나 동일 Snapshot tick 수신은 보장하지 않는다. 각 client가 자신이 받은 유효한 첫 권위 Snapshot과 local-player bind 전 gameplay frame을 노출하지 않는 것을 보장한다.
- InGame 재접속 GameStart를 기존 세션 전체에 재방송하는 현재 라우팅과 다중 disconnected participant의 account→reserved slot 식별은 이번 느린 loading/단일 reconnect Ready 배리어와 분리한다.
- 두 명 이상의 authenticated participant가 동시에 끊긴 뒤 역순으로 접속하는 경우의 account→reserved slot 식별은 이번 단일 지연/단일 reconnect 증상과 분리한다.

확인 필요:
- 없음. 사용자의 “마지막 클라이언트가 인게임에 들어옴”은 locked roster의 느린 loading 또는 그 한 참가자의 reconnect로 해석하며, 경기 시작 뒤 신규 계정/신규 slot 추가는 현재 서버가 거절한다.
```

## 6. 후속 서브 에이전트 비평

- 조사: `/root/spawn_remnant_recon`, `/root/late_join_recon`이 각각 스폰 좌표 writer와 Loading/Ready/GameStart/Snapshot/재접속 경로를 읽기 전용 추적했다.
- 독립 계획 비평: `/root/start_barrier_plan_critic`.
- P1 Snapshot tick만 확인하면 local entity/Transform/renderer/camera bind 실패에도 world가 열릴 수 있다 — **수용**. `ApplyAuthoritativePlayerNetId` 성공과 player entity/Transform/renderer/player transform을 모두 barrier 해제 조건에 추가했다.
- P1 현재 연결 상태에 barrier/defer가 의존하면 network roster의 연결 경합 때 local fallback이 다시 보일 수 있다 — **수용**. `MatchContext::bUseNetworkRoster`를 모드 권위로 사용하고 연결 실패 시에도 fail-closed loading을 유지한다.
- P1 probe가 정확히 한 번 전이와 GameStart 대상 routing을 증명하지 않고 동일 session id를 reconnect에 재사용한다 — **수용**. 반복 Ready 무전이와 새 session id attach를 probe에 추가했다. GameStart unicast 변경은 이번 느린 loading 증상의 필수 경로가 아니므로 계획에서 제거하고 미검증 후속으로 분리했다.
- P2 UDP에서 세 client의 첫 Snapshot tick 동일은 보장되지 않는다 — **수용**. 각 client의 `N > 0`·local bind·구형 frame 0건으로 검증 기준을 수정했다.
- P2 locked roster 계약을 predicate에 드러내라 — **수용**. `bHuman && bLocked && !bReady`로 수정했다.
- P2 presenter 초기화 실패를 무시하면서 background만 예측한다 — **수용**. 성공 상태와 실패 로그를 남기고 실패 시에도 world를 열지 않는다고 예측을 수정했다.
- 델타 재비평: **P0 0, P1 0, 보류 0 — 계획 게이트 PASS**. Snapshot+local bind 해제 조건, `bUseNetworkRoster` fail-closed, 반복 Ready/new-session reconnect probe, GameStart routing 범위 제외 처분을 모두 재검토했다.

### 6-1. 통합 묶음 교차 비평 갱신

- 교차 비평: `/root/audio_lifecycle_critic`,
  `/root/integration_verification_critic`.
- P1 Hello가 `Vec3{}` provisional entity를 먼저 bind/snap하면 첫 Snapshot 뒤에도
  카메라가 우물로 보간될 수 있다 — **수용**. §4-2a를 추가해 network-roster
  대기 중 Hello는 identity만 저장하고 최초 실질 bind를 Snapshot 적용 뒤로 미뤘다.
- P1 barrier 조건에 `m_pCamera`가 빠졌다 — **수용**. §4-3 해제 조건에
  `m_pCamera != nullptr`를 추가했다.
- P1 harness가 LobbyAuthority만 검사하면서 tick/snapshot 0을 예측했다 —
  **수용**. §5 자동 예측을 `phase=Loading/bBeginInGame=false`로 낮추고
  GameRoom tick/snapshot은 Release 수동 증거로 분리했다.
- P1 “세 클라이언트 동시 전환”은 벽시계 동시성을 보장하지 않는다 — **수용**.
  각 클라이언트의 첫 visible gameplay frame이 authoritative spawn이라는 계약으로
  문구를 통일했다.
- P1 복수 계정 session identity 복원은 실제 계획 범위를 넘는다 — **수용**.
  초기 delayed Ready와 disconnected slot 하나의 단일 재접속만 범위로 유지한다.
- 현재 상태: 교차 비평 수용분은 통합 계획의 5차 집중 재비평까지 반영됐고,
  `/root/ai_authority_critic`과 `/root/integration_verification_critic` 모두
  **P0 0 / P1 0, accepted/held P0/P1 0 PASS**로 구현 게이트를 열었다.

## 7. 후속: MatchLoading 카드 유지 → 우물 첫 프레임 원자 전환

Session - 두 클라이언트의 시간차 Ready 중 먼저 준비된 클라이언트도 챔피언 로딩 카드를 유지하다가 첫 권위 Snapshot의 우물 스폰 프레임으로 전환한다.
목표: 기존 Snapshot+local bind 시작 배리어 유지 · 축 C7 권위·상태 정합성, C8 Release 시각 검증
관련: `2026-07-24_ITEM_HEALTH_FOUNTAIN_PENTAGON_MELEE_AI_RESULT.md`

### 7-1. 결정 기록

```text
① 문제·숫자·제약: Scene_Manager::Change_Scene은 old OnExit→resource clear→destroy 후 new OnEnter를 호출한다. MatchLoading::OnExit은 카드 텍스처를 100% 해제하지만 InGame 시작 배리어는 배경 1장만 다시 만들고 그린다. 따라서 두 locked human 중 먼저 Ready인 클라이언트는 마지막 Ready/Snapshot까지 카드 없는 파란 화면을 노출한다.
② 직진 해법·실패: MatchLoading 씬 전환 자체를 서버 GameStart까지 늦추면 InGame 네트워크 callback/Ready 등록 시점이 다시 밀려 기존 배리어를 교착시킬 수 있다. old scene raw texture를 전역/MatchContext에 보관하면 UI 수명과 gameplay context 경계를 섞는다.
③ 메커니즘: 카드 배경·roster texture·동일 레이아웃을 소유하는 Client UI `CMatchLoadingPresenter` 하나를 만들고 MatchLoading과 InGame이 각자 같은 stable MatchContext로 초기화한다. 씬 교체는 그대로 수행하고, InGame은 기존 첫 Snapshot+local entity/Transform/renderer/camera bind가 끝날 때까지 같은 presenter를 렌더한다.
④ 대조: presenter 인스턴스는 씬마다 별도지만 구현·레이아웃 경로는 하나다. 권위 Ready/GameStart/Snapshot과 spawn 좌표는 변경하지 않으며, 실패 시에도 기존처럼 world를 숨긴다.
⑤ 잔여: OS가 창 surface를 교체하는 한 프레임의 물리적 present timing은 자동 검증하지 못한다. 다만 new OnEnter가 동기 완료된 뒤 다음 Render에서 카드 presenter가 즉시 존재하므로 코드상 background-only 프레임 경로는 제거된다.
예산: 바닥 70%=공유 presenter 추출·두 씬 연결·Release compile, 천장 30%=2클라 시간차 Ready 영상에서 카드→우물 첫 프레임 확인.
```

### 7-2. 반영해야 하는 코드

#### 7-2-1. 새 파일: `C:/Users/user/Desktop/Winters/Client/Public/UI/MatchLoadingPresenter.h`

```cpp
#pragma once

#include "Shared/GameSim/Definitions/LoLMatchContext.h"
#include "Resource/Texture.h"
#include "UI/ImageScenePresenter.h"

#include <memory>
#include <vector>

class CMatchLoadingPresenter final
{
public:
    CMatchLoadingPresenter() = default;
    ~CMatchLoadingPresenter();

    CMatchLoadingPresenter(const CMatchLoadingPresenter&) = delete;
    CMatchLoadingPresenter& operator=(const CMatchLoadingPresenter&) = delete;

    bool_t Initialize(const MatchContext& context);
    void Shutdown();
    void Render();

    bool_t HasRosterSnapshot() const { return m_bRosterSnapshotCaptured; }
    bool_t HasCompleteRosterPresentation() const
    {
        return m_bRosterSnapshotCaptured &&
            m_iExpectedChampionCardCount > 0u &&
            m_ChampionCards.size() == m_iExpectedChampionCardCount;
    }
    u32_t GetExpectedChampionCardCount() const
    {
        return m_iExpectedChampionCardCount;
    }
    u32_t GetChampionCardCount() const
    {
        return static_cast<u32_t>(m_ChampionCards.size());
    }

private:
    struct MatchLoadingCard
    {
        u32_t iSlotId = 0;
        eChampion champion = eChampion::END;
        std::unique_ptr<Engine::CTexture> pTexture{};
    };

    void RenderTeamCards(
        u32_t iBeginSlot,
        u32_t iEndSlot,
        f32_t fTop,
        const Vec4& vFrameColor);

    CImageScenePresenter m_ImageUI{};
    std::vector<MatchLoadingCard> m_ChampionCards{};
    u32_t m_iExpectedChampionCardCount = 0u;
    bool_t m_bRosterSnapshotCaptured = false;
};
```

#### 7-2-2. 새 파일: `C:/Users/user/Desktop/Winters/Client/Private/UI/MatchLoadingPresenter.cpp`

```cpp
#include "UI/MatchLoadingPresenter.h"

#include "Defines.h"
#include "GameInstance.h"
#include "Scene/LobbyRosterHelpers.h"

#include <array>
#include <string>
#include <utility>

namespace
{
    constexpr f32_t kChampionCardW = 154.f;
    constexpr f32_t kChampionCardH = 280.f;
    constexpr f32_t kChampionCardGap = 20.f;
    constexpr f32_t kRedTeamTop = 38.f;
    constexpr f32_t kBlueTeamTop = 402.f;

    const Vec4 kRedFrameColor = Vec4(0.78f, 0.22f, 0.18f, 0.95f);
    const Vec4 kBlueFrameColor = Vec4(0.16f, 0.46f, 0.92f, 0.95f);
    const Vec4 kCardShadowColor = Vec4(0.f, 0.f, 0.f, 0.48f);

    bool_t HasRosterEntries(const MatchContext& context)
    {
        for (u32_t i = 0; i < kGameRosterSlotCount; ++i)
        {
            if (IsSlotOccupied(context.Roster[i]))
                return true;
        }
        return false;
    }
}

CMatchLoadingPresenter::~CMatchLoadingPresenter()
{
    Shutdown();
}

bool_t CMatchLoadingPresenter::Initialize(const MatchContext& context)
{
    Shutdown();

    if (!m_ImageUI.Initialize(
            L"Texture/UI/MatchLoadingBackground.png",
            g_iWinSizeX,
            g_iWinSizeY))
    {
        return false;
    }

    EnsureLobbyChampionCatalogReady();
    m_bRosterSnapshotCaptured = HasRosterEntries(context);
    if (!m_bRosterSnapshotCaptured)
        return true;

    IRHIDevice* pDevice = CGameInstance::Get()->Get_RHIDevice();
    if (!pDevice)
        return true;

    for (u32_t i = 0; i < kGameRosterSlotCount; ++i)
    {
        const GameRosterSlot& slot = context.Roster[i];
        if (!IsSlotOccupied(slot) ||
            !IsRosterChampionSupported(slot.champion))
        {
            continue;
        }

        const wchar_t* pPath =
            GetRosterChampionLoadscreenPath(slot.champion);
        if (!pPath)
            continue;

        ++m_iExpectedChampionCardCount;

        MatchLoadingCard card{};
        card.iSlotId = i;
        card.champion = slot.champion;
        card.pTexture = Engine::CTexture::Create(
            pDevice,
            std::wstring(pPath),
            Engine::eTexSamplerMode::Clamp,
            Engine::eTexColorSpace::IgnoreSRGB);

        if (card.pTexture)
            m_ChampionCards.emplace_back(std::move(card));
    }

    return true;
}

void CMatchLoadingPresenter::Shutdown()
{
    m_ChampionCards.clear();
    m_ImageUI.Shutdown();
    m_iExpectedChampionCardCount = 0u;
    m_bRosterSnapshotCaptured = false;
}

void CMatchLoadingPresenter::Render()
{
    if (!m_ImageUI.Begin())
        return;

    m_ImageUI.DrawBackground();
    RenderTeamCards(
        5u,
        kGameRosterSlotCount,
        kRedTeamTop,
        kRedFrameColor);
    RenderTeamCards(0u, 5u, kBlueTeamTop, kBlueFrameColor);
    m_ImageUI.End();
}

void CMatchLoadingPresenter::RenderTeamCards(
    u32_t iBeginSlot,
    u32_t iEndSlot,
    f32_t fTop,
    const Vec4& vFrameColor)
{
    std::array<const MatchLoadingCard*, 5> cards{};
    u32_t iCount = 0;

    for (const MatchLoadingCard& card : m_ChampionCards)
    {
        if (card.iSlotId >= iBeginSlot &&
            card.iSlotId < iEndSlot &&
            iCount < static_cast<u32_t>(cards.size()))
        {
            cards[iCount++] = &card;
        }
    }

    if (iCount == 0)
        return;

    const f32_t fTotalW =
        static_cast<f32_t>(iCount) * kChampionCardW +
        static_cast<f32_t>(iCount - 1u) * kChampionCardGap;
    const f32_t fLeft =
        (static_cast<f32_t>(g_iWinSizeX) - fTotalW) * 0.5f;

    for (u32_t i = 0; i < iCount; ++i)
    {
        const f32_t fX =
            fLeft +
            static_cast<f32_t>(i) *
                (kChampionCardW + kChampionCardGap);
        const ImageSourceRect shadowRect{
            fX + 6.f,
            fTop + 8.f,
            fX + kChampionCardW + 6.f,
            fTop + kChampionCardH + 8.f
        };
        const ImageSourceRect cardRect{
            fX,
            fTop,
            fX + kChampionCardW,
            fTop + kChampionCardH
        };

        m_ImageUI.DrawSourceRect(shadowRect, kCardShadowColor);
        m_ImageUI.DrawSourceImage(
            cards[i]->pTexture.get(),
            cardRect,
            Vec4(1.f, 1.f, 1.f, 1.f));
        m_ImageUI.DrawSourceRectOutline(
            cardRect,
            vFrameColor,
            2.f);
    }
}
```

#### 7-2-3. `C:/Users/user/Desktop/Winters/Client/Public/Scene/Scene_MatchLoading.h`

기존 파일 전체:

```cpp
#pragma once
#include "Defines.h"
#include "GameObject/ChampionDef.h"
#include "IScene.h"
#include "Resource/Texture.h"
#include "Scene/Loader.h"
#include "UI/ImageScenePresenter.h"
#include <functional>
#include <memory>
#include <vector>

class CScene_MatchLoading final : public IScene
{
public:
    ~CScene_MatchLoading() = default;

    using LoadCallback = std::function<std::unique_ptr<IScene>()>;

    bool OnEnter() override;
    void OnExit()  override;
    void OnUpdate(f32_t dt) override;
    void OnLateUpdate(f32_t /*dt*/) override {}
    void OnRender() override;
    void OnImGui() override;

    static std::unique_ptr<CScene_MatchLoading> Create(LoadCallback onLoaded,
        f32_t fDuration = 3.f);

private:
    CScene_MatchLoading() = default;

    struct MatchLoadingCard
    {
        u32_t iSlotId = 0;
        eChampion champion = eChampion::END;
        std::unique_ptr<Engine::CTexture> pTexture{};
    };

    void BuildChampionCards();
    void ShutdownMatchLoadingTextures();
    void RenderTeamCards(u32_t iBeginSlot, u32_t iEndSlot,
        f32_t fTop, const Vec4& vFrameColor);

    LoadCallback m_onLoaded{};
    std::unique_ptr<Client::CLoader> m_pLoader{};
    f32_t m_fElapsed = 0.f;
    f32_t m_fDuration = 3.f;
    bool_t m_bTransitioning = false;
    CImageScenePresenter m_ImageUI{};
    std::vector<MatchLoadingCard> m_ChampionCards{};
    bool_t m_bChampionCardsBuilt = false;
};
```

아래로 교체:

```cpp
#pragma once
#include "Defines.h"
#include "IScene.h"
#include "Scene/Loader.h"
#include "UI/MatchLoadingPresenter.h"
#include <functional>
#include <memory>

class CScene_MatchLoading final : public IScene
{
public:
    ~CScene_MatchLoading() = default;

    using LoadCallback = std::function<std::unique_ptr<IScene>()>;

    bool OnEnter() override;
    void OnExit()  override;
    void OnUpdate(f32_t dt) override;
    void OnLateUpdate(f32_t /*dt*/) override {}
    void OnRender() override;
    void OnImGui() override;

    static std::unique_ptr<CScene_MatchLoading> Create(LoadCallback onLoaded,
        f32_t fDuration = 3.f);

private:
    CScene_MatchLoading() = default;

    LoadCallback m_onLoaded{};
    std::unique_ptr<Client::CLoader> m_pLoader{};
    f32_t m_fElapsed = 0.f;
    f32_t m_fDuration = 3.f;
    bool_t m_bTransitioning = false;
    CMatchLoadingPresenter m_MatchLoadingUI{};
};
```

#### 7-2-4. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_MatchLoading.cpp`

기존 include:

```cpp
#include <array>
#include <string>
#include <utility>
```

아래로 교체:

```cpp
#include <utility>
```

기존 namespace 시작:

```cpp
namespace
{
    constexpr f32_t kChampionCardW = 154.f;
    constexpr f32_t kChampionCardH = 280.f;
    constexpr f32_t kChampionCardGap = 20.f;
    constexpr f32_t kRedTeamTop = 38.f;
    constexpr f32_t kBlueTeamTop = 402.f;

    const Vec4 kRedFrameColor = Vec4(0.78f, 0.22f, 0.18f, 0.95f);
    const Vec4 kBlueFrameColor = Vec4(0.16f, 0.46f, 0.92f, 0.95f);
    const Vec4 kCardShadowColor = Vec4(0.f, 0.f, 0.f, 0.48f);

    bool_t HasRosterEntries(const MatchContext& context)
```

아래로 교체:

```cpp
namespace
{
    bool_t HasRosterEntries(const MatchContext& context)
```

기존 `OnEnter`/`OnExit`:

```cpp
bool CScene_MatchLoading::OnEnter()
{
    m_fElapsed = 0.f;
    m_bTransitioning = false;
    CGameInstance::Get()->SetLoadingCursorMode(true);
    BuildChampionCards();
    m_pLoader = Client::CLoader::Create(eSceneID::InGame, m_onLoaded);
    return true;
}

void CScene_MatchLoading::OnExit()
{
    m_pLoader.reset();
    ShutdownMatchLoadingTextures();
    // InGame::OnEnter releases loading-cursor mode after its remaining bootstrap
    // work, so the OS cursor does not disappear during the transition hitch.
    if (!m_bTransitioning)
        CGameInstance::Get()->SetLoadingCursorMode(false);
}
```

아래로 교체:

```cpp
bool CScene_MatchLoading::OnEnter()
{
    m_fElapsed = 0.f;
    m_bTransitioning = false;
    CGameInstance::Get()->SetLoadingCursorMode(true);
    m_MatchLoadingUI.Initialize(
        Client::CLoLMatchContextRuntime::Instance().Context());
    m_pLoader = Client::CLoader::Create(eSceneID::InGame, m_onLoaded);
    return true;
}

void CScene_MatchLoading::OnExit()
{
    m_pLoader.reset();
    m_MatchLoadingUI.Shutdown();
    // InGame::OnEnter releases loading-cursor mode after its remaining bootstrap
    // work, so the OS cursor does not disappear during the transition hitch.
    if (!m_bTransitioning)
        CGameInstance::Get()->SetLoadingCursorMode(false);
}
```

기존 lobby 갱신:

```cpp
            session.CopyLobbyToMatchContext(context);
            if (!m_bChampionCardsBuilt && HasRosterEntries(context))
                BuildChampionCards();
```

아래로 교체:

```cpp
            session.CopyLobbyToMatchContext(context);
            if (!m_MatchLoadingUI.HasRosterSnapshot() &&
                HasRosterEntries(context))
            {
                m_MatchLoadingUI.Initialize(context);
            }
```

기존 `OnRender`:

```cpp
void CScene_MatchLoading::OnRender()
{
    if (!m_ImageUI.Begin())
        return;

    m_ImageUI.DrawBackground();
    RenderTeamCards(5u, kGameRosterSlotCount, kRedTeamTop, kRedFrameColor);
    RenderTeamCards(0u, 5u, kBlueTeamTop, kBlueFrameColor);
    m_ImageUI.End();
}
```

아래로 교체:

```cpp
void CScene_MatchLoading::OnRender()
{
    m_MatchLoadingUI.Render();
}
```

`CScene_MatchLoading::Create` 정의 바로 아래의 기존
`BuildChampionCards`부터 파일 끝 `RenderTeamCards`까지 삭제한다.

삭제할 시작/끝 anchor:

```cpp
void CScene_MatchLoading::BuildChampionCards()
{
    ShutdownMatchLoadingTextures();
```

```cpp
        m_ImageUI.DrawSourceRectOutline(cardRect, vFrameColor, 2.f);
    }
}
```

#### 7-2-5. `C:/Users/user/Desktop/Winters/Client/Public/Scene/Scene_InGame.h`

기존 include:

```cpp
#include "UI/ImageScenePresenter.h"
```

아래로 교체:

```cpp
#include "UI/MatchLoadingPresenter.h"
```

기존 member:

```cpp
    bool_t m_bAuthoritativeStartPresenterReady = false;
    CImageScenePresenter m_AuthoritativeStartPresenter{};
```

아래로 교체:

```cpp
    bool_t m_bAuthoritativeStartPresenterReady = false;
    CMatchLoadingPresenter m_AuthoritativeStartPresenter{};
```

#### 7-2-6. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGameLifecycle.cpp`

기존 presenter 초기화:

```cpp
        m_bAuthoritativeStartPresenterReady =
            m_AuthoritativeStartPresenter.Initialize(
            L"Texture/UI/MatchLoadingBackground.png",
            g_iWinSizeX,
            g_iWinSizeY);
        if (!m_bAuthoritativeStartPresenterReady)
        {
            Winters::DevSmoke::Log(
                "[InGameBootstrap] authoritative start presenter unavailable; world remains hidden\n");
        }
```

아래로 교체:

```cpp
        const bool_t bPresenterInitialized =
            m_AuthoritativeStartPresenter.Initialize(gameContext);
        m_bAuthoritativeStartPresenterReady =
            bPresenterInitialized &&
            m_AuthoritativeStartPresenter.HasCompleteRosterPresentation();
        Winters::DevSmoke::Log(
            "[InGameBootstrap] authoritative start presenter cards=%u/%u ready=%u\n",
            m_AuthoritativeStartPresenter.GetChampionCardCount(),
            m_AuthoritativeStartPresenter.GetExpectedChampionCardCount(),
            m_bAuthoritativeStartPresenterReady ? 1u : 0u);
        if (!m_bAuthoritativeStartPresenterReady)
        {
            Winters::DevSmoke::Log(
                "[InGameBootstrap] authoritative start presenter incomplete; world remains hidden\n");
        }
```

#### 7-2-7. `C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGameRender.cpp`

기존 waiting branch:

```cpp
    if (m_bAwaitingInitialAuthoritativeSnapshot)
    {
        if (m_bAuthoritativeStartPresenterReady &&
            m_AuthoritativeStartPresenter.Begin())
        {
            m_AuthoritativeStartPresenter.DrawBackground();
            m_AuthoritativeStartPresenter.End();
        }
        return;
    }
```

아래로 교체:

```cpp
    if (m_bAwaitingInitialAuthoritativeSnapshot)
    {
        if (m_bAuthoritativeStartPresenterReady)
            m_AuthoritativeStartPresenter.Render();
        return;
    }
```

#### 7-2-8. `C:/Users/user/Desktop/Winters/Client/Include/Client.vcxproj`

기존 코드:

```xml
    <ClCompile Include="..\Private\UI\ImageScenePresenter.cpp" />
```

바로 아래에 추가:

```xml
    <ClCompile Include="..\Private\UI\MatchLoadingPresenter.cpp" />
```

기존 코드:

```xml
    <ClInclude Include="..\Public\UI\ImageScenePresenter.h" />
```

바로 아래에 추가:

```xml
    <ClInclude Include="..\Public\UI\MatchLoadingPresenter.h" />
```

#### 7-2-9. `C:/Users/user/Desktop/Winters/Client/Include/Client.vcxproj.filters`

기존 코드:

```xml
    <ClInclude Include="..\Public\UI\ImageScenePresenter.h">
      <Filter>05. UI\10. ImageScenePresenter</Filter>
    </ClInclude>
```

바로 아래에 추가:

```xml
    <ClInclude Include="..\Public\UI\MatchLoadingPresenter.h">
      <Filter>05. UI\10. ImageScenePresenter</Filter>
    </ClInclude>
```

기존 코드:

```xml
    <ClCompile Include="..\Private\UI\ImageScenePresenter.cpp">
      <Filter>05. UI\10. ImageScenePresenter</Filter>
    </ClCompile>
```

바로 아래에 추가:

```xml
    <ClCompile Include="..\Private\UI\MatchLoadingPresenter.cpp">
      <Filter>05. UI\10. ImageScenePresenter</Filter>
    </ClCompile>
```

### 7-3. 검증

```text
정적:
- background-only waiting render 호출이 0개이고 MatchLoading/InGame 둘 다 CMatchLoadingPresenter::Render를 사용한다.
- Ready/GameStart/Snapshot, roster spawn, fountain 좌표 코드는 diff 0이다.
- `git diff --check -- Client/Public/UI/MatchLoadingPresenter.h Client/Private/UI/MatchLoadingPresenter.cpp Client/Public/Scene/Scene_MatchLoading.h Client/Private/Scene/Scene_MatchLoading.cpp Client/Public/Scene/Scene_InGame.h Client/Private/Scene/Scene_InGameLifecycle.cpp Client/Private/Scene/Scene_InGameRender.cpp Client/Include/Client.vcxproj Client/Include/Client.vcxproj.filters`
- live `Client/Bin/Release/WintersGame.exe`를 건드리지 않는 아래 격리 빌드가 통과한다.

검증 명령:
```powershell
$isolatedRoot = 'C:\Users\user\Desktop\Winters\.codex-build\match-loading-presenter'
$isolatedOut = Join-Path $isolatedRoot 'out'
$isolatedInt = Join-Path $isolatedRoot 'int'
New-Item -ItemType Directory -Force -Path $isolatedOut, $isolatedInt | Out-Null
Copy-Item -LiteralPath 'Shared\GameSim\Bin\Release\WintersGameSim.lib' `
    -Destination (Join-Path $isolatedOut 'WintersGameSim.lib') -Force
$msbuild = 'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe'
$buildArgs = @(
    'Client\Include\Client.vcxproj',
    '/t:Build',
    '/p:Configuration=Release',
    '/p:Platform=x64',
    '/p:BuildProjectReferences=false',
    "/p:OutDir=$isolatedOut\",
    "/p:IntDir=$isolatedInt\",
    '/p:PreBuildEventUseInBuild=false',
    '/p:PostBuildEventUseInBuild=false',
    '/m:1'
)
& $msbuild @buildArgs
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
```

Release 수동:
- 클라이언트 A를 먼저 준비시키고 B를 늦게 진입시킨다.
- A/B 각각 로그에 `authoritative start presenter cards=N/N`, N>0가 한 번 보인다.
- A는 기다리는 동안 챔피언 카드가 사라지지 않고, B Ready 뒤 카드 화면에서 권위 우물 스폰 첫 프레임으로 전환한다.
- 두 클라이언트 모두 `[InGameBootstrap] authoritative start barrier released snapshot=N`, N>0 뒤에만 world를 보인다.
- A/B의 빠른 순서를 뒤집어 같은 계약을 한 번 반복한다.
- Debug에서 loadscreen path 하나를 의도적으로 실패시킨 경우 `cards=N/M ready=0`이고
  첫 valid Snapshot 전 world/input이 열리지 않는 fail-closed 계약을 별도 확인한다.

미검증:
- 사용자가 현재 실행 중인 Client 2/Server 1을 닫기 전에는 live Release exe를 덮어쓰거나 재기동하지 않는다. 격리 OutDir build까지만 수행한다.
```

### 7-4. 독립 서브에이전트 비평

- 비평 주체: `/root/integration_verification_critic`
- Root cause — **수용**. 빠른 client는 `Scene_MatchLoading::OnExit`에서 card texture를
  해제한 뒤 `Scene_InGame`의 background-only branch로 진입한다. 느린 client는 아직
  MatchLoading이라 카드가 남는다. 서버 spawn/formation/Hello guard는 원인이 아니다.
- P1 MatchLoading에 계속 머물거나 Ready를 앞당기는 수정은 deadlock/callback gap을
  만든다 — **수용**. 씬 전환·SendReady·Snapshot 배리어는 변경하지 않는다.
- P1 background 성공만으로 presenter ready를 판정하면 카드 load 실패 때 같은 증상이
  남는다 — **수용**. `expectedCardCount == loadedCardCount > 0`를 network InGame
  presenter 성공 조건에 추가하고 bounded log를 남긴다.
- cross-scene ownership move보다 stable MatchContext 독립 rebuild가 future
  scene resource clear와 GPU handle 수명에 안전하다 — **수용**.
- 1차 델타 재비평: P0 0 / P1 2. 기존 파일 exact block과 live Release를 보호하는
  격리 빌드 명령이 부족했다 — **수용**. §7-2-3~§7-2-9에 exact anchor/교체를,
  §7-3에 `BuildProjectReferences=false`, 격리 OutDir/IntDir, build-event 억제와
  GameSim lib 사전 배치를 포함한 명령을 추가했다.
- 2차 델타 재비평: **P0 0 / P1 0, accepted/held P0/P1 0 — 계획 게이트 PASS**.
- P2 `<string>` 직접 include 유지 제안 — **기각**. 기존 `std::wstring` 사용은 삭제되는
  `BuildChampionCards` 안에만 있고 새 presenter cpp가 `<string>`을 직접 include한다.
- P2 mismatch 검증의 영구 차단 오해 — **수용**. §7-3 문구를 “첫 valid Snapshot 전”
  fail-closed 계약으로 한정했다.
