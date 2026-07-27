Session - late-join 동시 스폰·장로 드래곤 사거리·챔피언 AI 전투/파밍 중재·블루 재생·다중 클라이언트 사운드·리 신 E를 권위/표현 경계에서 수정
좌표: 신규 좌표 후보 · 축: C7 권위와 정합성 · C8 검증이 병목
관련: `2026-07-18_CHAMPION_AI_AGGRESSION_MID_GROUP_YONE_COMBO_MINION_STUCK_PLAN.md`, `2026-07-19_JUNGLE_OBJECTIVE_ENDGAME_BUFFS_BALANCE_LAB_PLAN.md`, `2026-07-24_ITEM_HEALTH_FOUNTAIN_PENTAGON_MELEE_AI_RESULT.md`

## 1. 결정 기록

① 문제·제약: Elder Dragon authored BA는 3.0m이고, Irelia/Sylas 전투 중 최대 수 초 정지하며, 적 챔피언+미니언 중첩 시 0.20초 AI 재결정마다 점유 좌표 Move가 반복된다. Blue는 런타임에서 고정 30 mana/s로도 느리고, 3클라이언트 FMOD 출력이 동시에 합산된다.
② 순진한 해법의 실패: `Champion Scan`과 `Farm Priority`를 전 챔피언 동일화하면 `Farm Priority=1.26`인 Ashe 기준으로 근접 봇의 farm utility만 26% 높여 교전을 더 늦춘다. 공격력/이동속도·개별 효과음 볼륨 조절도 각각 사거리·타깃 중재·프로세스 믹스 원인을 고치지 못한다.
③ 메커니즘: Irelia 초기 scan만 9m 군집에 맞추고, cooldown/resource-blocked skill combo step은 건너뛴 뒤 같은 결정에서 skill/BA fallback까지 진행하며 전투/일반 farm fallback BA만 authoritative AttackChase에 맡긴다. BA step에서는 authored combo maxRange보다 source/target radius를 포함한 executor effective range를 최종 공격 합법성으로 우선한다. Dragon BA는 5m, Blue는 최대 마나의 10%/s다. Engine은 generic focus-mute opt-in만 제공하고 LoL Client만 활성화한다.
④ 대조: 공격 대상 위치로 직접 Move하는 안 대신 기존 `BasicAttack -> CommandExecutor -> AttackChase` 경로를 재사용한다. 비활성 클라이언트 사운드는 stop/restart 대신 master mute로 재생 위치와 사용자 볼륨을 보존한다.
⑤ 대가: Irelia가 적을 2m 일찍 인식하고 Dragon 유효 중심 사거리가 약 2m 늘며, Blue는 마나 최대치에 비례한다. 포커스가 다른 앱으로 가면 모든 Winters 클라이언트가 음소거되므로 다중 창 동시 청취가 필요해지는 순간 이 선택은 틀린다.
운영 배분: 바닥 70%는 AI/오브젝트 결정론 probe·데이터 생성·Release `/m:1` 빌드, 천장 30%는 3클라이언트 포커스 전환과 실제 교전/Dragon 접점 수동 캡처에 쓴다.
권위 경계: Bot AI는 계속 `GameCommand` 생산자이며 Transform/HP/cooldown을 직접 변경하지 않는다. Dragon/Blue 결과는 Shared/Server GameSim, 사운드 mute는 Engine presentation이 소유한다.

## 2. 현재 코드 증거와 반영 코드

### 2-1. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`

먼저 `Shared/GameSim/Components/ChampionAIComponent.h`의 기존 tail:

```cpp
    u64_t teamPingExpireTick = 0u;
    Vec3 teamPingAnchor{};
    eTeamPingKind teamPingKind = eTeamPingKind::None;
    bool_t bTeamPingObjectiveActive = false;
    u8_t reservedTeamPingAlignment[2]{};
};
```

아래로 교체한다. 새 pending 상태를 tail에 배치해 기존 직렬화/체크포인트 field
offset을 보존하고 size 증가만 명시적으로 계약한다.

```cpp
    u64_t teamPingExpireTick = 0u;
    Vec3 teamPingAnchor{};
    eTeamPingKind teamPingKind = eTeamPingKind::None;
    bool_t bTeamPingObjectiveActive = false;
    u8_t reservedTeamPingAlignment[2]{};

    EntityID pendingBasicAttackTarget = NULL_ENTITY;
    u32_t pendingBasicAttackSequence = 0u;
    bool_t bPendingBasicAttackAdvancesCombo = false;
    u8_t reservedPendingBasicAttackAlignment[7]{};
};
```

같은 파일의 기존 ABI assert tail:

```cpp
static_assert(offsetof(ChampionAIComponent, teamPingExpireTick) == 2992u);
static_assert(offsetof(ChampionAIComponent, teamPingAnchor) == 3000u);
static_assert(offsetof(ChampionAIComponent, teamPingKind) == 3012u);
static_assert(sizeof(ChampionAIComponent) == 3016u);
static_assert(std::is_trivially_copyable_v<ChampionAIComponent>);
```

아래로 교체한다. 기존 offset은 그대로이고 새 tail offset/size만 추가한다.

```cpp
static_assert(offsetof(ChampionAIComponent, teamPingExpireTick) == 2992u);
static_assert(offsetof(ChampionAIComponent, teamPingAnchor) == 3000u);
static_assert(offsetof(ChampionAIComponent, teamPingKind) == 3012u);
static_assert(offsetof(ChampionAIComponent, pendingBasicAttackTarget) == 3016u);
static_assert(offsetof(ChampionAIComponent, pendingBasicAttackSequence) == 3020u);
static_assert(
    offsetof(ChampionAIComponent, bPendingBasicAttackAdvancesCombo) == 3024u);
static_assert(sizeof(ChampionAIComponent) == 3032u);
static_assert(std::is_trivially_copyable_v<ChampionAIComponent>);
```

이 pending state는 AI가 제출한 deferred BA가 `AttackChase`에 머무는 동안 authored
combo step을 소비하지 않으며, 같은 sequence의 `ActionStateComponent` basic attack과
matching `CombatActionComponent`의 lock/end가 모두 끝난 뒤에만 step을 commit한다.

`EmitBasicAttackCommand`는 immediate-only를 기본으로 유지하고 마지막 인자
`bAllowDeferredAttackChase=false`를 추가한다. 기존 cooldown/range 두 gate를 각각
`if (!bAllowDeferredAttackChase && ...)`로 감싼다. 따라서 last-hit 첫 BA와
structure/debug 호출은 기존 즉시 계약을 지키고, 명시적으로 opt-in한 combat/farm
호출만 cooldown/out-of-range 공격 의도를 executor에 제출한다.

signature 기존:

```cpp
        const char* reason,
        std::vector<GameCommand>& outCommands)
```

아래로 교체:

```cpp
        const char* reason,
        std::vector<GameCommand>& outCommands,
        bool_t bAllowDeferredAttackChase = false)
```

cooldown gate 기존:

```cpp
        if (!IsSkillReady(world, self, static_cast<u8_t>(eSkillSlot::BasicAttack)))
```

아래로 교체:

```cpp
        if (!bAllowDeferredAttackChase &&
            !IsSkillReady(
                world,
                self,
                static_cast<u8_t>(eSkillSlot::BasicAttack)))
```

range gate 기존:

```cpp
        if (attackRange > 0.f &&
            WintersMath::DistanceSqXZ(selfPos, targetPos) >
                effectiveRange * effectiveRange)
```

`ai.lastAction = action;` 바로 앞에 아래를 추가해 같은 deferred target의 기존
AttackChase를 새 명령/새 path로 덮지 않는다.

```cpp
        if (bAllowDeferredAttackChase &&
            world.HasComponent<AttackChaseComponent>(self))
        {
            const AttackChaseComponent& chase =
                world.GetComponent<AttackChaseComponent>(self);
            if (chase.bActive &&
                chase.target == target &&
                chase.commandKind ==
                    static_cast<u8_t>(eCommandKind::BasicAttack))
            {
                ai.lastAction = action;
                return true;
            }
        }
```

파일 include의 `ChampionAIComponent.h` 아래에 추가:

```cpp
#include "Shared/GameSim/Components/AttackChaseComponent.h"
#include "Shared/GameSim/Components/ActionStateComponent.h"
```

아래로 교체:

```cpp
        if (!bAllowDeferredAttackChase &&
            attackRange > 0.f &&
            WintersMath::DistanceSqXZ(selfPos, targetPos) >
                effectiveRange * effectiveRange)
```

다음 4개 호출만 각각 기존 block 전체를 교체한다.

Yasuo 기존:

```cpp
        if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
            target, eChampionAIAction::AttackChampion, "yasuo-ba-champion", outCommands))
        {
            return true;
        }
```

아래로 교체:

```cpp
        if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
            target, eChampionAIAction::AttackChampion, "yasuo-ba-champion",
            outCommands, true))
        {
            return true;
        }
```

post-combo 기존:

```cpp
            if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
                target, eChampionAIAction::AttackChampion,
                "post-combo-attack-champion-ba", outCommands))
            {
                return true;
            }
```

아래로 교체:

```cpp
            if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
                target, eChampionAIAction::AttackChampion,
                "post-combo-attack-champion-ba", outCommands, true))
            {
                return true;
            }
```

일반 champion fallback 기존:

```cpp
        if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
            target, eChampionAIAction::AttackChampion, "lane-attack-champion-ba", outCommands))
        {
            return true;
        }
```

아래로 교체:

```cpp
        if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
            target, eChampionAIAction::AttackChampion, "lane-attack-champion-ba",
            outCommands, true))
        {
            return true;
        }
```

일반 farm fallback 기존:

```cpp
        if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
            ctx.enemyMinion, eChampionAIAction::AttackMinion,
            "lane-attack-minion-ba", outCommands))
        {
            return true;
        }
```

아래로 교체:

