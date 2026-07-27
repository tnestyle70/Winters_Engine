Session - 챔피언 다중 기본 공격과 근접·원거리 미니언 attack1/2를 결정적 순환으로 재생
좌표: LoL Client presentation / ClientPublic visual data / generated definition pack
관련: 2026-06-24_YONE_BA_Q_ANIMATION_CONTINUITY_PLAN.md, 2026-07-18_BASIC_ATTACK_CADENCE_ANIMATION_TIMING_AUDIT_PLAN.md / _RESULT.md

## 1. 결정 기록

```text
문제: 현재 챔피언은 basicAttackAnimation 한 개만, 일반 미니언은 "attack" 첫 substring clip만 재생한다.
자산 조사: 17챔피언 중 Kalista만 일반 BA 1개이고 나머지 16명은 2~4개, 총 44개 일반 BA 본동작이 유효하다.
1차 범위: 챔피언 44개 전부와 Blue/Red 근접·원거리 미니언 attack1/2만 반영한다.
제외: siege/super/Tibbers 확대, toidle/torun/towalk, passive/ult/spell/fast/close/directional/partial clip.
선택 규칙: stage2 BA가 있으면 최우선, 아니면 (actionSequence - 1) % variantCount.
보장 범위: 중간 skill/status action이 없는 연속 BA는 반드시 1..N 순환한다. sequence는 BA 전용 ordinal이 아니므로 중간 action 뒤까지 strict 교대를 과장하지 않는다.
sequence=0 local minion smoke는 엔티티별 bool latch로 1/2를 교대한다.
권위 경계: 서버 공격 판정·공속·windup·lock·damage는 바꾸지 않고 Client animation key만 선택한다.
동기화: EventApplier 실제 재생과 Scene_InGameNetwork duration 계산은 같은 resolver를 사용한다.
데이터: 기존 basicAttackAnimation은 호환 primary로 유지하고 basicAttackAnimations[1..4]를 추가한다.
미니언: ObjectVisualDefs를 건드리지 않고 현재 renderer의 skeleton-valid clip 검색을 사용한다.
검증: 44 champion clip 및 8 minion clip의 파일·skeleton hash·runtime first-match를 자동 검사한다.
코드젠: visual JSON 변경으로 global build hash가 바뀌므로 생성물 7개를 재생성하고 Client/Server hash를 맞춘다.
```

## 현재 코드·자산 증거

- `CEventApplier::PlayReplicatedActionVisual`은 stage2가 아니면 `ChampionDef::basicAttackKey` 한 개만 재생한다.
- `ResolveNetworkActionAnimName`은 `SkillDef::animKey` 한 개로 visual duration을 계산한다.
- `CMinion_Manager::UpdateMinionVisual`은 Tibbers 외 일반 미니언에 항상 `"attack"`을 넘긴다.
- `CModel::LoadCookedAnimations`는 skeleton hash가 맞는 `.wanim`만 정렬 로드하고 이름 검색은 첫 substring match다.
- 근접 양 팀은 `minion_melee_attack`, `minion_melee_attack2`; Blue 원거리는 `minion_caster_attack1/2`; Red 원거리는 `minion_caster_attack/2`가 존재한다.
- 계획 작성 시 `python Tools/LoLData/Build-LoLDefinitionPack.py --check`는 `0x68DE7B4D`로 통과했다.
- 겹치는 다른 세션은 완료됐고 MSBuild/cl/link/WintersGame/Server 프로세스는 없다.

## 전수조사 확정표

| Champion | 일반 BA 순서 | 제외 근거 |
|---|---|---|
| Annie | `annie_2012_attack1`, `annie_2012_attack2` | 없음 |
| Ashe | `attack1`, `attack2` | 없음 |
| Ezreal | `attack1`~`attack4` | 없음 |
| Fiora | `attack1`, `attack2` | 없음 |
| Garen | `garen_2013_attack_01`, `_02` | 없음 |
| Irelia | `attack_01`, `_02`, `_03` | `avar/to_idle/close/kick/windmill/to_run` 제외 |
| Jax | `attack_1`, `attack_2` | `fast/to_idle/to_run/tower/spell` 제외 |
| Kalista | `attack1` | 방향 dash/transition은 이동 조건부라 제외 |
| Kindred | `skinned_mesh_lamb_attack1`, `attack3`, `attack4` | asset에 일반 `attack2` 없음 |
| LeeSin | `skinned_mesh_attack1`~`attack4` | 각 `toidle` transition 제외 |
| MasterYi | `skinned_mesh_masteryi_2013_attack1`, `attack2` | 없음 |
| Riven | `attack1`, `attack2`, `attack3` | `_ult` stage2 상태 제외 |
| Sylas | `skinned_mesh_sylas_attack_01`, `_02` | passive/spell/end/to_run 제외 |
| Viego | `attack1`, `attack2` | passive/double/close/to_run/to_walk 제외 |
| Yasuo | `attack1`~`attack4` | 없음 |
| Yone | `attack1`~`attack4` | fast/transition 제외 |
| Zed | `zed_attack1`, `zed_attack2` | passive/spell/part1 제외 |

