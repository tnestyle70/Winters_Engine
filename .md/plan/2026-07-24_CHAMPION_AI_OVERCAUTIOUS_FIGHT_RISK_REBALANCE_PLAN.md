Session - 강한 플레이어 앞에서 적 봇의 영구 후퇴를 막되 관측 스킬·경제 위험 판단은 보존
좌표: 신규 좌표 후보 · 축: C1 기준계, C6 가지치기
관련: 2026-07-18_CHAMPION_AI_COMBAT_FARM_YONE_SOUL_UNBOUND_PLAN.md, 2026-07-18_CHAMPION_AI_AGGRESSION_MID_GROUP_YONE_COMBO_MINION_STUCK_PLAN.md

## 1. 결정 기록

① 문제·제약: `EstimateObservedEnemyComboDamageRatioImpl`은 보이는 적의 준비된 BA와 Q/W/E/R을 자원·stage·사거리로 걸러 방어력 이후 예상 피해/내 최대 HP 비율로 합산한다. `ChampionFightValue`는 경제 열세 최대 `-0.10`, 관측 콤보 위험 최대 `-0.45`를 적용하고, `RetreatValue`는 같은 위험에 최대 `+0.65`를 적용한다. 두 brain의 즉시 후퇴 문턱도 `0.65`라서 위험비 `1.0 × 0.65 == 후퇴 문턱 0.65`가 되어 풀피·무포탑에서도 영구 후퇴한다. `selfGold/enemyGold`는 지갑 골드가 아니라 관측 인벤토리 구매가치이므로 강한 상대의 아이템은 경제항과 실제 예상 피해에 겹쳐 반영된다. 기본 difficulty `2`의 PlayerLike HP gate도 존재하지만 full/full 재현에서는 이미 통과하므로 이번 수정 대상이 아니다. `ExecuteLaneCombat`의 `FarmMinion -> FollowWave` 폴스루도 이미 살아 있어 이전 정지 문제와는 별개다. 관측·결정론·GameCommand-only 경계는 유지해야 한다.
② 순진한 해법의 실패: 두 항을 `×0`으로 만들면 강한 상대뿐 아니라 실제 lethal spell·item spike도 무시한다. 후퇴 문턱만 올리면 Fight가 Farm에 계속 져 챔피언 공격 부재가 남는다.
③ 메커니즘: 경제항 `0.10→0.05`, Fight 위험 `0.45→0.225`로 절반 완화한다. Retreat 위험은 `0.65→0.50`으로만 낮춰 풀피·무포탑에서는 단독 강제 후퇴를 막되, `retreatHp + 0.01`의 저체력 lethal 위험에서는 건강 압력과 합쳐 새 Retreat를 시작하게 한다. PlayerLike 심각 체력차 tolerance `0.30`은 보존한다.
④ 대조: A `×0`은 체감 효과 5/5·회귀 위험 5/5·비용 1/5, B 비대칭 완화(`0.05/0.225/0.50`)는 효과 4/5·위험 2/5·비용 2/5, C 후퇴 문턱만 상향은 효과 2/5·위험 3/5·비용 1/5다. 플레이어 체감 기준 B를 권장한다.
⑤ 대가: 열세 bot의 교전·사망이 늘 수 있다. 실제 5v5에서 무모한 재진입이나 원거리 bot의 과도한 맞딜이 보이면 전역 수치를 더 낮추지 말고 poke/all-in 후보 분리가 필요하다.

## 소유권 경계

- 실제 변경은 Shared/GameSim의 관측된 후보 점수에만 둔다. brain은 계산된 점수를 소비하는 현재 계약을 유지한다.
- Bot AI는 계속 `GameCommand` 생산자이며 HP·피해·위치·쿨다운 truth를 직접 수정하지 않는다.
- hard safety인 `selfHp <= retreatHp`, 적 포탑 내부, capability/target legality, 진행 중 combo/dive commitment 우선순위는 바꾸지 않는다.
- 관련 두 소스는 이미 다른 작업 변경을 포함한 dirty 파일이다. 아래의 정확한 상수·probe 블록만 수술하고 인접 변경은 보존한다.

## 2. 반영해야 하는 코드