```cpp
        if (EmitBasicAttackCommand(world, tc, self, ai, champion.id, selfPos,
            ctx.enemyMinion, eChampionAIAction::AttackMinion,
            "lane-attack-minion-ba", outCommands, true))
        {
            return true;
        }
```

다음 호출은 `true`를 추가하지 않는다.

```text
- TryExecuteMinionFarm의 첫 basic-attack last-hit
- structure BA
- debug override BA
- Jax dive BA 두 곳
```

Jax dive는 별도 `divePhase` commit 상태기계이며 이 세션의 관측 챔피언
Irelia/Fiora/Yone/Sylas 범위에 없다. phase pending-commit 없이 BA 두 곳만
deferred로 여는 부분 수정은 실제 타격 전 phase를 넘기므로 기각하고 현행을 유지한다.

`ClearChampionAICombo` 기존:

```cpp
    void ClearChampionAICombo(ChampionAIComponent& ai)
    {
        ai.comboTarget = NULL_ENTITY;
        ai.comboStep = 0u;
        ai.bYonePostReturnUltimatePending = false;
    }
```

아래로 교체:

```cpp
    void ClearChampionAICombo(ChampionAIComponent& ai)
    {
        ai.comboTarget = NULL_ENTITY;
        ai.comboStep = 0u;
        ai.pendingBasicAttackTarget = NULL_ENTITY;
        ai.pendingBasicAttackSequence = 0u;
        ai.bPendingBasicAttackAdvancesCombo = false;
        ai.bYonePostReturnUltimatePending = false;
    }
```

`TryEmitAttackChampionCombo`의 기존 exact anchor:

```cpp
        const u8_t stepCount = std::min(combo.stepCount, static_cast<u8_t>(10u));
        const u8_t index = static_cast<u8_t>(ai.comboStep % stepCount);
        const ChampionAIComboStep& step = combo.steps[index];

        // Yone's final E2 entry is a return-decision gate, not an unconditional
```

`const ChampionAIComboStep& step = combo.steps[index];` 아래, Yone 주석 위에 다음
local helper와 이어지는 pending commit block을 순서대로 추가한다.

```cpp
        const auto AdvanceComboStep = [&]()
        {
            const u8_t nextComboStep =
                static_cast<u8_t>((index + 1u) % stepCount);
            ai.comboStep = nextComboStep;
            if (nextComboStep == 0u)
                CompleteChampionAICombo(ai, ctx);
        };
        const auto ClearPendingBasicAttack = [&]()
        {
            ai.pendingBasicAttackTarget = NULL_ENTITY;
            ai.pendingBasicAttackSequence = 0u;
            ai.bPendingBasicAttackAdvancesCombo = false;
        };
        const auto TrackSubmittedBasicAttack =
            [&](size_t commandCountBefore, bool_t bAdvanceOnCommit)
            {
                u32_t sequence = 0u;
                if (outCommands.size() > commandCountBefore)
                {
                    sequence = outCommands.back().sequenceNum;
                }
                else if (world.HasComponent<AttackChaseComponent>(self))
                {
                    const AttackChaseComponent& chase =
                        world.GetComponent<AttackChaseComponent>(self);
                    if (chase.bActive &&
                        chase.target == target &&
                        chase.commandKind ==
                            static_cast<u8_t>(eCommandKind::BasicAttack))
                    {
                        sequence = chase.sequenceNum;
                    }
                }
                if (sequence == 0u)
                    return false;

                ai.pendingBasicAttackTarget = target;
                ai.pendingBasicAttackSequence = sequence;
                ai.bPendingBasicAttackAdvancesCombo = bAdvanceOnCommit;
                return true;
            };
        const auto SubmitComboBasicAttack =
            [&](bool_t bAdvanceOnCommit)
            {
                const size_t commandCountBefore = outCommands.size();
                if (!EmitBasicAttackCommand(
                    world,
                    tc,
                    self,
                    ai,
                    champion.id,
                    selfPos,
                    target,
                    eChampionAIAction::AttackChampion,
                    "combo-attack-champion-ba-chase",
                    outCommands,
                    true))
                {
                    return false;
                }
                return TrackSubmittedBasicAttack(
                    commandCountBefore,
                    bAdvanceOnCommit);
            };
        const auto TryEmitActiveComboFallback = [&]()
        {
            const ChampionAIProfile& profile =
                GetChampionAIProfile(champion.id);
            if (TryEmitAttackChampionSkill(
                world,
                tc,
                self,
                ai,
                champion,
                selfPos,
                target,
                profile,
                ctx,
                outCommands))
            {
                return true;
            }
            if (SubmitComboBasicAttack(false))
                return true;
            return true;
        };
```

위 helper 바로 아래, 위 exact anchor의 Yone E2 주석보다 먼저 pending commit 검사를
추가한다.
deferred order가 chase 중이면 아무 명령도 다시 제출하지 않고 `Running`을 유지한다.
같은 sequence의 실제 `CombatAction` lock/end가 끝난 뒤에만 authored BA step을
전진시킨다.

```cpp
        if (ai.pendingBasicAttackSequence != 0u)
        {
            const ActionStateComponent* pAction =
                world.HasComponent<ActionStateComponent>(self)
                    ? &world.GetComponent<ActionStateComponent>(self)
                    : nullptr;
            const CombatActionComponent* pCombat =
                world.HasComponent<CombatActionComponent>(self)
                    ? &world.GetComponent<CombatActionComponent>(self)
                    : nullptr;
            const bool_t bActionMatches =
                ai.pendingBasicAttackTarget == target &&
                pAction &&
                pAction->actionId ==
                    static_cast<u16_t>(eActionStateId::BasicAttack) &&
                pAction->commandSequence == ai.pendingBasicAttackSequence;
            const bool_t bCombatMatches =
                !pCombat ||
                (pCombat->eKind == eCombatActionKind::BasicAttack &&
                    pCombat->entityTarget == ai.pendingBasicAttackTarget &&
                    pCombat->uSequenceNum == ai.pendingBasicAttackSequence);
            u64_t completionTick = pAction ? pAction->lockEndTick : 0ull;
            if (pCombat && bCombatMatches)
                completionTick = std::max(completionTick, pCombat->uEndTick);
            const bool_t bExecuted =
                bActionMatches &&
                bCombatMatches &&
                tc.tickIndex > completionTick;
            if (bExecuted)
            {
                const bool_t bAdvance =
                    ai.bPendingBasicAttackAdvancesCombo;
                ClearPendingBasicAttack();
                if (bAdvance)
                    AdvanceComboStep();
                return true;
            }
            if (bActionMatches &&
                bCombatMatches &&
                tc.tickIndex <= completionTick)
            {
                return true;
            }

            const bool_t bStillChasing =
                ai.pendingBasicAttackTarget == target &&
                world.HasComponent<AttackChaseComponent>(self) &&
                world.GetComponent<AttackChaseComponent>(self).bActive &&
                world.GetComponent<AttackChaseComponent>(self).target == target &&
                world.GetComponent<AttackChaseComponent>(self).sequenceNum ==
                    ai.pendingBasicAttackSequence;
            if (bStillChasing)
                return true;

            ClearPendingBasicAttack();
        }
```

`TryEmitAttackChampionCombo`의 `if (!CanUseComboStep(...))` 본문을 아래 전문으로
교체한다. 비공간 실패(cooldown/resource/stage unavailable)를 거리보다 먼저
처리한다. fresh combo는 clear 후 caller fallback, active combo는 step을 넘긴 뒤
같은 함수에서 skill/BA fallback을 발행해 `Failure -> ClearCombo`로 떨어지지 않는다.

```cpp
        if (!CanUseComboStep(world, tc, self, champion.id, step, ctx))
        {
            const bool_t bBasicAttackStep =
                step.slot == static_cast<u8_t>(eSkillSlot::BasicAttack);
            if (bBasicAttackStep)
            {
                if (SubmitComboBasicAttack(true))
                    return true;
                if (!bWasActive)
                    ClearChampionAICombo(ai);
                return bWasActive;
            }

            const bool_t bStageUnavailable =
                step.itemId == 2u &&
                !IsStage2ComboStepReady(
                    world,
                    tc,
                    self,
                    champion.id,
                    step,
                    ctx);
            const bool_t bResourceUnavailable =
                step.itemId != 2u &&
                !HasSufficientSkillResource(
                    world,
                    tc,
                    self,
                    champion.id,
                    step.slot);
            const bool_t bCooldownUnavailable =
                step.itemId != 2u &&
                !IsSkillReady(world, self, step.slot);
            if (bStageUnavailable ||
                bResourceUnavailable ||
                bCooldownUnavailable)
            {
                SetChampionAIBlockReason(
                    ai,
                    eChampionAIDecisionBlockReason::SkillCooldown);
                if (!bWasActive)
                {
                    ClearChampionAICombo(ai);
                    return false;
                }

                AdvanceComboStep();
                return TryEmitActiveComboFallback();
            }

            if (ctx.enemyDistance > 0.f)
            {
                f32_t maxRange = step.maxRange;
                if (maxRange <= 0.f)
                {
                    maxRange = GameplayDefinitionQuery::ResolveSkillRange(
                        world,
                        self,
                        tc,
                        champion.id,
                        step.slot);
                }
                if (maxRange <= 0.f || ctx.enemyDistance <= maxRange)
                {
                    if (!bWasActive)
                    {
                        ClearChampionAICombo(ai);
                        return false;
                    }
                    AdvanceComboStep();
                    return TryEmitActiveComboFallback();
                }

                Vec3 targetPos{};
                if (TryGetPosition(world, target, targetPos))
                {
                    const bool_t bMoveEmitted = EmitMoveCommand(
                        world,
                        tc,
                        self,
                        ai,
                        champion.id,
                        selfPos,
                        targetPos,
                        eChampionAIAction::AttackChampion,
                        "combo-attack-champion-chase",
                        outCommands);
                    return bMoveEmitted || ai.comboTarget != NULL_ENTITY;
                }
            }

            ClearChampionAICombo(ai);
            return false;
        }
```