## 2. 반영해야 하는 코드

### 2-1. `Client/Private/Data/LoLVisualDefinitionPack.h`

`kChampionModelTextureSlotCount` 아래에 추가:

```cpp
    inline constexpr u8_t kChampionBasicAttackAnimationMax = 4u;
```

`ChampionModelVisualDefinition::basicAttackAnimation` 아래에 추가:

```cpp
        const char* basicAttackAnimations[kChampionBasicAttackAnimationMax] = {};
        u8_t basicAttackAnimationCount = 0u;
```

기존 singular 필드는 primary 호환용으로 남긴다.

### 2-2. `Data/LoL/ClientPublic/Visual/ChampionAssetVisualDefs.json`

각 champion object의 아래 정확한 anchor 바로 아래에 표시한 한 줄을 추가한다.

```json
      "champion": "ANNIE",
      "basicAttackAnimation": "annie_2012_attack1",
      "basicAttackAnimations": ["annie_2012_attack1", "annie_2012_attack2"],

      "champion": "ASHE",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1", "attack2"],

      "champion": "EZREAL",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1", "attack2", "attack3", "attack4"],

      "champion": "FIORA",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1", "attack2"],

      "champion": "GAREN",
      "basicAttackAnimation": "garen_2013_attack_01",
      "basicAttackAnimations": ["garen_2013_attack_01", "garen_2013_attack_02"],

      "champion": "IRELIA",
      "basicAttackAnimation": "attack_01",
      "basicAttackAnimations": ["attack_01", "attack_02", "attack_03"],

      "champion": "JAX",
      "basicAttackAnimation": "attack_1",
      "basicAttackAnimations": ["attack_1", "attack_2"],

      "champion": "KALISTA",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1"],

      "champion": "KINDRED",
      "basicAttackAnimation": "skinned_mesh_lamb_attack1",
      "basicAttackAnimations": ["skinned_mesh_lamb_attack1", "skinned_mesh_lamb_attack3", "skinned_mesh_lamb_attack4"],

      "champion": "LEESIN",
      "basicAttackAnimation": "skinned_mesh_attack1",
      "basicAttackAnimations": ["skinned_mesh_attack1", "skinned_mesh_attack2", "skinned_mesh_attack3", "skinned_mesh_attack4"],

      "champion": "MASTERYI",
      "basicAttackAnimation": "skinned_mesh_masteryi_2013_attack1",
      "basicAttackAnimations": ["skinned_mesh_masteryi_2013_attack1", "skinned_mesh_masteryi_2013_attack2"],

      "champion": "RIVEN",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1", "attack2", "attack3"],

      "champion": "SYLAS",
      "basicAttackAnimation": "skinned_mesh_sylas_attack_01",
      "basicAttackAnimations": ["skinned_mesh_sylas_attack_01", "skinned_mesh_sylas_attack_02"],

      "champion": "VIEGO",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1", "attack2"],

      "champion": "YASUO",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1", "attack2", "attack3", "attack4"],

      "champion": "YONE",
      "basicAttackAnimation": "attack1",
      "basicAttackAnimations": ["attack1", "attack2", "attack3", "attack4"],

      "champion": "ZED",
      "basicAttackAnimation": "zed_attack1",
      "basicAttackAnimations": ["zed_attack1", "zed_attack2"],
```

### 2-3. `Tools/LoLData/Build-LoLDefinitionPack.py`

champion asset normalization의 `basic_attack_animation` 아래에 추가:

```python
        basic_attack_animations = require_array(
            item.get("basicAttackAnimations", [basic_attack_animation]),
            f"models[{index}].basicAttackAnimations",
        )
        if not 1 <= len(basic_attack_animations) <= 4:
            fail(
                f"models[{index}].basicAttackAnimations must contain 1..4 entries"
            )
        for attack_index, attack_animation in enumerate(basic_attack_animations):
            if not isinstance(attack_animation, str) or not attack_animation:
                fail(
                    f"models[{index}].basicAttackAnimations[{attack_index}] "
                    "must be a non-empty string"
                )
        if len(set(basic_attack_animations)) != len(basic_attack_animations):
            fail(f"models[{index}].basicAttackAnimations must be unique")
        if basic_attack_animations[0] != basic_attack_animation:
            fail(
                f"models[{index}].basicAttackAnimations[0] must match "
                "basicAttackAnimation"
            )
```

normalized model record의 singular 다음에 추가:

```python
                "basicAttackAnimations": basic_attack_animations,
```

client visual C++ emission의 첫 `lines.extend(...)`를 singular까지 닫고 variant loop 뒤에 나머지 field list를 다시 여는 아래 완전 블록으로 교체한다. Python `for`를 list literal 안에 넣지 않는다.

