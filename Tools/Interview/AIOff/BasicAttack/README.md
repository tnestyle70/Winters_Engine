# AI-OFF Lab C — BasicAttack Decision

목표는 기본 공격 명령을 서버 권위 순서로 검증하고, 거절·추격·공격 액션 시작을 분리하는 순수 판정 함수를 백지에서 구현하는 것입니다.

## 제한

- 기본 제한 시간: 60분
- 압박 수정: 기본 통과 후 10분
- AI 코드 생성·완성 도구 사용 금지
- 제한 시간 전 `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`와 공개 원문 링크 열람 금지
- 수정 가능 파일: `BasicAttackLab.h`, `BasicAttackLab.cpp`
- 수정 금지 파일: `BasicAttackLabTests.cpp`, `BasicAttackPressureTests.cpp`, `Run-BasicAttackLab.ps1`

## 1단계 — 기본 판정

저장소 루트 PowerShell에서 실행합니다.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File Tools\Interview\AIOff\BasicAttack\Run-BasicAttackLab.ps1
```

최초 상태는 컴파일되지만 테스트가 실패해야 정상입니다. 두 후보자 파일만 수정해 `11/11 PASS`를 만드세요.

## 필수 판정 순서

1. 공격자 `canAttack`
2. target 존재
3. target Health 보유
4. target combat alive
5. targetable
6. 팀 규칙
7. cooldown
8. 양쪽 Transform 보유
9. `attackRange + attackerRadius + targetRadius`
10. 경계 밖은 Chase, 경계 이하는 BeginAttack

같은 non-neutral 팀은 거절하지만 Neutral 대 Neutral은 제품 코드와 같이 허용합니다. `BeginAttack`은 즉시 피해가 아니라 CombatAction 시작 결정을 뜻하며, 실제 피해는 별도 windup 시점의 책임입니다.

## 2단계 — 10분 압박 수정

기본 `11/11 PASS` 뒤 다음을 실행합니다.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File Tools\Interview\AIOff\BasicAttack\Run-BasicAttackLab.ps1 -Pressure
```

처음에는 `segmentWalkable` 필드가 없어서 컴파일 실패하는 것이 정상입니다. `AttackContext`에 아래 입력을 추가하고 10분 안에 `4/4 PASS`를 만드세요.

```c++
bool segmentWalkable{true};
```

이 압박 단계는 제품의 segment gate가 적용되는 공격자와 gate 면제가 아닌 target을 전제로 단순화합니다. 사거리 안이어도 세그먼트가 막히면 Reject가 아니라 Chase이며, 기존 거절 우선순위와 사거리 밖 Chase는 그대로 유지해야 합니다.

## 통과 직후 90초 설명

1. 거절 순서가 사용자 피드백과 디버깅에 왜 중요한가?
2. 충돌 반경을 공격 사거리에 더하는 이유는?
3. BeginAttack과 실제 damage 적용을 분리한 이유는?
4. segment blocked를 Reject가 아니라 Chase로 둔 대가는 무엇인가?

## 시간 종료 후 비교

- 대상·팀·cooldown 검증: https://github.com/tnestyle70/Winters_Engine/blob/2aa67b0908857813c4d4753a9e0fbd0c099f924a/Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp#L3115-L3200
- 사거리·세그먼트·액션 시작: https://github.com/tnestyle70/Winters_Engine/blob/2aa67b0908857813c4d4753a9e0fbd0c099f924a/Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp#L3201-L3285

기본과 압박 수정을 모두 통과한 뒤 48시간 후 무자료 재시험까지 통과해야 `MASTERED`입니다.