위 block 바로 다음의 기존 exact anchor:

```cpp
        if (EmitChampionAIComboStep(world, tc, self, ai, champion, selfPos,
            target, step, outCommands))
```

이 anchor 바로 위에 아래 block을 추가해 사용 가능한 authored BA도 실제 실행 전에는
step을 소비하지 않는다.

```cpp
        if (step.slot == static_cast<u8_t>(eSkillSlot::BasicAttack))
            return SubmitComboBasicAttack(true);
```

BA authored combo `maxRange=1.75`는 AI가 공격 의도를 내는 사전 gate로 사용하지
않는다. executor의 source/target radius 포함 effective range가 즉시 타격 대
AttackChase의 최종 판정이다.

### 2-1a. pending BA 수명주기 초기화

`Server/Private/Game/GameRoom.cpp`의 `ResetChampionAIForLifecycle` 기존 target/combo
초기화:

```cpp
        ai.alliedWave = NULL_ENTITY;
        ai.comboTarget = NULL_ENTITY;
        ai.lowHpEnemyChampion = NULL_ENTITY;
        ai.diveTarget = NULL_ENTITY;
```

아래로 교체해 death/respawn 양쪽에서 stale pending sequence를 제거한다.

```cpp
        ai.alliedWave = NULL_ENTITY;
        ai.comboTarget = NULL_ENTITY;
        ai.pendingBasicAttackTarget = NULL_ENTITY;
        ai.pendingBasicAttackSequence = 0u;
        ai.bPendingBasicAttackAdvancesCombo = false;
        ai.lowHpEnemyChampion = NULL_ENTITY;
        ai.diveTarget = NULL_ENTITY;
```

`Server/Private/Game/GameRoomCommands.cpp`의 destroyed-target reference clear 기존:

```cpp
            bDecisionTargetCleared =
                ClearReference(ai.comboTarget) || bDecisionTargetCleared;
            bDecisionTargetCleared =
                ClearReference(ai.lowHpEnemyChampion) || bDecisionTargetCleared;
```

아래로 교체한다. pending target이 파괴되면 sequence와 advance flag도 원자적으로
지워 다음 AI target에 이전 공격 커밋이 전파되지 않게 한다.

```cpp
            bDecisionTargetCleared =
                ClearReference(ai.comboTarget) || bDecisionTargetCleared;
            if (ClearReference(ai.pendingBasicAttackTarget))
            {
                ai.pendingBasicAttackSequence = 0u;
                ai.bPendingBasicAttackAdvancesCombo = false;
                bDecisionTargetCleared = true;
            }
            bDecisionTargetCleared =
                ClearReference(ai.lowHpEnemyChampion) || bDecisionTargetCleared;
```

### 2-2. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`

`HandleBasicAttack`는 player만 cooldown 검사 전에 chase order를 보관한다. AI도 같은 order를 보관하되 `bSustain=false`를 유지해 한 번의 타격 뒤 재판단하게 한다.

기존 코드:

```cpp
    const bool_t bSustainOrder = ShouldSustainAttackChase(world, cmd);
    if (bSustainOrder)
        UpsertAttackChaseOrder(world, cmd, 0.f);
```

아래로 교체:

```cpp
    const bool_t bSustainOrder = ShouldSustainAttackChase(world, cmd);
    UpsertAttackChaseOrder(world, cmd, 0.f);
```

반복 order/path 보존은 `EmitBasicAttackCommand`의 active-chase 흡수와 combo pending
검사에서 해결하므로 `UpsertAttackChaseOrder` 자체는 더 수정하지 않는다.

### 2-3. `C:/Users/user/Desktop/Winters/Data/LoL/ServerPrivate/AI/ChampionAIGameplayDefs.json`

Irelia의 초기 적 인식 반경만 현재 Fiora/Sylas/Yone와 같은 9m로 맞춘다.

기존 코드:

```json
      "champion": "IRELIA",
      "preferredRange": 1.75,
      "championScanRange": 7.0,
```

아래로 교체:

```json
      "champion": "IRELIA",
      "preferredRange": 1.75,
      "championScanRange": 9.0,
```

`Farm Priority`는 `minionPressureWeight * lastHitWeight`이므로 변경하지 않는다. 현재 Irelia 0.9975, Sylas 0.95, Fiora 0.99, Yone 0.9975이며 사용자가 본 1.265는 Ashe의 farm 성향이다.

### 2-4. `C:/Users/user/Desktop/Winters/Data/LoL/ServerPrivate/Gameplay/SpawnObjectGameplayDefs.json`

현재 Map11 Dragon은 항상 Elder Dragon이며 subKind 1의 authored base attack range를 3m에서 5m로 늘린다. source radius 2.2와 champion spatial radius는 기존 effective range 계산에서 그대로 더한다.

기존 코드:

```json
      "radius": 2.2,
      "attackRange": 3.0,
      "attackDamage": 90.0,
```

아래로 교체:

```json
      "radius": 2.2,
      "attackRange": 5.0,
      "attackDamage": 90.0,
```

### 2-5. Blue 재생 — 사용자 확정 A

사용자는 `blueManaRegenMaxPercentPerSec=10.0`, 즉 최대 마나의 10%/s를
선택했다. flat 10 mana/s가 아니다. 아래 이름·단위·기본값을 원자적으로 바꾼다.

`Data/LoL/ServerPrivate/Gameplay/EconomyGameplayDefs.json` 기존:

```json
    "blueManaRegenPerSec": 50.0,
```

아래로 교체:

```json
    "blueManaRegenMaxPercentPerSec": 10.0,
```

`Data/LoL/Schemas/EconomyGameplayDefs.json.schema.json`의 required 기존:

```json
        "blueManaRegenPerSec",
```

아래로 교체:

```json
        "blueManaRegenMaxPercentPerSec",
```

같은 schema의 property 기존:

```json
        "blueManaRegenPerSec": { "type": "number", "minimum": 0 },
```

아래로 교체:

```json
        "blueManaRegenMaxPercentPerSec": {
          "type": "number",
          "minimum": 0,
          "maximum": 100
        },
```

`Shared/GameSim/Definitions/EconomyGameplayDef.h` 기존:

```cpp
    f32_t blueManaRegenPerSec = 50.f;
```

아래로 교체:

```cpp
    f32_t blueManaRegenMaxPercentPerSec = 10.f;
```

`Server/Private/Data/RuntimeGameplayDefinitionOverlay.cpp` 기존:

```cpp
        { "blueManaRegenPerSec", &ObjectiveGameplayDef::blueManaRegenPerSec },
```

아래로 교체:

```cpp
        {
            "blueManaRegenMaxPercentPerSec",
            &ObjectiveGameplayDef::blueManaRegenMaxPercentPerSec
        },
```

`Tools/LoLData/Build-LoLDefinitionPack.py` 기존:

```python
    ("blueManaRegenPerSec", 50.0),
```

아래로 교체:

```python
    ("blueManaRegenMaxPercentPerSec", 10.0),
```

### 2-6. `C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/Buff/BuffSystem.cpp`

기존 코드:

```cpp
                    mana->fCurrent = (std::min)(mana->fMaximum,
                        mana->fCurrent + tuning.blueManaRegenPerSec * tc.fDt);
```

아래로 교체:

```cpp
                    const f32_t manaPerSec =
                        mana->fMaximum *
                        (std::max)(
                            0.f,
                            tuning.blueManaRegenMaxPercentPerSec) *
                        0.01f;
                    mana->fCurrent = (std::min)(
                        mana->fMaximum,
                        mana->fCurrent + manaPerSec * tc.fDt);
```

### 2-7. `C:/Users/user/Desktop/Winters/Client/Private/UI/ChampionTuner.cpp`

objective allowlist 기존:

```cpp
            "elderExecuteThresholdRatio", "blueManaRegenPerSec",
```

아래로 교체:

```cpp
            "elderExecuteThresholdRatio",
            "blueManaRegenMaxPercentPerSec",
```

기존 코드:

```cpp
                EditFloat(objectives, "blueManaRegenPerSec", "Blue Mana / Sec", draft.bEconomyDirty, "%.1f");
```

아래로 교체:

```cpp
                EditFloat(
                    objectives,
                    "blueManaRegenMaxPercentPerSec",
                    "Blue Max Mana % / Sec",
                    draft.bEconomyDirty,
                    "%.1f");
```

### 2-8. Multi-client audio — 사용자 확정 A, Engine generic opt-in

Engine은 기본 비활성 generic API만 소유한다. LoL `CGameApp::OnInit`만 opt-in한다.
따라서 다른 Winters 제품/editor에는 영향이 없고, OBS/CMD가 foreground면 모든
LoL client가 mute된다.

`Engine/Public/Sound/Sound_Manager.h` 기존 public anchor:

```cpp
    void SetChannelVolume(eSoundChannel eChannel, f32_t fVolume);
    void SetMasterVolume (f32_t fVolume);

    // 매 프레임 Tick (CGameInstance 가 위임 호출)
    void Tick();
```

아래로 교체:

```cpp
    void SetChannelVolume(eSoundChannel eChannel, f32_t fVolume);
    void SetMasterVolume (f32_t fVolume);
    void SetMuteWhenApplicationInactive(bool_t bEnabled);

    // 매 프레임 Tick (CGameInstance 가 위임 호출)
    void Tick();
```

같은 파일 private anchor 기존:

```cpp
private:
    HRESULT Initialize();

    // 키(Resource/Sound 상대 경로, 예: L"BGM/Title.wav")를 캐시에서 찾거나
```

아래로 교체:

```cpp
private:
    HRESULT Initialize();
    void UpdateApplicationFocusMute();
    bool_t ApplyApplicationFocusMute(bool_t bMuted);

    // 키(Resource/Sound 상대 경로, 예: L"BGM/Title.wav")를 캐시에서 찾거나
```