```python
        lines.extend(
            [
                f"    ClientData::ChampionModelVisualDefinition MakeChampionModelVisual_{symbol}()",
                "    {",
                "        ClientData::ChampionModelVisualDefinition def{};",
                f"        def.key = 0x{key:08X}u;",
                f"        def.champion = eChampion::{record['champion']};",
                f"        def.displayName = {cpp_string(record['displayName'])};",
                f"        def.animPrefix = {cpp_string(record['animPrefix'])};",
                f"        def.idleAnimation = {cpp_string(record['idleAnimation'])};",
                f"        def.runAnimation = {cpp_string(record['runAnimation'])};",
                f"        def.basicAttackAnimation = {cpp_string(record['basicAttackAnimation'])};",
            ]
        )
        for attack_index, attack_animation in enumerate(
                record["basicAttackAnimations"]):
            lines.append(
                f"        def.basicAttackAnimations[{attack_index}] = "
                f"{cpp_string(attack_animation)};"
            )
        lines.append(
            "        def.basicAttackAnimationCount = "
            f"static_cast<u8_t>({len(record['basicAttackAnimations'])}u);"
        )
        lines.extend(
            [
                f"        def.basicAttackRange = {cpp_float(record['basicAttackRange'])};",
                f"        def.mesh.resourceRelativePath = {cpp_string(record['mesh'])};",
                f"        def.shader.runtimePath = {cpp_wstring(record['shader'])};",
                f"        def.defaultTexture.resourceRelativePath = {cpp_wstring(record['defaultTexture'])};",
            ]
        )
```

### 2-4. `Client/Private/Data/RuntimeVisualDefinitionOverlay.h/.cpp`

header의 model lookup 선언 아래에 추가:

```cpp
    const char* ResolveRuntimeChampionBasicAttackAnimation(
        eChampion champion,
        u32_t selector,
        u8_t* pOutVariantIndex = nullptr,
        u8_t* pOutVariantCount = nullptr);
```

`OwnedModel`에 추가:

```cpp
        std::string basicAttackAnimations[
            ClientData::kChampionBasicAttackAnimationMax];
```

`ParseChampionAssets`에서 `basicAttackAnimations`가 존재하는지 먼저 확인한 뒤 1..4 unique string array이고 첫 값이 singular와 같은지 검사한다. 문자열 소유권을 `OwnedModel`에 복사한 뒤 pointer/count를 `value`에 연결한다.

```cpp
            valid = valid &&
                entry.contains("basicAttackAnimations") &&
                entry["basicAttackAnimations"].is_array();
            const json* pAttackAnimations = valid
                ? &entry["basicAttackAnimations"]
                : nullptr;
            valid = valid && pAttackAnimations &&
                !pAttackAnimations->empty() &&
                pAttackAnimations->size() <=
                    ClientData::kChampionBasicAttackAnimationMax;
```

validation 성공 뒤:

```cpp
            const json& attackAnimations = *pAttackAnimations;
            valid = valid &&
                !attackAnimations.empty() &&
                attackAnimations.size() <=
                    ClientData::kChampionBasicAttackAnimationMax;
```

```cpp
            for (u32_t index = 0u;
                index < static_cast<u32_t>(attackAnimations.size());
                ++index)
            {
                if (!attackAnimations[index].is_string() ||
                    attackAnimations[index].get<std::string>().empty())
                {
                    outError = "champion basic attack animation must be a non-empty string";
                    return false;
                }
                owned.basicAttackAnimations[index] =
                    attackAnimations[index].get<std::string>();
            }
            if (owned.basicAttackAnimations[0] != owned.basicAttackAnimation)
            {
                outError = "champion basic attack primary mismatch";
                return false;
            }
            owned.value.basicAttackAnimationCount =
                static_cast<u8_t>(attackAnimations.size());
            for (u32_t lhs = 0u;
                lhs < owned.value.basicAttackAnimationCount;
                ++lhs)
            {
                for (u32_t rhs = lhs + 1u;
                    rhs < owned.value.basicAttackAnimationCount;
                    ++rhs)
                {
                    if (owned.basicAttackAnimations[lhs] ==
                        owned.basicAttackAnimations[rhs])
                    {
                        outError = "champion basic attack animations must be unique";
                        return false;
                    }
                }
            }
```

pointer 연결 loop:

```cpp
            for (u32_t attackIndex = 0u;
                attackIndex < owned.value.basicAttackAnimationCount;
                ++attackIndex)
            {
                owned.value.basicAttackAnimations[attackIndex] =
                    owned.basicAttackAnimations[attackIndex].c_str();
            }
```

namespace `ClientData`의 model lookup 다음에 resolver를 추가:

```cpp
    const char* ResolveRuntimeChampionBasicAttackAnimation(
        eChampion champion,
        u32_t selector,
        u8_t* pOutVariantIndex,
        u8_t* pOutVariantCount)
    {
        const ChampionModelVisualDefinition* visual =
            FindRuntimeChampionModelVisualDefinition(champion);
        if (!visual)
            visual = FindChampionModelVisualDefinition(champion);

        if (!visual)
        {
            if (pOutVariantIndex) *pOutVariantIndex = 0u;
            if (pOutVariantCount) *pOutVariantCount = 0u;
            return nullptr;
        }

        const u8_t count = visual->basicAttackAnimationCount;
        if (count == 0u)
        {
            if (pOutVariantIndex) *pOutVariantIndex = 0u;
            if (pOutVariantCount) *pOutVariantCount = 1u;
            return visual->basicAttackAnimation;
        }

        const u8_t index = static_cast<u8_t>(selector % count);
        if (pOutVariantIndex) *pOutVariantIndex = index;
        if (pOutVariantCount) *pOutVariantCount = count;
        const char* selected = visual->basicAttackAnimations[index];
        return selected && selected[0] != '\0'
            ? selected
            : visual->basicAttackAnimation;
    }
```

### 2-5. `Client/Private/Network/Client/EventApplier.cpp`

`RuntimeVisualDefinitionOverlay.h`를 include한다. `PlayReplicatedActionVisual`의 `champion` 조회부터 replicated action 처리 끝까지 기존 블록 전체를 아래로 교체해 trace까지 살아 있는 function scope를 만든다.

```cpp
    const auto& champion = world.GetComponent<ChampionComponent>(entity);
    eChampion animationChampion = champion.id;
    u8_t replicatedSourceSlot = SlotFromReplicatedAction(actionId);
    u32_t actionSequence = 0u;
    u8_t basicAttackVariantIndex = 0u;
    u8_t basicAttackVariantCount = 0u;
    if (world.HasComponent<ReplicatedActionComponent>(entity))
    {
        const auto& action = world.GetComponent<ReplicatedActionComponent>(entity);
        actionSequence = action.sequence;
        replicatedSourceSlot = action.sourceSlot;
        if (action.sourceChampion != eChampion::NONE &&
            action.sourceChampion != eChampion::END)
        {
            animationChampion = action.sourceChampion;
        }
    }
```

BA case를 아래 선택 규칙으로 교체:

```cpp
        const bool_t bStage2 =
            actionStage >= 2u && def && def->stage2AnimKey;
        const char* pAnimKey = bStage2
            ? def->stage2AnimKey
            : ClientData::ResolveRuntimeChampionBasicAttackAnimation(
                animationChampion,
                actionSequence > 0u ? actionSequence - 1u : 0u,
                &basicAttackVariantIndex,
                &basicAttackVariantCount);
        if (!pAnimKey)
            pAnimKey = cd->basicAttackKey;
        animName = PrefixAnim(*cd, pAnimKey);
```

실제 playback 후 Debug에서 64회 제한 trace를 추가한다.

```cpp
        if (id == eReplicatedActionId::BasicAttack)
        {
            static u32_t s_basicAttackVariantTraceCount = 0u;
            if (s_basicAttackVariantTraceCount < 64u)
            {
                char msg[256]{};
                sprintf_s(
                    msg,
                    "[BasicAttackVariant][Event] champion=%u seq=%u variant=%u/%u anim=%s played=%u\n",
                    static_cast<u32_t>(animationChampion),
                    actionSequence,
                    static_cast<u32_t>(basicAttackVariantIndex),
                    static_cast<u32_t>(basicAttackVariantCount),
                    animName.c_str(),
                    bPlayed ? 1u : 0u);
                OutputDebugStringA(msg);
                ++s_basicAttackVariantTraceCount;
            }
        }
```

기존 Sylas stage2 trace와 miss trace는 유지한다.

### 2-6. `Client/Private/Scene/Scene_InGameNetwork.cpp`

`RuntimeVisualDefinitionOverlay.h`를 include한다. 먼저 기존 `ResolveActionPresentationChampion` 전체를 EventApplier와 같은 identity 순서로 교체한다. 특히 Viego가 `sourceChampion == baseChampion`이어도 active `visualChampion` form으로 내려가야 한다.

```cpp
    eChampion ResolveActionPresentationChampion(
        CWorld& world,
        EntityID entity,
        eChampion baseChampion,
        const ActionStateComponent& action)
    {
        const auto actionId = static_cast<eActionStateId>(action.actionId);
        if (baseChampion == eChampion::SYLAS &&
            IsValidPresentationChampion(action.sourceChampion) &&
            action.sourceChampion != eChampion::SYLAS &&
            actionId == eActionStateId::SkillR)
        {
            return eChampion::SYLAS;
        }

        eChampion animationChampion = baseChampion;
        if (IsValidPresentationChampion(action.sourceChampion))
            animationChampion = action.sourceChampion;

        if (actionId == eActionStateId::ViegoConsumeSoul)
            return eChampion::VIEGO;

        if (animationChampion == baseChampion &&
            world.HasComponent<FormOverrideComponent>(entity))
        {
            const auto& form = world.GetComponent<FormOverrideComponent>(entity);
            const u8_t slot = NetworkActionToSkillSlot(action.actionId);
            if (form.bActive &&
                IsValidPresentationChampion(form.skillChampion) &&
                slot < 8u &&
                (form.skillSlotMask & static_cast<u8_t>(1u << slot)) != 0u)
            {
                return form.skillChampion;
            }
            if (form.bActive &&
                IsValidPresentationChampion(form.visualChampion) &&
                actionId != eActionStateId::SkillR)
            {
                return form.visualChampion;
            }
        }

        return animationChampion;
    }
```