### 2-1. C:/Users/user/Desktop/Winters/Shared/GameSim/Systems/ChampionAI/ChampionAIValuation.cpp

기존 코드:

```cpp
    namespace
    {
        f32_t ClampSigned(f32_t v)
        {
            return std::clamp(v, -1.f, 1.f);
        }
    }
```

아래로 교체:

```cpp
    namespace
    {
        constexpr f32_t kFightEconomyLeadWeight = 0.05f;
        constexpr f32_t kFightObservedComboRiskWeight = 0.225f;
        constexpr f32_t kRetreatObservedComboRiskWeight = 0.50f;

        f32_t ClampSigned(f32_t v)
        {
            return std::clamp(v, -1.f, 1.f);
        }
    }
```

기존 코드:

```cpp
    f32_t ChampionFightValue(const ValueInput& in)
    {
        // 기존 점수식을 보존하고 경제 우위 항만 명시적으로 추가한다.
        f32_t score = 0.45f;
        score += (in.selfHpRatio - in.retreatHpRatio) * 0.30f;            // 자기 생존 여유
        score += HealthLead(in) * 0.35f;                                 // 체력 우위(딜교환)
        score += (in.enemyDistance <= in.engageRange) ? 0.20f : -0.10f;  // 진입 사거리
        score += in.bAlliedWaveNearby ? 0.10f : 0.f;                     // 백업 웨이브
        score += EconomyLead(in) * 0.10f;                                // 경제 우위(신규)
        score -= in.turretDanger * 0.50f * in.turretRiskWeight;          // 포탑 위험
        score -= WintersMath::Clamp01(in.incomingComboDamageRatio) * 0.45f;
        return WintersMath::Clamp01(score);
    }
```

아래로 교체:

```cpp
    f32_t ChampionFightValue(const ValueInput& in)
    {
        f32_t score = 0.45f;
        score += (in.selfHpRatio - in.retreatHpRatio) * 0.30f;            // 자기 생존 여유
        score += HealthLead(in) * 0.35f;                                 // 체력 우위(딜교환)
        score += (in.enemyDistance <= in.engageRange) ? 0.20f : -0.10f;  // 진입 사거리
        score += in.bAlliedWaveNearby ? 0.10f : 0.f;                     // 백업 웨이브
        score += EconomyLead(in) * kFightEconomyLeadWeight;              // 관측 구매가치 우위
        score -= in.turretDanger * 0.50f * in.turretRiskWeight;          // 포탑 위험
        score -= WintersMath::Clamp01(in.incomingComboDamageRatio) *
            kFightObservedComboRiskWeight;
        return WintersMath::Clamp01(score);
    }
```

기존 코드:

```cpp
    f32_t RetreatValue(const ValueInput& in)
    {
        const f32_t reengage = (std::max)(in.reengageHpRatio, 0.01f);
        const f32_t healthPressure = WintersMath::Clamp01(
            (reengage - in.selfHpRatio) / reengage);
        f32_t score = healthPressure * 0.75f +
            in.turretDanger * 0.75f * in.turretRiskWeight +
            WintersMath::Clamp01(in.incomingComboDamageRatio) * 0.65f;
        if (in.selfHpRatio <= in.retreatHpRatio)
            score = 1.f;
        return WintersMath::Clamp01(score);
    }
```

아래로 교체:

```cpp
    f32_t RetreatValue(const ValueInput& in)
    {
        const f32_t reengage = (std::max)(in.reengageHpRatio, 0.01f);
        const f32_t healthPressure = WintersMath::Clamp01(
            (reengage - in.selfHpRatio) / reengage);
        f32_t score = healthPressure * 0.75f +
            in.turretDanger * 0.75f * in.turretRiskWeight +
            WintersMath::Clamp01(in.incomingComboDamageRatio) *
                kRetreatObservedComboRiskWeight;
        if (in.selfHpRatio <= in.retreatHpRatio)
            score = 1.f;
        return WintersMath::Clamp01(score);
    }
```

기존 코드:

```cpp
        const f32_t fightOpportunity =
            0.45f +
            (in.selfHpRatio - in.retreatHpRatio) * 0.30f +
            HealthLead(in) * 0.35f +
            ((in.enemyDistance <= in.engageRange) ? 0.20f : -0.10f) +
            (in.bAlliedWaveNearby ? 0.10f : 0.f) +
            EconomyLead(in) * 0.10f;
        setTerm(out.fight, 0u, fightOpportunity, in.fightUtilityWeight);
        setTerm(out.fight, 1u, in.turretDanger,
            -0.50f * in.turretRiskWeight * in.fightUtilityWeight);
        setTerm(out.fight, 2u,
            WintersMath::Clamp01(in.incomingComboDamageRatio),
            -0.45f * in.fightUtilityWeight);
        const f32_t fightScore = in.bEnemyChampionTargetable
            ? WintersMath::Clamp01(
                ChampionFightValue(in) * in.fightUtilityWeight)
            : 0.f;
        closeCandidate(out.fight, 3u, fightScore);

        const f32_t reengage = (std::max)(in.reengageHpRatio, 0.01f);
        const f32_t healthPressure = WintersMath::Clamp01(
            (reengage - in.selfHpRatio) / reengage);
        setTerm(out.retreat, 0u, healthPressure, 0.75f);
        setTerm(out.retreat, 1u, in.turretDanger,
            0.75f * in.turretRiskWeight);
        setTerm(out.retreat, 2u,
            WintersMath::Clamp01(in.incomingComboDamageRatio), 0.65f);
        closeCandidate(out.retreat, 3u, RetreatValue(in));
```

아래로 교체:

```cpp
        const f32_t fightOpportunity =
            0.45f +
            (in.selfHpRatio - in.retreatHpRatio) * 0.30f +
            HealthLead(in) * 0.35f +
            ((in.enemyDistance <= in.engageRange) ? 0.20f : -0.10f) +
            (in.bAlliedWaveNearby ? 0.10f : 0.f) +
            EconomyLead(in) * kFightEconomyLeadWeight;
        setTerm(out.fight, 0u, fightOpportunity, in.fightUtilityWeight);
        setTerm(out.fight, 1u, in.turretDanger,
            -0.50f * in.turretRiskWeight * in.fightUtilityWeight);
        setTerm(out.fight, 2u,
            WintersMath::Clamp01(in.incomingComboDamageRatio),
            -kFightObservedComboRiskWeight * in.fightUtilityWeight);
        const f32_t fightScore = in.bEnemyChampionTargetable
            ? WintersMath::Clamp01(
                ChampionFightValue(in) * in.fightUtilityWeight)
            : 0.f;
        closeCandidate(out.fight, 3u, fightScore);

        const f32_t reengage = (std::max)(in.reengageHpRatio, 0.01f);
        const f32_t healthPressure = WintersMath::Clamp01(
            (reengage - in.selfHpRatio) / reengage);
        setTerm(out.retreat, 0u, healthPressure, 0.75f);
        setTerm(out.retreat, 1u, in.turretDanger,
            0.75f * in.turretRiskWeight);
        setTerm(out.retreat, 2u,
            WintersMath::Clamp01(in.incomingComboDamageRatio),
            kRetreatObservedComboRiskWeight);
        closeCandidate(out.retreat, 3u, RetreatValue(in));
```

### 2-2. C:/Users/user/Desktop/Winters/Tools/SimLab/main.cpp

`RunChampionAIAggressionTraceProbe`의 아래 기존 코드:

```cpp
        if (breakdown.fight.score <
            breakdown.farm.score + ai.fChampionScoreMargin)
        {
            std::printf(
                "[SimLab][ChampionAI][AggressionTrace] FAIL: engage fight=%.3f farm=%.3f\n",
                breakdown.fight.score,
                breakdown.farm.score);
            return false;
        }
```

아래에 추가:

```cpp
        struct StrongOpponentCase
        {
            eChampion champion = eChampion::END;
            bool_t bExpectAttack = false;
        };
        const StrongOpponentCase strongOpponentCases[] =
        {
            { eChampion::YONE, true },
            { eChampion::IRELIA, true },
            { eChampion::JAX, true },
            { eChampion::ASHE, false },
        };
        for (const StrongOpponentCase& testCase : strongOpponentCases)
        {
            const ChampionAIProfile& caseProfile =
                GetChampionAIProfile(testCase.champion);
            ChampionAIComponent caseAI = ai;
            caseAI.champion = testCase.champion;
            caseAI.retreatHpRatio = caseProfile.retreatHpRatio;
            caseAI.reengageHpRatio = caseProfile.reengageHpRatio;
            caseAI.fDecisionSelfHpRatio = 1.f;
            caseAI.fDecisionEnemyHpRatio = 1.f;

            ChampionAIValuation::ValueInput strongInput = input;
            strongInput.selfHpRatio = 1.f;
            strongInput.enemyHpRatio = 1.f;
            strongInput.selfGold = 0.f;
            strongInput.enemyGold = 1000.f;
            strongInput.incomingComboDamageRatio = 1.f;
            strongInput.retreatHpRatio = caseProfile.retreatHpRatio;
            strongInput.reengageHpRatio = caseProfile.reengageHpRatio;
            strongInput.fightUtilityWeight = caseProfile.aggression;
            strongInput.farmUtilityWeight =
                caseProfile.minionPressureWeight * caseProfile.lastHitWeight;
            strongInput.siegeUtilityWeight = caseProfile.siegeWeight;
            strongInput.turretRiskWeight = caseProfile.turretRiskWeight;
            strongInput.bAlliedWaveNearby = true;

            const ChampionAIValuation::UtilityBreakdown strongBreakdown =
                ChampionAIValuation::BuildUtilityBreakdown(strongInput);
            ChampionAIBrainInput strongBrainInput{};
            strongBrainInput.bCanAttackChampion = true;
            strongBrainInput.fRetreatScore = strongBreakdown.retreat.score;
            strongBrainInput.fChampionScore = strongBreakdown.fight.score;
            strongBrainInput.fFarmScore = strongBreakdown.farm.score;
            strongBrainInput.fStructureScore = strongBreakdown.siege.score;
            const eChampionAIIntent strongIntent =
                ResolveChampionAIBrain(eChampionAIBrainType::PlayerLike)
                    .DecideLaneCombatIntent(caseAI, strongBrainInput);
            const eChampionAIIntent expectedIntent = testCase.bExpectAttack
                ? eChampionAIIntent::AttackChampion
                : eChampionAIIntent::FarmMinion;
            if (strongBreakdown.retreat.score >= 0.65f ||
                strongIntent != expectedIntent)
            {
                std::printf(
                    "[SimLab][ChampionAI][AggressionTrace] FAIL: strong opponent champion=%u intent=%u fight=%.3f farm=%.3f retreat=%.3f\n",
                    static_cast<u32_t>(testCase.champion),
                    static_cast<u32_t>(strongIntent),
                    strongBreakdown.fight.score,
                    strongBreakdown.farm.score,
                    strongBreakdown.retreat.score);
                return false;
            }

            ChampionAIValuation::ValueInput noRiskInput = strongInput;
            noRiskInput.incomingComboDamageRatio = 0.f;
            const ChampionAIValuation::UtilityBreakdown noRiskBreakdown =
                ChampionAIValuation::BuildUtilityBreakdown(noRiskInput);
            if (strongBreakdown.fight.score >= noRiskBreakdown.fight.score ||
                strongBreakdown.retreat.score <= noRiskBreakdown.retreat.score)
            {
                std::printf(
                    "[SimLab][ChampionAI][AggressionTrace] FAIL: combo risk erased champion=%u\n",
                    static_cast<u32_t>(testCase.champion));
                return false;
            }

            ChampionAIValuation::ValueInput lowHpRiskInput = strongInput;
            lowHpRiskInput.selfHpRatio = caseProfile.retreatHpRatio + 0.01f;
            const ChampionAIValuation::UtilityBreakdown lowHpRiskBreakdown =
                ChampionAIValuation::BuildUtilityBreakdown(lowHpRiskInput);
            ChampionAIValuation::ValueInput lowHpSafeInput = lowHpRiskInput;
            lowHpSafeInput.incomingComboDamageRatio = 0.f;
            const ChampionAIValuation::UtilityBreakdown lowHpSafeBreakdown =
                ChampionAIValuation::BuildUtilityBreakdown(lowHpSafeInput);
            const bool_t bYoneReturnPreserved =
                testCase.champion != eChampion::YONE ||
                (lowHpRiskBreakdown.retreat.score >= 0.50f &&
                 lowHpRiskBreakdown.retreat.score >=
                    lowHpRiskBreakdown.fight.score +
                        caseAI.fChampionScoreMargin);
            if (lowHpRiskBreakdown.retreat.score < 0.65f ||
                lowHpSafeBreakdown.retreat.score >= 0.65f ||
                !bYoneReturnPreserved)
            {
                std::printf(
                    "[SimLab][ChampionAI][AggressionTrace] FAIL: low-HP safety champion=%u risky=%.3f safe=%.3f fight=%.3f\n",
                    static_cast<u32_t>(testCase.champion),
                    lowHpRiskBreakdown.retreat.score,
                    lowHpSafeBreakdown.retreat.score,
                    lowHpRiskBreakdown.fight.score);
                return false;
            }
        }

        ChampionAIValuation::ValueInput economyDeficit = input;
        economyDeficit.selfHpRatio = 1.f;
        economyDeficit.enemyHpRatio = 1.f;
        economyDeficit.selfGold = 0.f;
        economyDeficit.enemyGold = 500.f;
        economyDeficit.incomingComboDamageRatio = 0.50f;
        economyDeficit.bAlliedWaveNearby = false;
        ChampionAIValuation::ValueInput economyNeutral = economyDeficit;
        economyNeutral.enemyGold = 0.f;
        ChampionAIValuation::ValueInput economyLead = economyNeutral;
        economyLead.selfGold = 500.f;
        const ChampionAIValuation::UtilityScores deficitScores =
            ChampionAIValuation::BuildUtilityScores(economyDeficit);
        const ChampionAIValuation::UtilityScores neutralScores =
            ChampionAIValuation::BuildUtilityScores(economyNeutral);
        const ChampionAIValuation::UtilityScores leadScores =
            ChampionAIValuation::BuildUtilityScores(economyLead);
        if (deficitScores.fight >= neutralScores.fight ||
            neutralScores.fight >= leadScores.fight)
        {
            std::printf(
                "[SimLab][ChampionAI][AggressionTrace] FAIL: economy monotonicity deficit=%.3f neutral=%.3f lead=%.3f\n",
                deficitScores.fight,
                neutralScores.fight,
                leadScores.fight);
            return false;
        }
```