멤버 끝 기존:

```cpp
    FMOD::System*                          m_pSystem = nullptr;
    FMOD::Channel*                         m_pChannels[SOUND_CHANNEL_COUNT]{};
    map<wstring_t, FMOD::Sound*>           m_mapSounds;
```

아래로 교체:

```cpp
    FMOD::System*                          m_pSystem = nullptr;
    FMOD::Channel*                         m_pChannels[SOUND_CHANNEL_COUNT]{};
    map<wstring_t, FMOD::Sound*>           m_mapSounds;
    bool_t                                 m_bMuteWhenApplicationInactive = false;
    bool_t                                 m_bFocusMuteInitialized = false;
    bool_t                                 m_bFocusMuted = false;
```

`Engine/Include/GameInstance.h` 기존:

```cpp
    void SetChannelVolume(eSoundChannel eChannel, f32_t fVolume);
    void SetMasterVolume(f32_t fVolume);
```

아래로 교체:

```cpp
    void SetChannelVolume(eSoundChannel eChannel, f32_t fVolume);
    void SetMasterVolume(f32_t fVolume);
    void SetMuteWhenApplicationInactive(bool_t bEnabled);
```

`EngineSDK/inc/GameInstance.h`는 반영 코드로 직접 편집하지 않는다. §3에서
`UpdateLib.bat`을 실행해 생성하고 Engine 원본과 동일성을 검증한다.

`Engine/Private/GameInstance.cpp` 기존:

```cpp
void CGameInstance::SetMasterVolume(f32_t fVolume)
{
    if (m_pSound_Manager) m_pSound_Manager->SetMasterVolume(fVolume);
}
```

아래로 교체:

```cpp
void CGameInstance::SetMasterVolume(f32_t fVolume)
{
    if (m_pSound_Manager) m_pSound_Manager->SetMasterVolume(fVolume);
}

void CGameInstance::SetMuteWhenApplicationInactive(bool_t bEnabled)
{
    if (m_pSound_Manager)
        m_pSound_Manager->SetMuteWhenApplicationInactive(bEnabled);
}
```

`Client/Private/GameApp.cpp` 기존:

```cpp
bool CGameApp::OnInit()
{
    CGameModuleRegistry::Instance().RegisterDefaults();
```

아래로 교체:

```cpp
bool CGameApp::OnInit()
{
    CGameInstance::Get()->SetMuteWhenApplicationInactive(true);
    CGameModuleRegistry::Instance().RegisterDefaults();
```

### 2-9. `Engine/Private/Sound/Sound_Manager.cpp`

include 기존:

```cpp
#include <set>
#include <string>
```

아래로 교체:

```cpp
#include <cstdio>
#include <set>
#include <string>
```

기존 `Tick`을 아래로 교체하고 함수를 바로 아래에 추가:

```cpp
void CSound_Manager::Tick()
{
    if (!m_pSystem)
        return;

    UpdateApplicationFocusMute();
    m_pSystem->update();
}

void CSound_Manager::SetMuteWhenApplicationInactive(bool_t bEnabled)
{
    m_bMuteWhenApplicationInactive = bEnabled;
    m_bFocusMuteInitialized = false;
    if (!bEnabled)
        ApplyApplicationFocusMute(false);
}

bool_t CSound_Manager::ApplyApplicationFocusMute(bool_t bMuted)
{
    if (!m_pSystem)
        return false;

    FMOD::ChannelGroup* pMaster = nullptr;
    const FMOD_RESULT groupResult =
        m_pSystem->getMasterChannelGroup(&pMaster);
    if (groupResult != FMOD_OK || !pMaster)
    {
        OutputDebugStringA("[Sound][FocusMute] master group unavailable\n");
        return false;
    }

    const FMOD_RESULT muteResult = pMaster->setMute(bMuted);
    if (muteResult != FMOD_OK)
    {
        OutputDebugStringA("[Sound][FocusMute] setMute failed\n");
        return false;
    }

    m_bFocusMuted = bMuted;
    m_bFocusMuteInitialized = true;
    return true;
}

void CSound_Manager::UpdateApplicationFocusMute()
{
    if (!m_bMuteWhenApplicationInactive)
        return;

    const HWND hForeground = GetForegroundWindow();
    DWORD foregroundProcessId = 0u;
    if (hForeground)
        GetWindowThreadProcessId(hForeground, &foregroundProcessId);

    const bool_t bShouldMute =
        foregroundProcessId != GetCurrentProcessId();
    if (m_bFocusMuteInitialized && m_bFocusMuted == bShouldMute)
        return;
    if (!ApplyApplicationFocusMute(bShouldMute))
        return;

    char message[128]{};
    sprintf_s(
        message,
        "[Sound][FocusMute] pid=%lu foregroundPid=%lu muted=%u\n",
        static_cast<unsigned long>(GetCurrentProcessId()),
        static_cast<unsigned long>(foregroundProcessId),
        bShouldMute ? 1u : 0u);
    OutputDebugStringA(message);
}
```

`setMute`는 master volume과 재생 cursor를 바꾸지 않는다. 상태가 바뀔 때만 FMOD
호출과 bounded transition 로그가 발생한다.

### 2-10. 회귀 probe와 데이터 표면 검증

`Tools/SimLab/main.cpp`의 `SpawnChampionAITestMinion` 기존:

```cpp
        world.AddComponent<MinionComponent>(entity, minion);
        world.AddComponent<TargetableTag>(entity);
```

아래로 교체해 executor가 실제 공격 가능한 fixture로 만든다.

```cpp
        world.AddComponent<MinionComponent>(entity, minion);
        HealthComponent health{};
        health.fCurrent = minion.hp;
        health.fMaximum = minion.maxHp;
        world.AddComponent<HealthComponent>(entity, health);
        world.AddComponent<TargetableTag>(entity);
```

`RunMeleeBasicAttackRangeContractProbe`의 경계값 기존:

```cpp
        constexpr f32_t kStableMeleeCenterDistance = 1.60f;
```

아래로 교체해 authored combo maxRange 1.75 바깥이지만 effective range 안인
2.5m를 검증한다.

```cpp
        constexpr f32_t kStableMeleeCenterDistance = 2.50f;
```

같은 probe의 기존 AI 방출/즉시 step 소비/실행 검사:

```cpp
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
```

아래로 교체한다. 첫 AI tick에서는 BA를 제출하되 step 3을 보존하고, executor의
`ActionState.commandSequence`가 같은 BA 실행을 증명한 뒤 action lock이 끝난 다음 AI
tick에서만 step 4로 commit한다. 이로써 “명령 제출”이 아니라 “실제 공격 시작”이
combo 진행의 커밋 지점임을 고정한다.

```cpp
            std::vector<GameCommand> commands;
            CChampionAISystem::Execute(world, tc, commands);
            const ChampionAIComponent& submittedAI =
                world.GetComponent<ChampionAIComponent>(bot);
            if (commands.size() != 1u ||
                commands[0].issuerEntity != bot ||
                commands[0].targetEntity != enemy ||
                commands[0].kind != eCommandKind::BasicAttack ||
                submittedAI.comboStep != 3u ||
                submittedAI.pendingBasicAttackTarget != enemy ||
                submittedAI.pendingBasicAttackSequence != commands[0].sequenceNum ||
                !submittedAI.bPendingBasicAttackAdvancesCombo)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: submit champion=%u commands=%zu step=%u pending=%u\n",
                    static_cast<u32_t>(meleeChampion),
                    commands.size(),
                    static_cast<u32_t>(submittedAI.comboStep),
                    submittedAI.pendingBasicAttackSequence);
                return false;
            }

            const CommandExecutionResult result =
                executor->ExecuteCommand(world, tc, commands[0]);
            if (result.state != eCommandExecutionState::Accepted ||
                !world.HasComponent<ActionStateComponent>(bot) ||
                !world.HasComponent<CombatActionComponent>(bot) ||
                world.GetComponent<ActionStateComponent>(bot).actionId !=
                    static_cast<u16_t>(eActionStateId::BasicAttack) ||
                world.GetComponent<ActionStateComponent>(bot).commandSequence !=
                    commands[0].sequenceNum)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: execute champion=%u state=%u reason=%u\n",
                    static_cast<u32_t>(meleeChampion),
                    static_cast<u32_t>(result.state),
                    static_cast<u32_t>(result.reason));
                return false;
            }

            auto& pendingAI = world.GetComponent<ChampionAIComponent>(bot);
            pendingAI.decisionTimer = 0.f;
            const ActionStateComponent& attackAction =
                world.GetComponent<ActionStateComponent>(bot);
            const CombatActionComponent& combatAction =
                world.GetComponent<CombatActionComponent>(bot);
            const u64_t completionTickIndex = std::max(
                attackAction.lockEndTick,
                combatAction.uEndTick);
            if (completionTickIndex <= tc.tickIndex + 1ull)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: invalid action window champion=%u\n",
                    static_cast<u32_t>(meleeChampion));
                return false;
            }

            TickContext midActionTick = MakeProbeTickContext(
                completionTickIndex - 1ull,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> midActionCommands;
            CChampionAISystem::Execute(
                world,
                midActionTick,
                midActionCommands);
            const ChampionAIComponent& midActionAI =
                world.GetComponent<ChampionAIComponent>(bot);
            if (!midActionCommands.empty() ||
                midActionAI.comboStep != 3u ||
                midActionAI.pendingBasicAttackSequence != commands[0].sequenceNum)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: mid-action commit champion=%u step=%u\n",
                    static_cast<u32_t>(meleeChampion),
                    static_cast<u32_t>(midActionAI.comboStep));
                return false;
            }

            world.GetComponent<ChampionAIComponent>(bot).decisionTimer = 0.f;
            const u64_t commitTickIndex = completionTickIndex + 1ull;
            TickContext commitTick = MakeProbeTickContext(
                commitTickIndex,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> commitCommands;
            CChampionAISystem::Execute(world, commitTick, commitCommands);
            const ChampionAIComponent& committedAI =
                world.GetComponent<ChampionAIComponent>(bot);
            if (!commitCommands.empty() ||
                committedAI.comboStep != 4u ||
                committedAI.pendingBasicAttackTarget != NULL_ENTITY ||
                committedAI.pendingBasicAttackSequence != 0u ||
                committedAI.bPendingBasicAttackAdvancesCombo)
            {
                std::printf(
                    "[SimLab][ChampionAI][MeleeRange] FAIL: commit champion=%u commands=%zu step=%u pending=%u\n",
                    static_cast<u32_t>(meleeChampion),
                    commitCommands.size(),
                    static_cast<u32_t>(committedAI.comboStep),
                    committedAI.pendingBasicAttackSequence);
                return false;
            }
```