그 다음 `ResolveNetworkActionAnimName`의 Sylas stage2 특례 다음, 일반 `pAnimKey` 선택 전에 추가:

```cpp
        const auto actionId = static_cast<eActionStateId>(action.actionId);
        if (actionId == eActionStateId::BasicAttack)
        {
            const char* pAnimKey =
                bStage2 && pSkillDef->stage2AnimKey
                ? pSkillDef->stage2AnimKey
                : ClientData::ResolveRuntimeChampionBasicAttackAnimation(
                    champion,
                    action.sequence > 0u ? action.sequence - 1u : 0u);
            return ResolveNetworkAnimName(*pChampionDef, pAnimKey);
        }
```

이로써 Event 실제 clip과 Scene duration 계산 clip이 동일해진다. non-BA는 기존 `SkillDef::animKey/stage2AnimKey` 흐름을 유지한다.

`actionState.actionRemainingSec` 계산 직후 Debug bounded trace를 추가해 Event tuple과 직접 대조한다. stage2도 trace에 남긴다.

```cpp
#if defined(_DEBUG)
                        if (static_cast<eActionStateId>(pAction->actionId) ==
                            eActionStateId::BasicAttack)
                        {
                            static u32_t s_basicAttackDurationTraceCount = 0u;
                            if (s_basicAttackDurationTraceCount < 64u)
                            {
                                char msg[320]{};
                                sprintf_s(
                                    msg,
                                    "[BasicAttackVariant][Scene] entity=%u champion=%u seq=%u stage=%u anim=%s duration=%.3f\n",
                                    static_cast<u32_t>(e),
                                    static_cast<u32_t>(actionChampion),
                                    pAction->sequence,
                                    static_cast<u32_t>(pAction->stage),
                                    actionAnimName.c_str(),
                                    actionState.actionRemainingSec);
                                OutputDebugStringA(msg);
                                ++s_basicAttackDurationTraceCount;
                            }
                        }
#endif
```

### 2-7. `Client/Private/Manager/Minion_Manager.cpp`

`UpdateMinionVisual`의 공격 clip 선택을 다음으로 교체한다.

```cpp
        const bool_t bTwoClipMinion =
            ms.type == static_cast<u32_t>(eMinionType::Melee) ||
            ms.type == static_cast<u32_t>(eMinionType::Ranged);
        const bool_t bTwoClipAttack = bTwoClipMinion || bTibbers;
        const bool_t bAlternateAttackClip = bTwoClipAttack && (
            actionSeq != 0u
                ? ((actionSeq & 1u) == 0u)
                : visual.bAlternateLocalAttack);
        if (actionSeq == 0u && bTwoClipAttack)
            visual.bAlternateLocalAttack = !visual.bAlternateLocalAttack;

        const char* pAttackKeyword = "attack";
        if (bTibbers)
            pAttackKeyword = bAlternateAttackClip ? "attack2" : "attack1";
        else if (bTwoClipMinion && bAlternateAttackClip)
            pAttackKeyword = "attack2";
```

기존 siege/super는 `"attack"` primary만 유지한다. 기존 Debug trace block 전체를 아래로 교체한다.

```cpp
#if defined(_DEBUG)
            static u32_t s_minionAnimTraceCount = 0u;
            if (s_minionAnimTraceCount < 128u)
            {
                char msg[288]{};
                sprintf_s(
                    msg,
                    "[MinionAnim] entity=%u seq=%u variant=%u keyword=%s direction=forward clip=%.3f cycle=%.3f speed=%.3f visual=%.3f\n",
                    static_cast<u32_t>(entity),
                    actionSeq,
                    bAlternateAttackClip ? 1u : 0u,
                    pAttackKeyword,
                    attackSeconds,
                    cycleSeconds,
                    playbackSpeed,
                    visualSeconds);
                OutputDebugStringA(msg);
                ++s_minionAnimTraceCount;
            }
#endif
```

### 2-8. `Tools/LoLData/Test-BasicAttackTimingContract.py`

기존 timing/Dragon 검증은 보존하고 `--variants-only`를 추가한다.

상단 import에 추가:

```python
import argparse
```

상수에 추가:

```python
EXPECTED_CHAMPION_BASIC_ATTACKS = {
    "ANNIE": (
        ("annie_2012_attack1", "skinned_mesh_annie_2012_attack1"),
        ("annie_2012_attack2", "skinned_mesh_annie_2012_attack2"),
    ),
    "ASHE": (
        ("attack1", "skinned_mesh_ashe_attack1"),
        ("attack2", "skinned_mesh_ashe_attack2"),
    ),
    "EZREAL": tuple(
        (f"attack{index}", f"skinned_mesh_ezreal_attack{index}")
        for index in range(1, 5)),
    "FIORA": (
        ("attack1", "skinned_mesh_fiora_attack1"),
        ("attack2", "skinned_mesh_fiora_attack2"),
    ),
    "GAREN": (
        ("garen_2013_attack_01", "skinned_mesh_garen_2013_attack_01"),
        ("garen_2013_attack_02", "skinned_mesh_garen_2013_attack_02"),
    ),
    "IRELIA": tuple(
        (f"attack_0{index}", f"skinned_mesh_irelia_attack_0{index}")
        for index in range(1, 4)),
    "JAX": (
        ("attack_1", "skinned_mesh_attack_1"),
        ("attack_2", "skinned_mesh_attack_2"),
    ),
    "KALISTA": (("attack1", "skinned_mesh_kalista_attack1"),),
    "KINDRED": tuple(
        (
            f"skinned_mesh_lamb_attack{index}",
            f"skinned_mesh_lamb_attack{index}",
        )
        for index in (1, 3, 4)),
    "LEESIN": tuple(
        (f"skinned_mesh_attack{index}", f"skinned_mesh_attack{index}")
        for index in range(1, 5)),
    "MASTERYI": tuple(
        (
            f"skinned_mesh_masteryi_2013_attack{index}",
            f"skinned_mesh_masteryi_2013_attack{index}",
        )
        for index in range(1, 3)),
    "RIVEN": tuple(
        (f"attack{index}", f"skinned_mesh_riven_attack{index}")
        for index in range(1, 4)),
    "SYLAS": tuple(
        (
            f"skinned_mesh_sylas_attack_0{index}",
            f"skinned_mesh_sylas_attack_0{index}",
        )
        for index in range(1, 3)),
    "VIEGO": tuple(
        (f"attack{index}", f"skinned_mesh_viego_attack{index}")
        for index in range(1, 3)),
    "YASUO": tuple(
        (f"attack{index}", f"skinned_mesh_yasuo_attack{index}")
        for index in range(1, 5)),
    "YONE": tuple(
        (f"attack{index}", f"skinned_mesh_yone_attack{index}")
        for index in range(1, 5)),
    "ZED": tuple(
        (f"zed_attack{index}", f"skinned_mesh_zed_attack{index}")
        for index in range(1, 3)),
}
MINION_VARIANT_CASES = (
    (
        RESOURCE_ROOT / "Texture/Object/Minion_Order/Melee/order_melee_textured.wmesh",
        (("attack", "minion_melee_attack"), ("attack2", "minion_melee_attack2")),
    ),
    (
        RESOURCE_ROOT / "Texture/Object/Minion_Chaos/melee/chaos_melee_textured.wmesh",
        (("attack", "minion_melee_attack"), ("attack2", "minion_melee_attack2")),
    ),
    (
        RESOURCE_ROOT / "Texture/Object/Minion_Order/Ranged/order_ranged_textured.wmesh",
        (("attack", "minion_caster_attack1"), ("attack2", "minion_caster_attack2")),
    ),
    (
        RESOURCE_ROOT / "Texture/Object/Minion_Chaos/ranged/chaos_ranged_textured.wmesh",
        (("attack", "minion_caster_attack"), ("attack2", "minion_caster_attack2")),
    ),
)
EXPECTED_CHAMPION_VARIANT_CLIPS = 44
EXPECTED_MULTI_VARIANT_CHAMPIONS = 16
```

기존 `resolve_basic_attack_clip`을 다음 두 함수로 교체한다. 이 코드는 runtime과 같은 sorted first-substring을 사용하되 skeleton-invalid `.wanim`을 먼저 건너뛴다.

```python
def resolve_runtime_valid_animation(
        mesh_path: Path, query: str) -> tuple[Path, float, float]:
    skeleton_hash = read_wskel_hash(mesh_path.with_suffix(".wskel"))
    anim_dir = mesh_path.parent / "anims"
    candidates = sorted(anim_dir.glob("*.wanim"), key=lambda path: str(path))
    for candidate in candidates:
        try:
            duration_ticks, ticks_per_second = read_valid_wanim(
                candidate, skeleton_hash)
        except ValueError:
            continue
        if query in candidate.stem:
            return candidate, duration_ticks, ticks_per_second
    raise ValueError(
        f"no runtime-valid .wanim contains '{query}' under {anim_dir}")


def resolve_basic_attack_clip(
        model: dict, animation: str | None = None
        ) -> tuple[Path, str, float, float]:
    prefix = str(model.get("animPrefix", ""))
    selected = str(
        model["basicAttackAnimation"] if animation is None else animation)
    query = selected if selected.startswith(prefix) else prefix + selected
    mesh_path = RESOURCE_ROOT / Path(str(model["mesh"]))
    path, duration_ticks, ticks_per_second = (
        resolve_runtime_valid_animation(mesh_path, query))
    return path, query, duration_ticks, ticks_per_second
```

`main` 앞에 추가:

```python
def validate_basic_attack_variants(assets: dict, errors: list[str]) -> None:
    clip_count = 0
    multi_count = 0
    for model in assets["models"]:
        champion = str(model["champion"]).upper()
        expected = EXPECTED_CHAMPION_BASIC_ATTACKS.get(champion)
        if expected is None:
            errors.append(f"{champion}: missing independent curation")
            continue
        expected_keys = [key for key, _ in expected]
        variants = model.get("basicAttackAnimations")
        if not isinstance(variants, list) or not 1 <= len(variants) <= 4:
            errors.append(f"{champion}: basicAttackAnimations must contain 1..4 entries")
            continue
        if any(not isinstance(value, str) or not value for value in variants):
            errors.append(f"{champion}: basicAttackAnimations contains an invalid entry")
            continue
        if len(set(variants)) != len(variants):
            errors.append(f"{champion}: basicAttackAnimations contains duplicates")
            continue
        if variants[0] != model["basicAttackAnimation"]:
            errors.append(f"{champion}: variant[0] does not match primary")
            continue
        if variants != expected_keys:
            errors.append(
                f"{champion}: variants={variants}, expected={expected_keys}")
            continue

        clip_count += len(variants)
        multi_count += int(len(variants) > 1)
        for variant, expected_stem in expected:
            try:
                path, query, _, _ = resolve_basic_attack_clip(model, variant)
                if path.stem != expected_stem:
                    raise ValueError(
                        f"first runtime substring match is {path.stem}, "
                        f"expected {expected_stem} for query {query}")
            except (OSError, struct.error, ValueError) as exc:
                errors.append(f"{champion}/{variant}: {exc}")

    if clip_count != EXPECTED_CHAMPION_VARIANT_CLIPS:
        errors.append(
            f"champion variant clip count={clip_count}, "
            f"expected={EXPECTED_CHAMPION_VARIANT_CLIPS}")
    if multi_count != EXPECTED_MULTI_VARIANT_CHAMPIONS:
        errors.append(
            f"multi-variant champion count={multi_count}, "
            f"expected={EXPECTED_MULTI_VARIANT_CHAMPIONS}")

    minion_clip_count = 0
    for mesh_path, variants in MINION_VARIANT_CASES:
        for query, expected_stem in variants:
            try:
                path, _, _ = resolve_runtime_valid_animation(
                    mesh_path, query)
                if path.stem != expected_stem:
                    raise ValueError(
                        f"first runtime substring match is {path.stem}, "
                        f"expected {expected_stem}")
                minion_clip_count += 1
            except (OSError, struct.error, ValueError) as exc:
                errors.append(f"{mesh_path.parent.name}/{expected_stem}: {exc}")

    if minion_clip_count != 8:
        errors.append(f"minion variant clip count={minion_clip_count}, expected=8")
```

`main` 첫 부분을 교체:

```python
def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--variants-only", action="store_true")
    args = parser.parse_args()

    assets = load_json(ASSET_PATH)
    errors: list[str] = []
    validate_basic_attack_variants(assets, errors)
    if args.variants_only:
        if errors:
            for error in errors:
                print(f"[BasicAttackVariant] FAIL: {error}", file=sys.stderr)
            return 1
        print(
            "[BasicAttackVariant] PASS: "
            "championClips=44 multiChampions=16 minionClips=8")
        return 0

    gameplay = load_json(GAMEPLAY_PATH)
    visuals = load_json(VISUAL_PATH)
```

기존 main 안의 두 번째 `assets = ...`와 두 번째 `errors = []`는 삭제한다. full mode는 variant errors도 기존 timing errors와 함께 보고하고, `--variants-only`는 기존에 알려진 비관련 Dragon source-string gate를 실행하지 않는다.

실행:

```powershell
python Tools/LoLData/Test-BasicAttackTimingContract.py --variants-only
python Tools/LoLData/Build-LoLDefinitionPack.py
python Tools/LoLData/Build-LoLDefinitionPack.py --check
```

### 2-9. generated output

generator만 실행해 다음 7개를 최신 dirty source 전체 기준으로 재생성한다. 손으로 편집하지 않는다.

```text
Data/LoL/ServerPrivate/Gameplay/ChampionGameplayDefs.json
Data/LoL/ServerPrivate/Gameplay/SkillGameplayDefs.json
Data/LoL/SharedContract/DefinitionManifest.json
Server/Private/Data/Generated/LoLGameplayDefinitions.generated.cpp
Client/Private/Data/Generated/LoLVisualDefinitions.generated.cpp
Shared/GameSim/Generated/ChampionAIPolicyData.generated.inl
.md/TODO/06-22/LOL_DEFINITION_PACK_PARITY.json
```

## 3. 구현 순서와 검증

1. 구현 직전 target source scoped diff와 baseline `--check`를 저장한다.
   - verify: baseline hash와 겹치는 dirty hunk를 기록
2. JSON/schema/generator/overlay, Event/Scene 공용 선택, minion 2-clip 선택을 반영한다.
   - verify: `rg`로 stage2 우선 및 두 consumer의 동일 resolver 호출 확인
3. asset contract test를 반영한다.
   - verify: `--variants-only` PASS, champions=44/multi=16/minions=8