기존 코드:

```cpp
        std::printf(
            "[SimLab][ChampionAI][AggressionTrace] PASS: legal engage, severe HP gate, farm interrupt, exact term sums\n");
```

아래로 교체:

```cpp
        std::printf(
            "[SimLab][ChampionAI][AggressionTrace] PASS: profile counterplay/safety, retained risk/economy, severe HP gate, farm interrupt, exact term sums\n");
```

## 3. 검증

예측:

- 위험비 `1.0`, 구매가치 `-1000`, 양측 풀피, 무포탑, 아군 웨이브에서 Yone/Irelia/Jax의 실제 PlayerLike intent는 `AttackChampion`이고, Ashe는 `FarmMinion`이지만 누구도 `Retreat`에 고정되지 않는다.
- 같은 네 profile에서 위험비 `0→1`이면 Fight는 내려가고 Retreat는 올라가므로 상대 스킬 신호가 `×0`으로 사라지지 않는다.
- 같은 네 profile에서 `selfHp = retreatHp + 0.01`, 위험비 `1.0`이면 `Retreat >= 0.65`, 위험비 `0`이면 `Retreat < 0.65`다.
- Yone의 같은 저체력 lethal 조건은 E 안전 복귀 조건 `Retreat >= 0.50 && Retreat >= Fight + margin`을 유지한다.
- 비포화 구매가치 차이 `-500→0→+500`에서 Fight가 단조 증가하므로 경제 신호와 가중치가 모두 남는다.
- PlayerLike의 기존 심각 체력차 gate `0.30`과 기존 `0.80/0.69` 경계 probe는 불변이다.
- `selfHp <= retreatHp`, 적 포탑 내부, CC/capability block, active combo/dive 우선순위는 불변이다.
- Bot AI는 GameCommand 생산자이며 게임플레이 진실을 직접 변경하지 않는다.

검증 명령:

- `& "C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe" Tools/SimLab/SimLab.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1`
- `Tools/Bin/Debug/SimLab.exe 600 1234`
- 같은 SimLab 명령을 2회 실행해 same-seed hash와 `AggressionTrace` PASS를 대조한다.
- `& "C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe" Server/Include/Server.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1`
- `& "C:/Program Files/Microsoft Visual Studio/2022/Community/MSBuild/Current/Bin/MSBuild.exe" Client/Include/Client.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1`
- `git diff --check -- Shared/GameSim/Systems/ChampionAI/ChampionAIValuation.cpp Tools/SimLab/main.cpp`
- `$hits = Select-String -Path ".md/plan/2026-07-24_CHAMPION_AI_OVERCAUTIOUS_FIGHT_RISK_REBALANCE_PLAN.md" -Pattern '[ \t]+$'; if ($hits) { $hits; throw "PLAN trailing whitespace" }`

천장 30% 런타임 스모크:

- 정상 F5 1인+봇 경기에서 melee(Yone/Irelia/Jax 중 1명)와 ranged(Ashe)에게 각각 플레이어 구매가치 약 `+1000`, Q/W/E/R ready, 양측 풀피, 무포탑 상태를 만들고 F9 candidate evidence를 각 30초 관측한다.
- melee는 같은 evidence tick에 구매가치 열세·콤보 위험 term·`AttackChampion` intent·실제 제출 GameCommand가 함께 보여야 한다.
- ranged는 `AttackChampion`을 강제하지 않지만 `Retreat == 0.65` 고정 없이 `FarmMinion/AttackChampion` 중 하나를 실제 명령으로 수행해야 한다.
- 같은 bot을 `retreatHp + 0.01`로 내리고 위험비 `1.0`을 유지하면 즉시 Retreat가 시작되어야 하며, `retreatHp` 아래 또는 적 포탑 안의 기존 hard safety도 유지되어야 한다.

미검증:

- 원거리 farm-heavy profile 모두가 강한 플레이어에게 챔피언 공격을 선택한다는 보장은 없다. Ashe처럼 Farm 가중치가 높은 profile은 위험 완화 뒤에도 합리적으로 Farm을 고를 수 있다.
- 실제 5v5 사망률·CS·승률 변화는 30초 체감 스모크만으로 판정할 수 없다.

확인 필요:

- 인터뷰 선택: 권장안 B(Fight 위험 `0.225`, Retreat 위험 `0.50`, 경제 `0.05`, HP gate 불변)를 적용할지, 위험/경제를 완전히 제거하는 A, 후퇴 문턱만 올리는 C 중 하나를 확정한다.
- 권장안 B가 확정되면 독립 비평의 P0/P1 잔존 0을 확인한 뒤에만 소스 구현을 시작한다.

## 서브 에이전트 비평

- 비평 주체: `/root/ai_fight_risk_plan_critic`
- 1차 판정: FAIL · P0 0 · P1 4 · P2 3
- P1-1 수용: Retreat `0.325`가 저체력 lethal 신규 후퇴를 없앤다는 지적에 따라 `0.50`으로 수정하고 full-HP/low-HP 양방향 probe와 Yone E 안전 복귀 경계를 추가했다.
- P1-2 수용: full/full 증상과 무관한 HP tolerance `0.30→0.45` 변경 및 `0.55/0.54` probe를 제거했다.
- P1-3 수용: strong-opponent 점수를 실제 PlayerLike brain 입력으로 연결해 intent까지 단언한다.
- P1-4 수용: 전역 상수의 대표 matrix를 Yone/Irelia/Jax/Ashe로 넓히고 melee+ranged 런타임 스모크를 요구한다.
- P2-1 수용: 별도 현재 증거 절을 결정 기록 ①에 합쳤다.
- P2-2 수용: 경제 신호 검증을 비포화 `-500/0/+500` 단조성으로 바꿨다.
- P2-3 수용: untracked PLAN은 별도 PowerShell trailing-whitespace 검사로 검증한다.
- 2차 판정: PASS · P0 0 · P1 0 · P2 1
- 2차 P2 수용: B를 “절반 완화”로 부른 표현을 실제 수치와 맞는 “비대칭 완화(`0.05/0.225/0.50`)"로 고쳤다.
- 최종 상태: 구현 차단 P0/P1 0 · 독립 비평 PASS