`SpawnChampionAITestMinion` 아래에 다음 완성 probe를 추가한다.

```cpp
    bool_t RunChampionAITargetArbitrationProbe()
    {
        const auto ConfigureLaneAI = [](
            CWorld& world,
            EntityID bot,
            eChampion champion)
        {
            ChampionAIComponent ai{};
            ai.champion = champion;
            ai.team = eTeam::Blue;
            ai.difficulty = 2u;
            ai.brainType = eChampionAIBrainType::PlayerLike;
            ai.lane = static_cast<u8_t>(Winters::Map::eLane::Mid);
            ai.activeLane = ai.lane;
            ai.state = eChampionAIState::LaneCombat;
            ai.intent = eChampionAIIntent::FarmMinion;
            ai.safeAnchor = Vec3{ -10.f, 0.f, 0.f };
            ai.retreatGoal = ai.safeAnchor;
            ai.laneGoal = Vec3{ 40.f, 0.f, 0.f };
            ai.bWaveJoined = true;
            ai.decisionTimer = 0.f;
            world.AddComponent<ChampionAIComponent>(bot, ai);
            world.GetComponent<GoldComponent>(bot).amount = 0u;
        };
        const auto PutCombatSkillsOnCooldown = [](
            CWorld& world,
            EntityID bot)
        {
            auto& ranks = world.GetComponent<SkillRankComponent>(bot);
            auto& skills = world.GetComponent<SkillStateComponent>(bot);
            for (u8_t slot = static_cast<u8_t>(eSkillSlot::Q);
                slot <= static_cast<u8_t>(eSkillSlot::R);
                ++slot)
            {
                ranks.ranks[slot] = 1u;
                skills.slots[slot].cooldownRemaining = 3.f;
                skills.slots[slot].cooldownDuration = 3.f;
            }
        };
        const auto IsSingleBasicAttackTo = [](
            const std::vector<GameCommand>& commands,
            EntityID target)
        {
            return commands.size() == 1u &&
                commands.front().kind == eCommandKind::BasicAttack &&
                commands.front().targetEntity == target;
        };

        static constexpr eChampion kOverlapChampions[] =
        {
            eChampion::IRELIA,
            eChampion::FIORA,
            eChampion::YONE,
            eChampion::SYLAS,
        };
        for (u32_t index = 0u;
            index < static_cast<u32_t>(
                sizeof(kOverlapChampions) /
                sizeof(kOverlapChampions[0]));
            ++index)
        {
            CWorld world;
            DeterministicRng rng(2026072410ull + index);
            EntityIdMap entityMap;
            FlatWalkable walkable;
            const eChampion champion = kOverlapChampions[index];
            const EntityID bot = SpawnChampion(
                world,
                entityMap,
                champion,
                static_cast<u8_t>(eTeam::Blue),
                0u);
            const EntityID enemy = SpawnChampion(
                world,
                entityMap,
                eChampion::ASHE,
                static_cast<u8_t>(eTeam::Red),
                5u);
            const EntityID minion = SpawnChampionAITestMinion(
                world,
                entityMap,
                eTeam::Red,
                static_cast<u8_t>(Winters::Map::eLane::Mid),
                Vec3{ 4.f, 0.f, 0.f });
            world.GetComponent<TransformComponent>(bot).SetPosition(Vec3{});
            world.GetComponent<TransformComponent>(enemy).SetPosition(
                Vec3{ 4.f, 0.f, 0.f });
            auto& enemyHealth =
                world.GetComponent<HealthComponent>(enemy);
            enemyHealth.fCurrent = enemyHealth.fMaximum * 0.05f;
            ConfigureLaneAI(world, bot, champion);
            PutCombatSkillsOnCooldown(world, bot);
            auto& ai = world.GetComponent<ChampionAIComponent>(bot);
            ai.intent = eChampionAIIntent::FarmMinion;
            ai.intentHoldTimer = 1.f;

            TickContext tc = MakeProbeTickContext(
                1ull,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> commands;
            CChampionAISystem::Execute(world, tc, commands);
            if (!IsSingleBasicAttackTo(commands, enemy) ||
                commands.front().targetEntity == minion)
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: unforced overlap champion=%u commands=%zu\n",
                    static_cast<u32_t>(champion),
                    commands.size());
                return false;
            }
        }

        {
            CWorld world;
            DeterministicRng rng(2026072402ull);
            EntityIdMap entityMap;
            FlatWalkable walkable;
            auto executor = CDefaultCommandExecutor::Create();
            const EntityID irelia = SpawnChampion(
                world,
                entityMap,
                eChampion::IRELIA,
                static_cast<u8_t>(eTeam::Blue),
                0u);
            const EntityID enemy = SpawnChampion(
                world,
                entityMap,
                eChampion::SYLAS,
                static_cast<u8_t>(eTeam::Red),
                5u);
            const EntityID minion = SpawnChampionAITestMinion(
                world,
                entityMap,
                eTeam::Red,
                static_cast<u8_t>(Winters::Map::eLane::Mid),
                Vec3{ 4.f, 0.f, 0.f });
            world.GetComponent<TransformComponent>(irelia).SetPosition(Vec3{});
            world.GetComponent<TransformComponent>(enemy).SetPosition(
                Vec3{ 4.f, 0.f, 0.f });
            world.GetComponent<HealthComponent>(enemy).fCurrent = 25.f;
            ConfigureLaneAI(world, irelia, eChampion::IRELIA);
            PutCombatSkillsOnCooldown(world, irelia);
            auto& ai = world.GetComponent<ChampionAIComponent>(irelia);
            ai.intent = eChampionAIIntent::AttackChampion;
            ai.intentHoldTimer = 1.f;
            ai.lockedChampion = enemy;

            const f32_t enemyHpBefore =
                world.GetComponent<HealthComponent>(enemy).fCurrent;
            TickContext tc = MakeProbeTickContext(
                1ull,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> commands;
            CChampionAISystem::Execute(world, tc, commands);
            if (!IsSingleBasicAttackTo(commands, enemy) ||
                commands.front().targetEntity == minion ||
                world.GetComponent<HealthComponent>(enemy).fCurrent !=
                    enemyHpBefore ||
                world.GetComponent<ChampionAIComponent>(irelia).comboTarget !=
                    NULL_ENTITY)
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: fresh overlap fallback\n");
                return false;
            }

            const CommandExecutionResult result =
                executor->ExecuteCommand(world, tc, commands.front());
            if (result.state != eCommandExecutionState::Accepted ||
                !world.HasComponent<AttackChaseComponent>(irelia) ||
                world.GetComponent<AttackChaseComponent>(irelia).target != enemy)
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: champion chase\n");
                return false;
            }
        }

        {
            CWorld world;
            DeterministicRng rng(2026072403ull);
            EntityIdMap entityMap;
            FlatWalkable walkable;
            auto executor = CDefaultCommandExecutor::Create();
            const EntityID irelia = SpawnChampion(
                world,
                entityMap,
                eChampion::IRELIA,
                static_cast<u8_t>(eTeam::Blue),
                0u);
            const EntityID enemy = SpawnChampion(
                world,
                entityMap,
                eChampion::SYLAS,
                static_cast<u8_t>(eTeam::Red),
                5u);
            world.GetComponent<TransformComponent>(irelia).SetPosition(Vec3{});
            world.GetComponent<TransformComponent>(enemy).SetPosition(
                Vec3{ 4.f, 0.f, 0.f });
            ConfigureLaneAI(world, irelia, eChampion::IRELIA);
            PutCombatSkillsOnCooldown(world, irelia);
            auto& ai = world.GetComponent<ChampionAIComponent>(irelia);
            ai.intent = eChampionAIIntent::AttackChampion;
            ai.intentHoldTimer = 1.f;
            ai.lockedChampion = enemy;
            ai.comboTarget = enemy;
            ai.comboStep = 0u;

            TickContext tc = MakeProbeTickContext(
                1ull,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> commands;
            CChampionAISystem::Execute(world, tc, commands);
            if (!IsSingleBasicAttackTo(commands, enemy) ||
                world.GetComponent<ChampionAIComponent>(irelia).comboStep != 1u)
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: active combo cooldown skip\n");
                return false;
            }

            if (executor->ExecuteCommand(
                    world,
                    tc,
                    commands.front()).state !=
                    eCommandExecutionState::Accepted ||
                !world.HasComponent<AttackChaseComponent>(irelia))
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: active chase create\n");
                return false;
            }
            const AttackChaseComponent chaseBefore =
                world.GetComponent<AttackChaseComponent>(irelia);
            const MoveTargetComponent moveBefore =
                world.GetComponent<MoveTargetComponent>(irelia);
            world.GetComponent<ChampionAIComponent>(irelia).decisionTimer = 0.f;
            TickContext nextTick = MakeProbeTickContext(
                2ull,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> nextCommands;
            CChampionAISystem::Execute(world, nextTick, nextCommands);
            const AttackChaseComponent& chaseAfter =
                world.GetComponent<AttackChaseComponent>(irelia);
            const MoveTargetComponent& moveAfter =
                world.GetComponent<MoveTargetComponent>(irelia);
            if (!nextCommands.empty() ||
                world.GetComponent<ChampionAIComponent>(irelia).comboStep != 1u ||
                chaseAfter.sequenceNum != chaseBefore.sequenceNum ||
                chaseAfter.repathTimer != chaseBefore.repathTimer ||
                moveAfter.pathIndex != moveBefore.pathIndex ||
                moveAfter.pathCount != moveBefore.pathCount)
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: pending chase overwritten\n");
                return false;
            }
        }

        {
            CWorld world;
            DeterministicRng rng(2026072404ull);
            EntityIdMap entityMap;
            FlatWalkable walkable;
            auto executor = CDefaultCommandExecutor::Create();
            const EntityID sylas = SpawnChampion(
                world,
                entityMap,
                eChampion::SYLAS,
                static_cast<u8_t>(eTeam::Blue),
                0u);
            const EntityID minion = SpawnChampionAITestMinion(
                world,
                entityMap,
                eTeam::Red,
                static_cast<u8_t>(Winters::Map::eLane::Mid),
                Vec3{ 4.f, 0.f, 0.f });
            world.GetComponent<TransformComponent>(sylas).SetPosition(Vec3{});
            auto& minionState = world.GetComponent<MinionComponent>(minion);
            minionState.hp = 1000.f;
            minionState.maxHp = 1000.f;
            auto& minionHealth = world.GetComponent<HealthComponent>(minion);
            minionHealth.fCurrent = 1000.f;
            minionHealth.fMaximum = 1000.f;
            ConfigureLaneAI(world, sylas, eChampion::SYLAS);
            auto& basicAttack =
                world.GetComponent<SkillStateComponent>(sylas)
                    .slots[static_cast<u8_t>(eSkillSlot::BasicAttack)];
            basicAttack.cooldownRemaining = 3.f;
            basicAttack.cooldownDuration = 3.f;

            TickContext tc = MakeProbeTickContext(
                1ull,
                rng,
                entityMap,
                walkable);
            std::vector<GameCommand> commands;
            CChampionAISystem::Execute(world, tc, commands);
            if (!IsSingleBasicAttackTo(commands, minion))
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: farm order\n");
                return false;
            }

            const CommandExecutionResult result =
                executor->ExecuteCommand(world, tc, commands.front());
            if (result.state != eCommandExecutionState::Rejected ||
                result.reason != eCommandExecutionReason::Cooldown ||
                !world.HasComponent<AttackChaseComponent>(sylas) ||
                world.GetComponent<AttackChaseComponent>(sylas).target != minion ||
                world.GetComponent<HealthComponent>(minion).fCurrent != 1000.f)
            {
                std::printf(
                    "[SimLab][ChampionAI][Arbitration] FAIL: farm cooldown chase\n");
                return false;
            }
        }

        std::printf(
            "[SimLab][ChampionAI][Arbitration] PASS: overlap champion, active cooldown skip, farm chase\n");
        return true;
    }
```