4. generator를 실행한다. source 변경 뒤 실행 전 `--check`의 STALE 실패는 예상 결과이고 성공 gate로 세지 않는다.
5. target source + generated 7개를 scoped diff하고 `--check`, manifest/client/server hash 일치를 검사한다.
6. `git diff --check` 및 Client/Server Debug x64 `/m:1` 빌드.
7. normal network smoke에서 Yasuo 1→2→3→4, Irelia 1→2→3, LeeSin 1→2→3→4, melee/ranged 1↔2 Event/Scene tuple과 화면을 확인한다.
8. stage2 smoke에서 Sylas passive, Riven `attack1_ult`, Zed `skinned_mesh_zed_attack_passive`가 base variant보다 우선하는 Event/Scene trace를 확인한다.

검증 명령:

```powershell
python Tools/LoLData/Build-LoLDefinitionPack.py --check
python Tools/LoLData/Test-BasicAttackTimingContract.py --variants-only
python Tools/LoLData/Test-BasicAttackTimingContract.py
python Tools/LoLData/Build-LoLDefinitionPack.py
python Tools/LoLData/Build-LoLDefinitionPack.py --check
$clientHashLine = Select-String -LiteralPath Client/Private/Data/Generated/LoLVisualDefinitions.generated.cpp -Pattern 'return 0x([0-9A-F]+)u;'
$serverHashLine = Select-String -LiteralPath Server/Private/Data/Generated/LoLGameplayDefinitions.generated.cpp -Pattern 'kBuildHash = 0x([0-9A-F]+)u;' | Select-Object -First 1
$clientHash = [Convert]::ToUInt32($clientHashLine.Matches[0].Groups[1].Value, 16)
$serverHash = [Convert]::ToUInt32($serverHashLine.Matches[0].Groups[1].Value, 16)
$manifestHash = [uint32](Get-Content -Raw -LiteralPath Data/LoL/SharedContract/DefinitionManifest.json | ConvertFrom-Json).buildHash
if ($clientHash -ne $serverHash -or $clientHash -ne $manifestHash) { throw "definition hash mismatch: client=$clientHash server=$serverHash manifest=$manifestHash" }
git diff --check
& "C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe" Server/Include/Server.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1
& "C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe" Client/Include/Client.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1
```

full timing command은 구현 전 baseline부터 현재 Dragon source-string mapping 한 건 때문에 exit 1이다. 구현 후에도 실패가 정확히 동일한 `DRAGON: Jungle_Manager no longer maps...` 한 건이고 17 champion timing에 새 FAIL이 없는지 출력으로 대조한다. 이 기존 Dragon gate는 이번 BA variant PASS로 주장하지 않고 `HELD/비관련 기존 실패`로 RESULT에 기록한다.

## 성공 기준

- 중간 action이 없는 stage1 연속 BA는 sequence 기준으로 각 champion의 명시된 1~N clip을 반복한다.
- skill/status 뒤에도 마지막 BA의 다음 variant를 강제하는 strict BA-only ordinal은 이번 1차 범위가 아니며 필요 시 별도 client presentation state가 필요하다.
- Kalista는 count=1이라 기존 자세를 유지한다.
- Sylas 등 stage2 BA는 기존 stage2 clip이 variant보다 우선한다.
- 근접·원거리 미니언은 양 팀 모두 1/2를 교대한다.
- siege/super/Tibbers의 기존 동작을 회귀시키지 않는다.
- authoritative gameplay 값과 network schema는 변경되지 않는다.
- asset contract, codegen check, diff check, Client/Server Debug build가 통과한다.

## 독립 비평 gate

비평 주체: `/root/attack_variant_plan_critic` (read-only independent sub-agent)

초기/중간 P1 disposition:

1. Event/Scene Viego form identity 불일치 — `ACCEPTED`; Scene resolver 전체를 Event 순서와 같게 교체.
2. generator list literal 내부 loop 지시와 Event trace scope 불완전 — `ACCEPTED`; 실행 가능한 완전 교체 블록으로 수정.
3. test가 JSON 자기참조이며 first-match/curation을 독립 증명하지 못함 — `ACCEPTED`; 17 champion key+exact stem과 4 minion mesh/query+exact stem 정답표 추가.
4. global action sequence를 strict BA ordinal로 과장 — `ACCEPTED`; 중간 action 없는 연속 BA 보장으로 성공 기준 제한.
5. Scene duration/stage2 trace와 dirty overlap/hash/build gate 부족 — `ACCEPTED`; Event/Scene bounded trace, stage2 smoke, scoped diff와 3-hash assert 및 실제 vcxproj 명령 추가.
6. JSON/minion/Event 적용 블록과 full timing gate가 계획 형식상 불완전 — `ACCEPTED`; exact anchor/완전 교체와 기존 Dragon-only held failure 대조 추가.

재비평: P0=0, P1=0. curation 44/16, minion 8, stage2 우선, Event/Scene identity/sequence, overlay lifetime, hash assert와 build path를 재확인했다.

상태: `PASS`