`--ai-live-tuning-only` chain 기존:

```cpp
        const bool_t bPass = RunMeleeBasicAttackRangeContractProbe() &&
            RunChampionAILiveTuningContractProbe() &&
```

아래로 교체:

```cpp
        const bool_t bPass = RunMeleeBasicAttackRangeContractProbe() &&
            RunChampionAITargetArbitrationProbe() &&
            RunChampionAILiveTuningContractProbe() &&
```

`RunObjectiveBuffsProbe` 기존 generated/fallback 블록:

```cpp
        const EconomyGameplayDef* generatedEconomy = definitions.FindEconomy();
        const ObjectiveGameplayDef fallbackObjectives{};
        if (!generatedEconomy ||
            !NearlyEqual(
                generatedEconomy->objectives.baronMinionAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(
                generatedEconomy->objectives.elderAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(generatedEconomy->objectives.blueManaRegenPerSec, 50.f) ||
            !NearlyEqual(generatedEconomy->objectives.redHealthRegenPerSec, 30.f) ||
            !NearlyEqual(fallbackObjectives.baronMinionAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(fallbackObjectives.elderAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(fallbackObjectives.blueManaRegenPerSec, 50.f) ||
            !NearlyEqual(fallbackObjectives.redHealthRegenPerSec, 30.f))
```

아래로 교체:

```cpp
        const EconomyGameplayDef* generatedEconomy = definitions.FindEconomy();
        const ObjectiveGameplayDef fallbackObjectives{};
        const JungleCampGameDef* generatedDragon =
            ServerData::GetLoLSpawnObjectDefinitionPack().FindJungleCamp(1u);
        if (!generatedEconomy ||
            !generatedDragon ||
            !NearlyEqual(generatedDragon->attackRange, 5.f) ||
            !NearlyEqual(
                generatedEconomy->objectives.baronMinionAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(
                generatedEconomy->objectives.elderAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(
                generatedEconomy->objectives.blueManaRegenMaxPercentPerSec, 10.f) ||
            !NearlyEqual(generatedEconomy->objectives.redHealthRegenPerSec, 30.f) ||
            !NearlyEqual(fallbackObjectives.baronMinionAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(fallbackObjectives.elderAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(
                fallbackObjectives.blueManaRegenMaxPercentPerSec, 10.f) ||
            !NearlyEqual(fallbackObjectives.redHealthRegenPerSec, 30.f))
```

Blue regen fixture 기존:

```cpp
        ManaComponent mana{};
        mana.fCurrent = 0.f;
        mana.fMaximum = 100.f;
```

아래로 교체:

```cpp
        ManaComponent mana{};
        mana.fCurrent = 0.f;
        mana.fMaximum = 800.f;
```

기존 기대:

```cpp
        if (!NearlyEqual(world.GetComponent<ManaComponent>(allies[0]).fCurrent, 50.f) ||
            !NearlyEqual(regenHealth.fCurrent, 80.f))
```

아래로 교체:

```cpp
        if (!NearlyEqual(
                world.GetComponent<ManaComponent>(allies[0]).fCurrent,
                80.f) ||
            !NearlyEqual(regenHealth.fCurrent, 80.f))
```

`Tools/LoLData/Test-F4BalanceContracts.py` objective field 기존:

```python
                  "elderExecuteThresholdRatio", "blueManaRegenPerSec",
```

아래로 교체:

```python
                  "elderExecuteThresholdRatio",
                  "blueManaRegenMaxPercentPerSec",
```

default assertion 기존:

```python
        economy["objectives"]["blueManaRegenPerSec"] == 50.0 and
```

아래로 교체:

```python
        economy["objectives"]["blueManaRegenMaxPercentPerSec"] == 10.0 and
```

해당 `require(...)` 바로 아래에 추가:

```python
    require(
        "Blue Max Mana % / Sec" in objective_surface,
        "F4 Blue maximum-mana percentage label",
    )
```

### 2-11. 생성 산출물

다음 파일은 수동 편집하지 않고 `Build-LoLDefinitionPack.py --root .`로 재생성한다.
계획 비평 시점의 읽기 전용 baseline은 `--check` PASS,
build hash `0xEAE3D842`다. 아래 7개는 모두 이미 dirty이므로 reset/checkout하지
않고, canonical 변경을 모두 마친 뒤 생성기를 한 번 실행하여 기존 사용자 변경과
이번 파생 변경을 함께 보존한 diff를 검토한다.

```text
C:/Users/user/Desktop/Winters/Data/LoL/ServerPrivate/Gameplay/ChampionGameplayDefs.json
C:/Users/user/Desktop/Winters/Data/LoL/ServerPrivate/Gameplay/SkillGameplayDefs.json
C:/Users/user/Desktop/Winters/Data/LoL/SharedContract/DefinitionManifest.json
C:/Users/user/Desktop/Winters/Server/Private/Data/Generated/LoLGameplayDefinitions.generated.cpp
C:/Users/user/Desktop/Winters/Client/Private/Data/Generated/LoLVisualDefinitions.generated.cpp
C:/Users/user/Desktop/Winters/Shared/GameSim/Generated/ChampionAIPolicyData.generated.inl
C:/Users/user/Desktop/Winters/.md/TODO/06-22/LOL_DEFINITION_PACK_PARITY.json
```

### 2-12. 기존 late-join/첫 authoritative snapshot 후속 계획을 선행 적용

이 세션의 통합 범위에는
`C:/Users/user/Desktop/Winters/.md/plan/2026-07-24_ITEM_HEALTH_FOUNTAIN_PENTAGON_MELEE_AI_PLAN.md`
`## 4. 후속 수정 결정 기록`과 `## 6. 후속 서브 에이전트 비평` 절을 그대로 포함한다. 해당
계획의 핵심은 네트워크 roster 모드에서 첫 authoritative snapshot 이전에 로컬
fallback roster, 카메라, 입력을 노출하지 않고 loading presenter만 네트워크를
pump하는 것이다. 마지막 Ready 뒤 각 client가 자신의 첫 snapshot을 받고 local
netId/entity/Transform/renderer/camera를 모두 결속한 프레임에서 독립적으로
barrier를 해제한다. 세 창의 wall-clock 또는 snapshot tick 동시성은 주장하지 않는다.

두 계획의 적용 순서는 다음으로 고정한다.

```text
1. late-join/first-snapshot barrier와 초기 3클라 delayed Ready 계약 구현 및 probe
2. AI target arbitration/AttackChase와 Dragon/Blue 데이터 구현 및 probe
3. Lee Sin E 매핑과 multi-client focus mute presentation 구현
4. 데이터 생성기 재생성/--check/F4/SimLab/Release x64 /m:1
5. `WintersServer`/`WintersGame` 0개와 UDP 9000 미점유 확인
6. `StartReleaseAccountReplayCapture.ps1 -HumanPlayers 3 -SkipBackendBuild` 하나로 Docker와 보이는 CMD 서버 1개 준비
7. 별도 `WintersServer.exe`를 다시 실행하지 않고 Release 클라이언트 3개 실행
```

이 문서에서는 기존 late-join 계획의 코드 블록을 복제하지 않는다. 동일 코드에 대한
두 개의 상충하는 계획을 만들지 않고, 기존 계획/비평을 선행 계약으로 참조한다. 이번
교차 비평은 두 문서를 하나의 변경 묶음으로 다시 검토한다. 재접속 범위는
disconnected human slot이 하나뿐인 단일 재접속까지다. 복수 계정의
account/player identity→reserved slot 복원과 GameStart unicast는 기존 계획의
미검증 후속 범위를 유지하며 이번 구현에 포함됐다고 주장하지 않는다.

### 2-13. Lee Sin E1/E2 — 사용자 확정 B

Wwise event bank에서 `Play_sfx_LeeSin_LeeSinEOne_OnCast`와
`Play_sfx_LeeSin_LeeSinETwo_OnCast`의 실제 media child를 추적했다. E1/E2는
서버가 복제한 `ActionState.stage`로 중앙 network sound router에서만 분리한다.
local skill/FX path에는 재생 호출을 추가하지 않는다.

`Client/Public/GamePlay/ChampionSoundCatalog.h` 기존 enum 끝:

```cpp
    SkillR,
    Death,
    MAX
```

아래로 교체해 기존 slot ordinal은 보존한다:

```cpp
    SkillR,
    Death,
    SkillE2,
    MAX
```

`Client/Private/GamePlay/ChampionSoundCatalog.cpp`의 `kSlotJsonKeys` 끝에 추가:

```cpp
        { "skillE2",     eChampionSoundSlot::SkillE2 },
```

`Data/LoL/Sound/ChampionSoundMap.json` Lee Sin 기존:

```json
        "skillE": "LoL/Champions/LeeSin/leesin_base_sfx_4_11087255.wav",
```

아래 두 슬롯으로 교체:

```json
        "skillE": "LoL/Champions/LeeSin/leesin_base_sfx_25_178665385.wav",
        "skillE2": "LoL/Champions/LeeSin/leesin_base_sfx_24_166622118.wav",
```

`Client/Private/Scene/Scene_InGameNetwork.cpp` 함수 signature 기존:

```cpp
    void PlayNetworkChampionActionSound(
        eChampion champion,
        u16_t actionId,
        u32_t actionSequence)
```

아래로 교체:

```cpp
    void PlayNetworkChampionActionSound(
        eChampion champion,
        u16_t actionId,
        u32_t actionSequence,
        u8_t skillStage)
```

같은 함수 `SkillE` case를 아래로 교체:

```cpp
        case eActionStateId::SkillE:
        {
            const eChampionSoundSlot soundSlot =
                champion == eChampion::LEESIN && skillStage >= 2u
                    ? eChampionSoundSlot::SkillE2
                    : eChampionSoundSlot::SkillE;
            PlayNetworkChampionSound(champion, soundSlot);
            PlayNetworkChampionVoice(
                champion,
                eChampionVoiceSlot::SkillE,
                actionSequence);
            break;
        }
```

호출부 기존:

```cpp
                            PlayNetworkChampionActionSound(
                                actionChampion,
                                pAction->actionId,
                                pAction->sequence);
```

아래로 교체:

```cpp
                            PlayNetworkChampionActionSound(
                                actionChampion,
                                pAction->actionId,
                                pAction->sequence,
                                pAction->stage);
```

두 WAV의 파일 존재와 network action sequence당 1회 재생을 확인하며 기존
4.266초 `leesin_base_sfx_4_11087255.wav`는 Lee Sin E 매핑에서 제거한다.

## 3. 검증

```text
예측:
- `--ai-live-tuning-only`에서 fresh/active combo의 cooldown 3초인 Irelia가 같은 결정에 enemy champion BA order를 내고 AttackChase target이 champion으로 유지된다. Sylas farm은 cooldown 중에도 minion AttackChase를 유지하며 FollowWave/정확한 점유 좌표 Move로 바뀌지 않는다.
- Irelia/Sylas/Fiora/Yone의 Champion Scan은 모두 9m지만 Farm Priority는 각각 0.9975/0.95/0.99/0.9975로 유지된다. Ashe 1.265를 복사하지 않는다.
- `--objective-buffs-only`에서 Dragon authored attackRange=5.0, max mana 800의 Blue 1초 회복량=80, Red 기존 30 HP/s가 관측된다.
- 세 Release 클라이언트 중 foreground PID 하나만 audible이고, 포커스 이동 시 기존 BGM/effect 재생 위치를 끊지 않고 audible 프로세스가 교체된다.
- OBS/CMD가 foreground면 세 LoL client가 모두 mute되고 Elden/editor는 opt-in하지 않아 영향을 받지 않는다.
- Lee Sin E1은 stage 1 WAV, E2는 stage 2 WAV가 authoritative network action sequence당 한 번 재생된다.
- Bot AI는 GameCommand 생산자이며 gameplay truth를 직접 변경하지 않는다. AI probe는 명령/AttackChase만 확인하고 피해는 executor/system 이후에만 발생한다.
- LoL definition `--check`, F4 contract, `git diff --check`, Release x64 `/m:1` 빌드가 통과한다.

검증 명령:
- `python Tools/LoLData/Build-LoLDefinitionPack.py --root .`
- `python Tools/LoLData/Build-LoLDefinitionPack.py --root . --check`
- `python Tools/LoLData/Test-F4BalanceContracts.py`
- `cmd /d /c UpdateLib.bat`
- `if ((Get-FileHash Engine/Include/GameInstance.h).Hash -ne (Get-FileHash EngineSDK/inc/GameInstance.h).Hash) { throw 'GameInstance SDK sync mismatch' }`
- `& 'C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe' Winters.sln /p:Configuration=Release /p:Platform=x64 /m:1`
- `Tools/Bin/Release/SimLab.exe --ai-live-tuning-only`
- `Tools/Bin/Release/SimLab.exe --objective-buffs-only`
- `powershell -ExecutionPolicy Bypass -File Tools/Harness/RunGameRoomBotMatchSoak.ps1 -TickCount 1 -Runs 1 -Configuration Release -SkipServerBuild`
- `Test-Path Client/Bin/Resource/Sound/LoL/Champions/LeeSin/leesin_base_sfx_25_178665385.wav`
- `Test-Path Client/Bin/Resource/Sound/LoL/Champions/LeeSin/leesin_base_sfx_24_166622118.wav`
- `if (@(Get-Process WintersServer -ErrorAction SilentlyContinue).Count -ne 0) { throw 'server already running' }; if (@(Get-Process WintersGame -ErrorAction SilentlyContinue).Count -ne 0) { throw 'client already running' }; if (Get-NetUDPEndpoint -LocalPort 9000 -ErrorAction SilentlyContinue) { throw 'UDP 9000 occupied' }`
- `powershell -ExecutionPolicy Bypass -File Tools/Harness/StartReleaseAccountReplayCapture.ps1 -HumanPlayers 3 -SkipBackendBuild`
- `@(8081,8083,8084,8087) | ForEach-Object { $r=Invoke-WebRequest -UseBasicParsing -Uri ("http://127.0.0.1:{0}/health" -f $_) -TimeoutSec 2; if ($r.StatusCode -ne 200) { throw "health failed: $_" } }`
- `$servers=@(Get-Process WintersServer -ErrorAction SilentlyContinue); if ($servers.Count -ne 1) { throw "expected one visible server" }; Get-NetUDPEndpoint -LocalPort 9000 | Format-List LocalAddress,LocalPort,OwningProcess`
- `python -c "import json,pathlib; p=pathlib.Path(r'Data/LoL/Sound/ChampionSoundMap.json'); d=json.loads(p.read_text(encoding='utf-8')); s=next(x['sounds'] for x in d['champions'] if x['champion']=='LeeSin'); assert s['skillE'].endswith('leesin_base_sfx_25_178665385.wav'); assert s['skillE2'].endswith('leesin_base_sfx_24_166622118.wav'); assert 'leesin_base_sfx_4_11087255.wav' not in json.dumps(s)"`
- `git diff --check -- Shared/GameSim/Components/ChampionAIComponent.h Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp Server/Private/Game/GameRoom.cpp Server/Private/Game/GameRoomCommands.cpp Shared/GameSim/Systems/Buff/BuffSystem.cpp Shared/GameSim/Definitions/EconomyGameplayDef.h Data/LoL/ServerPrivate/AI/ChampionAIGameplayDefs.json Data/LoL/ServerPrivate/Gameplay/SpawnObjectGameplayDefs.json Data/LoL/ServerPrivate/Gameplay/EconomyGameplayDefs.json Data/LoL/Schemas/EconomyGameplayDefs.json.schema.json Server/Private/Data/RuntimeGameplayDefinitionOverlay.cpp Client/Private/UI/ChampionTuner.cpp Engine/Public/Sound/Sound_Manager.h Engine/Private/Sound/Sound_Manager.cpp Engine/Include/GameInstance.h Engine/Private/GameInstance.cpp Client/Private/GameApp.cpp Client/Public/GamePlay/ChampionSoundCatalog.h Client/Private/GamePlay/ChampionSoundCatalog.cpp Client/Private/Scene/Scene_InGameNetwork.cpp Data/LoL/Sound/ChampionSoundMap.json Tools/LoLData/Build-LoLDefinitionPack.py Tools/LoLData/Test-F4BalanceContracts.py Tools/SimLab/main.cpp Client/Public/Scene/Scene_InGame.h Client/Private/Scene/Scene_InGameLifecycle.cpp Client/Private/Scene/Scene_InGame.cpp Client/Private/Scene/Scene_InGameRender.cpp Client/Private/Scene/Scene_InGameImGui.cpp Server/Private/Game/LobbyAuthority.cpp Tools/Harness/GameRoomBotMatchSoak.cpp Data/LoL/ServerPrivate/Gameplay/ChampionGameplayDefs.json Data/LoL/ServerPrivate/Gameplay/SkillGameplayDefs.json Data/LoL/SharedContract/DefinitionManifest.json Server/Private/Data/Generated/LoLGameplayDefinitions.generated.cpp Client/Private/Data/Generated/LoLVisualDefinitions.generated.cpp Shared/GameSim/Generated/ChampionAIPolicyData.generated.inl .md/TODO/06-22/LOL_DEFINITION_PACK_PARITY.json`

미검증:
- Dragon 공격 애니메이션의 실제 입/브레스 접점과 5m base range 체감은 사용자의 Release 인게임 영상이 최종 증거다.
- OS 포커스가 녹화 프로그램/VS로 이동한 동안 Winters가 모두 mute되는 정책이 사용자의 촬영 방식에 맞는지는 3클라이언트 수동 전환으로 판정한다.
- Release에서는 focus transition `OutputDebugStringA`를 일반 CMD에서 수집하지
  않으므로 foreground client/OBS/CMD 전환의 실제 청음은 수동 판정이다.

확인 필요:
- 사용자 확정: Blue는 최대 마나의 10%/s, audio는 LoL opt-in PID focus
  정책, Lee Sin E는 E1/E2 분리, AI는 구조 수정+Irelia scan만 9,
  late-join은 initial delayed Ready+단일 disconnected slot 재접속 범위다.
- 서버는 사용자가 직접 보이는 CMD에서 확인해야 하므로 hidden/background
  `WintersServer.exe`를 시작하지 않는다.
- 구현 후 기존
  `2026-07-24_ITEM_HEALTH_FOUNTAIN_PENTAGON_MELEE_AI_RESULT.md`에 late-join
  측정값을 추가하고, 본 문서와 같은 이름의 `_RESULT.md`를 생성한다.
```

## 서브 에이전트 비평

- 독립 비평: `/root/ai_authority_critic`,
  `/root/audio_lifecycle_critic`, `/root/integration_verification_critic`.
- 1차 판정: 세 비평 모두 **FAIL**, 합산 관점에서 P0 0 / P1 잔존.
- P1 combo cooldown/resource 판정이 거리 분기 안쪽이라 out-of-range exact Move가
  남는다 — **수용**. 비공간 실패를 거리보다 먼저 판정하고 fresh combo는
  clear+단발 fallback, active combo는 다음 step으로 진행하도록 수정한다.
- P1 BA precheck 전역 제거가 ready skill last-hit을 가린다 — **수용**.
  `EmitBasicAttackCommand`의 immediate-only 기본을 보존하고 champion combat와 일반
  farm 마지막 fallback만 deferred opt-in으로 연다. BA last-hit은 기존 즉시
  ready/effective-range gate를 유지한다.
- P1 기존 authored combo maxRange 계약을 조용히 뒤집는다 — **수용**. BA step은
  executor effective range가 최종 합법성임을 §1에 명시하고 2.5m 경계 probe를
  추가한다.
- P1 minion fixture에 `HealthComponent`가 없어 executor가 chase 생성 전
  MissingComponent로 거절한다 — **수용**. fixture를 완전한 공격 대상으로 만들고
  fresh arbitration, active combo skip, Sylas farm deferred chase를 각각 검증한다.
- P1 Blue rename/F4/SimLab과 새 AI probe가 prose·주석 수준이다 — **수용**.
  사용자 의미 확정 뒤 파일별 기존/교체 전문과 완성 probe로 확장한다.
- P1 생성기 7개 중 3개가 누락됐고 모두 기존 dirty다 — **수용**. §2-11에 7개,
  baseline hash `0xEAE3D842`, reset/수동편집 금지, canonical 완료 뒤 1회 생성
  계약을 기록했다.
- P1 late-join camera 조건과 Hello provisional bind가 첫 화면 권위를 깨뜨릴 수
  있다 — **수용**. 기존 계획에 Hello identity-only, Snapshot 이후 최초 bind,
  `m_pCamera` barrier 조건을 추가하고 벽시계 동시성 주장을 제거했다.
- P1 기존 harness가 LobbyAuthority만 검사하면서 tick/snapshot 0을 주장한다 —
  **수용**. 자동 예측을 실제 `phase=Loading/bBeginInGame=false` 범위로 낮추고
  tick/snapshot은 Release 수동 증거로 분리했다.
- P1 `session identity` 표현이 실제 복수 계정 재접속 범위를 넘는다 — **수용**.
  초기 delayed Ready와 disconnected slot 하나의 단일 재접속으로 범위를 좁혔다.
- P1 통합 검증/visible server launcher/RESULT 순서가 빠졌다 — **수용**.
  사용자 선택 뒤 §3을 old harness, 전체 diff, 7 generated, sound file, Docker
  health/PID/UDP, 두 RESULT 갱신까지 포함하도록 교체한다.
- P1 Blue 의미 — **사용자 확정/수용**. 최대 마나 10%/s로 이름·단위·schema·UI·
  generator·runtime·probe를 원자 변경한다.
- P1 multi-client focus mute 제품/촬영 정책 — **사용자 확정/수용**. Engine은
  default-off generic API, LoL client만 opt-in, 외부 foreground면 전부 mute다.
- P1 Lee Sin E 공용 교체 대 E1/E2 분리 및 실제 WAV — **사용자 확정/수용**.
  Wwise EOne/ETwo media를 `ActionState.stage`로 중앙 분리한다.
- P2 전 근접 챔피언 scan/farm 수치 동일화 여부 — **사용자 확정/수용**.
  Irelia scan만 7→9, 챔피언별 Farm Priority는 유지한다.
- 2차 재비평의 P1 deferred combo BA가 방출 즉시 step을 소비한다 — **수용**.
  `pendingBasicAttackTarget/Sequence`와 `ActionState.commandSequence`가 같은 실제
  BA를 확인하고 matching `CombatAction.uEndTick`과 `ActionState.lockEndTick`이 모두
  지난 뒤에만 step을 commit한다. 2.5m probe도 submit/mid-action 미commit/
  post-action commit 세 단계를 각각 검증하도록 교체했다.
- 2차 재비평의 P1 같은 chase를 매 decision마다 다시 시작한다 — **수용**.
  `EmitBasicAttackCommand`가 동일 target/kind의 active chase를 명령 생성 전에
  반환하고, pending combo도 동일 sequence chase 동안 재제출하지 않는다.
- 2차 재비평의 P1 강제 debug probe가 실제 Farm/Champion 중재를 우회한다 —
  **수용**. Irelia/Fiora/Yone/Sylas 비강제 overlap matrix와 active combo,
  Sylas farm cooldown chase를 서로 독립된 world로 검증한다.
- 2차 재비평의 P1 active combo blocked step이 caller에서 clear된다 — **수용**.
  active combo는 같은 함수 안에서 step 진행과 skill/BA fallback을 끝내고 true를
  반환한다. fresh combo만 false로 caller fallback을 허용한다.
- 2차 재비평의 P1 Jax dive가 별도 exact Move/phase 계약을 가진다 — **수용/범위
  분리**. 관측 챔피언 네 명과 공용 lane combat/farm만 opt-in하고 Jax dive 호출은
  이번 변경에서 건드리지 않아 기존 phase 순서를 보존한다.
- 2차 재비평의 P1 late-join이 Snapshot 확인 전 bind한다 — **수용**. 기존 계획의
  barrier는 `!bNetworkActive || appliedSnapshotTick == 0`을 먼저 반환한 뒤에만
  `ApplyAuthoritativePlayerNetId`를 호출한다.
- 2차 재비평의 P1 exact block/SDK/검증 절차 누락 — **수용**. source call-site와
  probe를 기존/교체 block으로 확장했고 `Engine/Include`만 편집한 뒤 `UpdateLib.bat`
  및 hash 동일성 검사, generator 7개, visible launcher/health/PID/UDP/full diff를
  정본 검증 순서에 포함했다.
- 3차 재비평의 P1 component ABI assert 누락 — **수용**. pending 세 필드를
  `ChampionAIComponent` tail에 배치해 모든 기존 offset을 보존하고 새 offset
  3016/3020/3024와 8-byte struct alignment를 반영한 size 3032 assert를 명시했다.
- 3차 재비평의 P1 BA ActionState 확인 즉시 commit — **수용**. matching
  `CombatAction`/action lock의 최대 종료 tick보다 큰 tick에서만 commit하고,
  matching action 실행 중에는 pending을 유지한 채 true를 반환한다. mid-action
  negative와 post-action positive probe를 추가했다.
- 3차 통합 비평의 P1 respawn/target destroy 뒤 pending stale 상태 — **수용**.
  `ResetChampionAIForLifecycle`과 destroyed-target reference clear에 target/sequence/
  advance flag 원자 초기화를 추가하고 두 파일을 full diff 범위에 넣었다.
- 4차 재비평의 P1 실행 중 non-sustain chase 제거 뒤 pending clear — **수용**.
  matching ActionState/CombatAction이 종료 tick 이하이면 chase 유무와 무관하게
  pending을 보존하고 `Running`을 반환하는 분기를 추가했다.
- 4차 통합 비평의 P1 기존 파일 exact anchor/교체 block 미완료 — **수용**.
  deferred opt-in 4개 호출을 각각 기존/교체 full block으로 확장하고, helper/pending/
  authored BA 삽입은 실제 `step` 선언/Yone 주석/일반 combo emit exact anchor에
  결속했다.
- 5차 집중 재비평: `/root/ai_authority_critic`과
  `/root/integration_verification_critic` 모두 **PASS — P0 0 / P1 0,
  accepted/held P0/P1 0**. 구현 게이트를 연다.
