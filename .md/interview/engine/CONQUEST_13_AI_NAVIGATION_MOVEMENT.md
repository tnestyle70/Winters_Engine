# CONQUEST 13 — AI · Navigation · Movement

> 목표: Winters의 LoL 봇이 무엇을 보고, 어떻게 선택하고, 어떤 명령을 내리며, 서버가 그 명령을 어떻게 길과 실제 이동으로 바꾸는지 쉬운 말·코드·수치로 설명한다.
>
> 기준일: 2026-07-19
>
> 검토 범위: 현재 로컬 소스 read-only 감사 + 2026-07-13~18 보존 보고서
>
> 이번 세션 제한: 소스 수정·빌드·런타임 검증 없음. 문서와 이력서 문장만 갱신한다.

---

## 0. 가장 쉬운 결론

먼저 세 가지를 분리해야 한다.

```text
AI        = 어디로 가고 누구를 때릴지 결정한다.
Navigation = 현재 위치에서 목표까지 갈 길을 찾는다.
Movement   = 찾은 길을 따라 이번 tick에 실제로 얼마나 움직일지 계산한다.
```

사람으로 비유하면 다음과 같다.

```text
AI         : "체력이 낮으니 우리 포탑 뒤로 후퇴하자."
Navigation : "직선은 벽이니 오른쪽 길로 돌아가자."
Movement   : "이번 1/30초에는 이 방향으로 10cm 이동하자."
```

Winters LoL 서버에서 실제 흐름은 다음이다.

```text
관찰
→ Retreat/Fight/Farm/Siege 가치 비교
→ 챔피언별 행동·콤보 선택
→ GameCommand 생성
→ 플레이어와 같은 authoritative executor 검증
→ NavGrid에서 경로 생성
→ MoveSystem이 한 tick씩 이동
→ Snapshot/Event로 Client에 복제
```

핵심 설계는 두 문장이다.

> 봇은 HP나 위치를 직접 고치지 않고 플레이어처럼 `GameCommand`만 만든다.

> 길찾기가 성공해도 실제 이동이 계속 진전되는지는 별도로 감시하며, 3초 동안 후퇴 목표에 5cm도 가까워지지 않으면 기존 안전 행동인 Recall로 복구한다.

---

## 1. 기존 문서에서 반드시 바로잡을 내용

기존 `09_ai_navigation.md`의 “MCTS 5초 + BT 매 tick” 설명은 현재 LoL 서버 봇의 실제 제품 경로가 아니다.

현재 소스 기준 제품 경로는 다음이다.

```text
ChampionAIPerception
→ ChampionAIValuation
→ RuleBased 또는 PlayerLike brain
→ Champion-specific combo/profile
→ GameCommand
→ CDefaultCommandExecutor
```

Engine에는 `MCTSSystem`과 BT 관련 기반 코드가 남아 있지만, 이것을 현재 LoL 서버의 authoritative bot이라고 설명하면 안 된다.

| 구분 | 현재 판단 |
|---|---|
| LoL authoritative champion bot | Utility + RuleBased/PlayerLike brain + 챔피언별 profile/combo |
| Engine MCTS/BT 코드 | 범용·과거·확장 기반. 현재 LoL 제품 제어 경로가 아님 |
| `Decision` brain | 외부 판단 모듈 연결 자리. 현재는 RuleBased로 위임 |
| learned `.wbc` policy | 서버에서는 shadow 관찰용. production active controller가 아님 |
| Debug active learned canary | SimLab의 checkpoint two-pass 실험. production 경로가 아님 |

면접에서는 이렇게 정정한다.

> 초기에는 MCTS/BT 계층도 실험했지만, 현재 LoL 서버 봇의 authoritative 경로는 5Hz Utility 판단과 챔피언별 콤보 규칙입니다. 학습 정책은 고정 artifact를 shadow 평가하거나 Debug canary에서만 실행했고 production 승급은 하지 않았습니다.

---

## 2. 한 tick의 전체 여정

```mermaid
flowchart LR
    O["Perception<br/>보이는 사실 수집"] --> U["Utility<br/>Retreat/Fight/Farm/Siege"]
    U --> B["Brain<br/>RuleBased / PlayerLike"]
    B --> P["Profile & Combo<br/>챔피언별 행동 구체화"]
    P --> C["GameCommand<br/>Move / Attack / Skill / Recall"]
    C --> E["Authoritative Executor<br/>검증 후 적용"]
    E --> N["Navigation<br/>Direct 또는 A*"]
    N --> M["Movement<br/>회피·클램프·진행 감시"]
    M --> S["Snapshot / Event<br/>Client 표현"]
```

서버 `CGameRoom::Tick`의 중요한 순서는 다음과 같다.

```text
Status/ForcedMotion 갱신
→ Player command drain
→ Phase_ServerBotAI
→ Phase_ExecuteCommands
→ Simulation systems
→ Event
→ Snapshot
→ Keyframe
```

봇이 생산한 명령은 `m_pendingExecCommands`에 들어가고, 플레이어 명령과 같은 `Phase_ExecuteCommands`와 executor를 지난다.

따라서 다음 두 경로가 갈라지지 않는다.

```text
사람: Network Input → GameCommand ┐
                                ├→ 같은 Executor → authoritative state
봇:   Server AI → GameCommand ───┘
```

### 왜 이 구조가 중요한가

봇이 직접 다음처럼 쓰면 위험하다.

```cpp
transform.position = goal;
enemy.hp -= damage;
skill.cooldown = 0;
```

이렇게 되면 플레이어에게 적용되는 사거리·마나·쿨다운·타깃 유효성 검사를 봇만 우회할 수 있다.

Winters에서는 봇도 다음처럼 명령만 만든다.

```text
Move
BasicAttack
CastSkill
Flash
Recall
BuyItem
UseItem
LevelSkill
```

최종 결과를 정하는 주체는 AI가 아니라 서버 executor다.

---

## 3. AI는 무엇을 보는가 — Perception

`ChampionAIPerception`은 판단에 필요한 사실을 한 구조체로 평탄화한다.

대표 입력은 다음과 같다.

| 범주 | 실제 관찰값 |
|---|---|
| 대상 | 적 챔피언, 저체력 적, 미니언, 구조물, 아군 웨이브 |
| 생존 | 자기/적 HP 비율 |
| 성장 | 레벨, 장착 아이템의 구매 가치 |
| 거리 | 적 거리, 공격·진입 사거리, 웨이브 거리 |
| 위험 | 포탑 위험, 관측한 적의 즉시 콤보 피해 비율 |
| 능력 | 이동·공격·스킬 사용 가능 여부, active skill mask |
| 전장 | 미드 아군/적 수, 포탑 파괴, 합류 anchor |
| 기억 | 마지막으로 본 적 위치·tick·나이·신뢰도 |

### 중요한 정보 경계

소스의 `selfGold`, `enemyGold` 이름은 schema 호환 때문에 유지되지만 실제 값은 현재 지갑 골드가 아니다.

```text
AI가 쓰는 값 = 관찰 가능한 인벤토리 아이템 구매가 합계
AI가 쓰지 않는 값 = 상대의 비공개 보유 골드
```

레벨 한 단계는 약 `120 gold`, 경제 차이는 `1,000 gold`에서 정규화 만점으로 근사한다.

이것은 실제 게임 경제의 완전한 진리가 아니라 Utility를 비교하기 위한 명시적 근사치다.

---

## 4. 시야와 기억

현재 AI 관찰은 다음을 확인한다.

- 같은 팀 대상은 관찰 가능하다.
- 적은 팀의 살아 있는 `VisionSourceComponent` 범위 안에 있어야 한다.
- 시야 cone이 있으면 방향과 `halfAngleCos`를 통과해야 한다.
- 은신 대상은 true sight가 없으면 관찰하지 못한다.
- 수풀·은폐 공간은 같은 concealment에 있거나 true sight가 있어야 한다.
- 마지막으로 본 적은 최대 `5초 = 150 tick` 동안 기억한다.
- last-seen confidence는 5초 동안 `1 → 0`으로 선형 감소한다.

그러나 이 구현을 “완전한 LoL Fog of War”라고 부르면 안 된다.

현재 확인한 경계는 다음과 같다.

- terrain line-of-sight 차폐가 AI 관찰 함수에 완전히 통합된 것은 아니다.
- 팀별 비밀 snapshot을 포함한 전체 정보 보안 모델의 완결 증거가 아니다.
- 일부 macro 위협 검사는 전역 world query를 사용한다.

따라서 정확한 표현은 다음이다.

> 팀·사거리·cone·은신·concealment를 반영한 관찰 필터와 5초 last-seen 기억을 구현했지만, 완전한 지형 LOS/FOW 제품 모델은 후속 범위입니다.

---

## 5. AI는 어떻게 선택하는가 — Utility

현재 공통 후보는 네 가지다.

```text
Retreat = 살아남기
Fight   = 적 챔피언과 교전하기
Farm    = 미니언을 먹기
Siege   = 구조물을 공격하기
```

각 후보는 단순 if 하나가 아니라 여러 값을 합친 점수다.

예를 들어 Fight는 대략 다음 질문을 합친다.

```text
내 HP가 충분한가?
상대보다 HP가 유리한가?
진입 사거리 안인가?
아군 웨이브가 가까운가?
아이템·레벨 가치가 유리한가?
적 포탑 안인가?
상대의 즉시 콤보를 맞으면 위험한가?
```

현재 `BuildUtilityBreakdown`은 후보마다 최대 `4개` 항을 다음 형태로 남긴다.

```text
rawValue × weight = contribution
```

그래서 “Fight 점수가 0.72였다”에서 끝나지 않고, 왜 0.72가 되었는지 추적할 수 있다.

### Utility와 hard safety는 다르다

점수 비교 전에 반드시 이겨야 하는 안전 조건이 있다.

```text
Recall 중
저체력 emergency
포탑 위험 emergency
action lock
후퇴 anchor 도착
후퇴 중 3초 stuck
```

즉 학습 정책이나 높은 Fight 점수가 나와도 emergency retreat가 앞에서 막을 수 있다.

---

## 6. 5Hz 판단인데 왜 반응이 느리지 않은가

기본 decision 설정은 다음과 같다.

```text
decisionInterval   = 0.20초 = 5Hz = 6 tick마다 큰 판단
intentHoldDuration = 0.80초
```

매 30Hz tick마다 모든 macro를 다시 계산하면 작은 변화에도 행동이 흔들리고 계산량도 늘어난다.

그래서 큰 판단은 5Hz로 제한하지만 다음 상황은 timer를 기다리지 않는다.

- 자기 HP emergency
- 적 포탑 위험
- 이동 anchor 근처에서 적 챔피언을 만난 경우
- debug forced decision

Influence Map도 `9×9` walkability layer를 매 봇 30Hz로 만들지 않고 decision cadence에만 갱신한다.

쉬운 표현은 다음이다.

> 평상시 전략 판단은 0.2초마다 하되, 죽을 위험이나 바로 앞 교전은 매 tick 끼어들 수 있게 했습니다.

---

## 7. RuleBased와 PlayerLike brain

### RuleBased

대략 다음 우선순위를 따른다.

```text
Retreat score >= 0.65 → Retreat
post-combo BA window  → AttackChampion
유효한 기존 intent  → 0.8초 동안 유지
그 외 Fight/Farm/Siege 비교
```

### PlayerLike

기본 구조는 같지만 결정을 `1.5배` 오래 유지한다.

```text
기본 hold 0.80초 × 1.5 = 1.20초
```

신규 교전도 조금의 체력 열세만으로 차단하지 않고, 자기 HP 비율이 상대보다 `0.30`을 초과해 낮은 심각 열세에서만 공통 gate로 막는다.

### Decision brain

이름만 보고 외부 AI가 연결됐다고 말하면 안 된다.

현재 `Decision` brain에는 TODO 연결점이 있고 실제 선택은 RuleBased fallback에 위임한다.

---

## 8. 상태·의도·행동을 나눈 이유

현재 authoritative `ChampionAIComponent`에는 다음이 있다.

- 상태 `8개`
- 의도 `7개`
- 행동 `8개`

상태 예시는 `LaneCombat`, `Diving`, `Retreat`, `Recalling`, `GroupMidDefense`다.

이 세 층은 같은 말이 아니다.

```text
State  = 현재 큰 상황
Intent = 지금 추구하는 목적
Action = 이번에 실제로 낼 명령
```

예를 들면 다음과 같다.

```text
State  = LaneCombat
Intent = AttackChampion
Action = CastSkill Q
```

또는 다음과 같다.

```text
State  = Retreat
Intent = Recall
Action = Recall command
```

분리하지 않으면 “후퇴 상태인데 왜 공격 명령을 냈는가” 같은 버그를 한 enum만 보고 설명하기 어렵다.

현재 `ChampionAIComponent`는 `2,988 bytes`이고, authoritative trace는 `144-byte × 16행 = 2,304 bytes` bounded ring을 포함한다.

연구용 `9×9` influence map과 `528-byte` typed trace 16행은 별도 transient component에 두어 keyframe authoritative blob에 남기지 않는다.

---

## 9. 챔피언별 profile과 combo

공통 brain이 “Fight”를 골랐다고 해서 모든 챔피언이 같은 스킬을 쓰면 안 된다.

그래서 다음을 데이터로 분리한다.

```text
ChampionAIProfile
  - 선호 사거리
  - 챔피언/미니언/구조물 탐색 범위
  - 공격성·kite bias
  - retreat/reengage HP
  - skill rules 최대 4개

ChampionAIComboPlan
  - combo step 최대 10개
  - slot, item, 사거리, HP 조건, target mode
```

런타임 definition pack은 immutable pointer를 atomic publish한다.

### 요네 사례가 보여준 본질

작성한 순서가 논리적으로 맞아도 실제 시간창 안에 모두 실행된다는 보장은 없다.

원래 순서:

```text
E-Q-W-BA-BA-BA-E2-R
```

기본 공격 속도에서는 고정 5초 E 창 안에 세 번째 BA까지 끝내기 어려웠다.

현재 2026-07-18 회귀에서 확인한 실행은 다음이다.

```text
E-Q-W-BA-BA-E2-귀환 완료-R
```

즉 콤보는 배열을 읽는 문제가 아니라 cooldown·action lock·공격 cadence·상태 전이를 함께 맞추는 시간 시스템이다.

---

## 10. Macro — 라인과 미드 합류

봇은 원래 배정된 home lane과 현재 행동할 active lane을 분리한다.

```text
home lane   = 원래 역할. 보존한다.
active lane = 일시적으로 Mid로 바뀔 수 있다.
```

2026-07-18 현재 공세 미드 합류 조건은 다음 근거를 사용한다.

- 적 미드 외곽 포탑이 파괴됨
- 미드 anchor 반경 `18` 안 적 챔피언 `2명 이상`
- 아군 수 열세
- 조건이 흔들려도 `6초` hold
- 최대 `5개` formation slot, 간격 `1.75`
- 동일 거리에서는 EntityID로 tie-break

합류 중 적 챔피언은 교전할 수 있지만 side-lane 미니언만으로 합류를 취소하지 않는다.

안전 anchor는 살아 있는 같은 lane 포탑, nexus-tier 포탑, nexus 순으로 찾는다.

다만 실제 5v5 화면에서 과집결·왕복 진동·split push 손실이 없는지는 2026-07-18 결과에서도 `CONFIRM_NEEDED`였다.

---

## 11. Influence Map은 무엇인가

현재 연구·디버그 evidence map은 다음 고정 크기다.

```text
9 × 9 = 81 cells
4 layers
source 최대 32개
```

레이어는 다음 네 개다.

| Layer | 뜻 |
|---|---|
| ThreatNow | 지금 보이는 위협 |
| ThreatBelief | last-seen에 기반한 추정 위협 |
| SupportEta | 아군 지원이 도착하는 시간 |
| EscapeCost | walkability 기반 탈출 비용 |

중요한 경계가 있다.

- 이 map은 현재 authoritative policy의 유일한 입력이 아니다.
- transient research evidence다.
- keyframe에서 복원되지 않고 restored authoritative state에서 다시 만든다.
- 30Hz 매 tick이 아니라 decision cadence에 갱신한다.

---

## 12. “왜 이 행동을 했나”를 어떻게 증명하는가

F9 decision trace 한 행은 다음을 잇는다.

```text
State / Intent / Action
Retreat / Fight / Farm / Siege score
legal / illegal candidate mask
block reason
self/enemy HP, distance, turret danger
command kind / target / sequence
executor Submitted / Accepted / Rejected / reason
shadow logits / disagreement / artifact identity
```

서버는 봇마다 authoritative `16행` ring을 유지하지만 30Hz Snapshot에는 최신 `1행`만 보낸다.

```text
16행 → 1행
상세 trace row 수 93.75% 감소
```

Client는 F9가 열린 동안 선택한 봇 하나만 다음 범위에서 local history로 쌓는다.

```text
sampling interval = 1..300 tick
history capacity  = 16..512 rows
```

이것은 “F9를 접었으니 네트워크 비용이 줄었다”가 아니라 실제 wire row 수를 줄인 최적화다.

완전한 selected-only network subscription은 아직 아니다. 최신 1행 summary는 모든 봇에 전송된다.

---

## 13. learned policy — 구현한 것과 구현하지 않은 것

### 구현한 것

고정 binary `.wbc` artifact 계약은 다음과 같다.

```text
magic             = WBCPOL1
header            = 56 bytes
features          = 67
candidates        = 4
float arrays      = mean + inverseScale + weight = 3개
total             = 56 + 67 × 4 × 3 = 860 bytes
```

runtime C++ logit은 다음이다.

```text
z[k] = sum_i ((x[k,i] - mean[i]) × invScale[i] × weight[i])
```

다음은 fail-closed 검증한다.

- 정확한 file size
- schema/trace/action version
- feature count와 feature-order hash
- candidate count와 legal mask
- policy/source revision
- finite float, subnormal 금지
- startup path와 정확한 SHA-256 쌍

### 작은 BC corpus 실측

2026-07-14 S029 measured corpus:

| 항목 | 수치 |
|---|---:|
| records | 64 |
| frozen/mirrored groups | 32 |
| Retreat/Fight/Farm/Siege | 각 16 |
| train/holdout | 48 / 16 |
| group overlap | 0 |
| Python/C++ 첫 decision logit 최대 오차 | 0 |
| train/holdout top1 | 1.0 / 1.0 |

하지만 top1 1.0은 작은 2-way bootstrap fixture에서 pipeline이 맞게 연결됐다는 증거다. 실제 LoL 실력이나 일반화 성능 증거가 아니다.

### 서버 production 상태

서버는 artifact를 읽어 기존 선택과 shadow 선택을 비교한다.

```text
RuleBased/PlayerLike final command = 그대로 실행
Learned policy                    = logit과 disagree evidence만 기록
```

즉 현재 production 승급 상태는 `SHADOW_ONLY`다.

### Debug active canary

SimLab에서는 decision마다 다음 two-pass를 수행했다.

```text
1. World/RNG/NetId/tick keyframe 저장
2. Rule system + learned proposal 계산, 첫 command 폐기
3. keyframe transactional restore
4. learned proposal를 one-shot debug action으로 주입
5. 두 번째 pass의 최종 command만 executor 실행
```

seed 42, 300 tick 결과:

| 항목 | 수치 |
|---|---:|
| transitions / evaluated | 41 / 41 |
| interventions | 41 |
| 실제 적용 | 21 |
| safety override | 20 |
| fallback | 2 |
| rejected command | 0 |
| episode return | -0.0908450484 |

이 수치는 learned policy가 production보다 우수하다는 뜻이 아니다. active 경로가 안전 gate와 executor를 통과해 연결되는지 본 Debug canary다.

학습 policy가 실행한 행동을 다시 expert label로 자동 사용하지 않고, 사람의 correction sidecar가 있는 record만 imitation dataset으로 승격한다.

---

## 14. Actor scaling 수치의 정확한 뜻

2026-07-14 S029는 실제 `CGameRoom` actor를 별도 프로세스로 `1/2/4/8개` 실행했다.

각 actor 조건:

```text
1,800 world ticks
seed 42
10 bots
Release GameRoom harness
```

| actor processes | batch sec | world-tick/s | scheduled bot-step/s | speedup | efficiency | sampled private MiB | worst p99/max ms | miss |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 1.839 | 978.793 | 9,787.933 | 1.000 | 1.000 | 22.539 | 2.028/13.921 | 0 |
| 2 | 1.886 | 1,909.204 | 19,092.038 | 1.951 | 0.975 | 44.605 | 2.035/8.007 | 0 |
| 4 | 2.097 | 3,434.162 | 34,341.616 | 3.509 | 0.877 | 88.488 | 2.007/15.643 | 0 |
| 8 | 2.399 | 6,002.369 | 60,023.689 | 6.132 | 0.767 | 176.949 | 4.971/28.011 | 0 |

정확한 해석은 다음이다.

```text
60,023.689 bot-step/s
= 6,002.369 world-tick/s × 10 bots
```

실제 AI decision 수가 아니다. 큰 판단은 기본 5Hz이므로 scheduled tick과 decision은 다르다.

더 중요한 경계:

- 이것은 GameRoom 내부 JobSystem 병렬화가 아니다.
- 같은 프로세스 안에서 여러 room을 병렬 실행한 것도 아니다.
- OS가 독립 프로세스 actor들을 여러 core에 배치한 처리량이다.
- 네트워크 IOCP와 외부 client를 포함한 production 부하가 아니다.
- 짧은 1,800-tick 결과를 54,000 tick 장기 처리량으로 그대로 외삽하면 안 된다.

따라서 면접에서는 이렇게 말한다.

> 단일 room 내부 AI를 worker로 쪼갠 수치가 아니라, 독립 GameRoom process actor farm의 수평 확장 preflight입니다. 8 actor에서 6.13배 speedup과 76.7% 효율을 확인했지만 same-process multi-room과 networked production은 별도 gate로 남겼습니다.

---

## 15. NavGrid — 길찾기의 지도

`CNavGrid`는 다음과 같다.

```text
512 × 512 cells = 262,144 cells
cell size       = 0.5 world unit
world extent    = 256 × 256
1 bit per cell  = walkable / blocked
payload         = 262,144 / 8 = 32,768 bytes = 32 KiB
```

현재 `Data/Stage1.navgrid`:

```text
file bytes = 32,788
header     = 20 bytes
bits       = 32,768 bytes
magic      = WNVG
version    = 1
SHA-256    = B2E0DCA448ABFA9425B076BEF65D0B2047BC84BCB85494385784A03ACE9127A9
```

파일 크기 `32,788 = 20 + 32,768`로 현재 포맷과 일치한다.

### 왜 bit-pack인가

셀마다 `bool` 1 byte를 쓰면 약 256 KiB다. 1 bit를 쓰면 32 KiB다.

```text
약 8배 작은 walkability payload
```

다만 실제 pathfinder 메모리는 이 32 KiB가 전부가 아니다. A* scratch와 reachability cache가 훨씬 크다.

### authored grid와 fallback

서버는 먼저 `Stage1.navgrid`를 찾고, stage gameplay bounds가 가장자리 `4` world unit padding 안에 들어오는지 검사한다.

authored grid가 없거나 거절되면 `.wmesh` surface와 gameplay seed로 fallback bake한다.

중요한 실패 정책:

```text
wmesh load 실패
또는 bake 실패
또는 seed coverage 실패
→ 모든 셀 blocked
→ fail-closed
```

“맵을 못 읽었으니 전부 walkable”로 두지 않는다. 잘못된 이동·공격 traversal을 허용하는 것보다 서버가 명시적으로 막는 편을 택했다.

구조물은 base grid에 carve하고, 현재 데이터의 `0.5` 반경으로 champion path grid와 minion lane grid를 각각 inflate한다.

---

## 16. A*는 어떻게 동작하는가

현재 pathfinder는 8방향 이동과 octile heuristic을 사용한다.

```text
가로/세로 비용 = 1
대각선 비용    = √2
h              = octile distance
```

대각선으로 벽 모서리를 뚫는 corner cutting도 막는다.

실패는 빈 vector 하나로 뭉개지 않고 `6개` 결과로 구분한다.

```text
Success
NullGrid
StartBlocked
GoalBlocked
NoRoute
BrokenPath
```

이 enum의 본질은 알고리즘 자랑이 아니라 운영 진단이다.

```text
빈 경로만 반환 → 왜 실패했는지 모름 → 무한 재요청·stuck
원인 enum 반환 → 호출자가 retry/보정/로그 정책을 다르게 선택
```

---

## 17. 길찾기 비용을 줄이는 세 장치

### 17.1 Direct bypass

시작과 목표 사이가 바로 걸어갈 수 있으면 A*를 실행하지 않는다.

```text
SegmentWalkable == true
→ [start, goal]
→ AStar::DirectBypass counter 증가
```

서버의 click 이동은 목표 셀이 walkable이고 직선이 열려 있으면 raw click 위치를 waypoint로 그대로 보존한다.

### 17.2 generation-stamped scratch

A*마다 262,144칸 배열을 전부 초기화하면 검색 범위가 작아도 항상 전체 clear 비용을 낸다.

현재는 각 셀에 “이번 검색 generation에서 만졌는가”를 표시한다.

```text
검색 시작 → generation + 1
실제로 방문한 셀만 초기화
generation overflow 때만 전체 clear
```

thread-local A* scratch의 명목 payload는 thread당 약 `3.25 MiB`다.

| 배열 | 크기 |
|---|---:|
| gScore: float × 262,144 | 1.00 MiB |
| parent: int32 × 262,144 | 1.00 MiB |
| closed: uint8 × 262,144 | 0.25 MiB |
| generation: uint32 × 262,144 | 1.00 MiB |
| 합계 | 3.25 MiB |

queue/vector capacity 같은 부가 메모리는 제외한 계산이다.

### 17.3 reachability cache

벽 안이나 다른 섬을 클릭했을 때 “내가 갈 수 있는 영역 안에서 가장 가까운 셀”을 찾는다.

로딩·prewarm 시 다음을 만든다.

```text
connected component id
nearest walkable cell
nearest component
nearest distance
```

같은 component와 radius 조건이면 runtime 최근접 보정은 맵 조회로 끝난다. 맞지 않으면 bounded BFS로 fallback한다.

cache 한 개의 명목 payload는 thread당 약 `4.5 MiB`다.

| 배열 | 크기 |
|---|---:|
| components: int32 × N | 1.0 MiB |
| nearestCell: int32×2 × N | 2.0 MiB |
| nearestComponent: int32 × N | 1.0 MiB |
| nearestDistance: uint16 × N | 0.5 MiB |
| 합계 | 4.5 MiB |

cache key는 grid pointer뿐 아니라 `cacheId`, `revision`, radius 조건까지 포함한다.

주의할 점은 `thread_local`이라는 것이다. main thread에서 prewarm했다고 모든 worker의 TLS가 미리 만들어지는 것은 아니다.

---

## 18. 서버 click이 실제 path가 되는 과정

`CWalkabilityAuthority::BuildMovePath`는 다음 정책을 쓴다.

```text
grid 없음
→ NoGrid: 높이만 안전 보정하고 raw target 사용

start 막힘
→ 반경 16 cells 안 nearest start 탐색

goal walkable + 직선 통과
→ Direct: raw target 보존

그 외
→ 최대 96 cells 안에서 같은 도달 영역의 goal 보정
→ A*
→ line-of-sight string pull
→ height sampling
→ caller waypoint 상한까지 기록
```

현재 cell size가 0.5이므로 `96 cells = 최대 48 world unit` 보정 범위다.

높이 보정은 시작 높이와 `3 world unit`보다 크게 차이나는 surface sample을 거절해 갑작스러운 다른 층 착지를 막는다.

authoritative champion 이동의 `MoveTargetComponent`는 다음 상한을 가진다.

```text
waypoint capacity = 512
component size    = 6,204 bytes
arrive radius     = 0.15
facing lock       = 6 ticks = 0.2초
```

---

## 19. path와 movement는 왜 별개인가

A*가 경로를 찾았다고 캐릭터가 실제로 이동하는 것은 아니다.

실제 tick에는 다음 문제가 생긴다.

- 다른 유닛이 길을 막는다.
- action/skill lock으로 잠시 못 움직인다.
- 반경 충돌 때문에 원래 방향이 막힌다.
- segment가 nav boundary에서 clamp된다.
- 조금씩 흔들리지만 목표에는 가까워지지 않는다.

`CMoveSystem`은 다음을 처리한다.

```text
현재 waypoint 선택
→ speed × multiplier × 1/30초로 step 계산
→ unit avoidance 방향 선택
→ nav segment clamp
→ surface height sample
→ Transform 반영
→ 목표까지 실제 진행량 기록
```

action lock 동안에는 blocked counter를 증가시키지 않는다. 정상적인 스킬 시전 시간을 stuck으로 오판하지 않기 위해서다.

---

## 20. 54,000-tick stuck 사고 — 가장 강한 war story

### 첫 번째 오판

처음에는 위치 좌표가 조금이라도 바뀌면 이동 중이라고 판단했다.

하지만 장애물 주변에서 좌우로 미세하게 떨기만 해도 좌표는 바뀐다.

```text
좌표 변화 있음
하지만 목표까지 거리는 줄지 않음
```

그래서 movement liveness 정의를 바꿨다.

```text
현재 waypoint까지 best distance 저장
→ 누적 0.05 world unit = 5cm 이상 가까워지면 progress
→ 새 path/waypoint이면 상태 reset
→ action lock 동안 blocked로 세지 않음
→ Retreat가 3초 = 90 tick 동안 진전 없으면 Recall
```

### 실패를 숨기지 않은 타임라인

| 단계 | 실패 |
|---|---|
| Release 54,000 1차 | tick 16,920, Red Yone Retreat, active path인데 60초 command inactivity |
| 180도 avoidance 추가 후 | 첫 failure 지점은 통과 |
| Release 54,000 2차 | tick 41,190, Blue Yasuo의 다른 Retreat dead-end |
| displacement counter 버전 | tick 18,210, 미세 이동은 있지만 goal progress 없음 |
| goal-distance 기준 전환 | 장기 A/B liveness gate 통과 |

### 최종 보존 실측 — 2026-07-14 S024

Release, seed 42, 10 bots, `54,000 tick = 1,800 simulation seconds = 30분`을 두 번 실행했다.

| 항목 | Run 1 | Run 2 |
|---|---:|---:|
| accelerated wall time | 106.216s | 112.543s |
| p50/p95/p99/max | 1.868/3.043/3.440/40.926ms | 1.979/3.294/3.551/22.644ms |
| deadline miss | 6/54,000 | 0/54,000 |
| command-active/inactive bots | 10/0 | 10/0 |
| max command inactivity | 538 ticks | 538 ticks |
| final command sequence sum | 47,750 | 47,750 |
| deaths/respawns | 20/20 | 20/20 |
| AI reset/mana failures | 0/0 | 0/0 |
| final-state SHA-256 | 동일 | 동일 |

여기서 `538 tick`은 movement stuck 기준 90 tick과 같은 수치가 아니다.

`max command inactivity`는 봇이 새 command를 내지 않은 가장 긴 구간이고, 기존 path·attack·recall 같은 행동을 수행하는 시간도 포함할 수 있다. acceptance gate는 `60초 = 1,800 tick`이었다.

또한 이것은 wall-clock 30분 동안 실제 client 10개가 접속한 테스트가 아니라, 30분 분량의 simulation을 빠르게 돌린 headless soak다.

---

## 21. 미니언은 왜 champion과 다른 이동을 쓰는가

챔피언은 수가 적고 클릭 의도를 정확히 지켜야 한다.

미니언은 수가 많고 같은 lane 방향으로 대량 이동한다.

모든 미니언이 매 tick A*를 새로 돌리면 낭비가 크다. 그래서 공통 흐름을 먼저 쓰고 실패할 때만 비싼 경로로 내려간다.

현재 미니언 상태는 `5개`다.

```text
Idle / LaneMove / Chase / Attack / Dead
```

정확한 실행 구조는 다음과 같다.

```text
방향 소스 선택:
  lane flow direction
  └─ 4 frame stall이면 A* + smoothed waypoint 방향으로 교체

선택한 방향을 실제 한 step으로 바꾸기:
  local steering 7방향
  └─ 전부 막히거나 이미 겹쳤으면 depenetration
```

즉 steering과 depenetration은 flow 뒤에만 한 번 실행되는 별도 경로가 아니다. flow 방향과 A* waypoint 방향 모두 같은 local step resolver를 거친다.

---

## 22. 현재 “flow field”의 정확한 정체

이름은 FlowField지만 현재 구현은 목표점까지의 integration cost를 역전파하는 전통적 Dijkstra flow field가 아니다.

각 walkable cell에 대해 다음을 미리 계산한다.

```text
가장 가까운 authored lane segment 찾기
→ segment의 진행 방향 구하기
→ lane 중심에서 멀면 center pull 0.75 섞기
→ 정규화한 Vec3 방향 저장
```

팀 `2개 × lane 3개 = 최대 6개` field다.

각 field의 direction payload는 다음과 같다.

```text
262,144 cells × Vec3 12 bytes ≈ 3 MiB
6 fields ≈ 18 MiB
```

vector capacity와 object overhead를 제외한 명목 payload다.

장점은 runtime cell lookup이 빠르다는 점이고, 단점은 정적 lane 방향장이라 동적 장애물과 crowd를 스스로 해결하지 못한다는 점이다.

그래서 stall → A* → steering → depenetration 사다리가 필요하다.

---

## 23. 미니언의 실제 상수

현재 data definition:

| 항목 | 값 |
|---|---:|
| path/lane clearance radius | 0.5 / 0.5 |
| lane path rebuild | 1.0초 |
| chase path rebuild | 0.2초 |
| target refresh distance squared | 0.1225 = 0.35² |
| waypoint arrive radius | 0.35 |
| flow progress slack squared | 0.01 = 0.1² |
| global A* path build budget | 4/tick |
| blocked frames before repath | 6 |
| flow stall before path fallback | 4 frames |
| target scan interval | 0.15초 |
| scan stagger buckets | 10 |

`pathBuildBudgetPerTick = 4`는 미니언마다 4번이 아니다. 한 GameRoom tick 전체에서 새 A* path build를 최대 4개로 제한하는 공유 budget이다.

30Hz 기준 이론 상한은 다음과 같다.

```text
4 builds/tick × 30 ticks/s = 최대 120 path builds/s
```

실제 평균 실행량을 측정한 수치는 아니고 설정상 상한이다.

### local steering

원하는 방향이 막히면 다음 `7개` 후보를 순서대로 본다.

```text
0°, +35°, -35°, +70°, -70°, +90°, -90°
```

각 후보는 다른 actor와 nav segment를 모두 통과해야 한다.

### depenetration

이미 겹쳤다면 단순히 앞으로 갈 수 있는지 보는 것만으로 빠져나오지 못한다.

주변 blocker의 penetration vector를 합쳐 밀어내되, 미니언끼리만 겹친 경우에는 역방향 성분을 제거하고 entity 기반 결정적 lateral+forward 방향을 선택한다.

soft minion separation 설정:

```text
radius scale = 0.65
weight       = 0.35
max step     = 0.18
```

정적 blocker까지 무시하는 것이 아니라 soft-minion-only 상황에만 forward-safe 보정을 적용한다.

---

## 24. Client Engine NavigationSystem의 병렬화

Engine의 범용 `CNavigationSystem`은 active agent를 먼저 main thread에서 수집한다.

```text
agent < 16 또는 JobSystem 없음
→ 직렬 ProcessAgent

agent >= 16 그리고 JobSystem 있음
→ agent당 job 1개 제출
→ counter wait
```

각 job은 자기 Entity의 `NavAgent`, `Transform`, `Velocity`만 쓴다는 계약이다.

Profiler counter:

```text
Nav::RepathCalls
Nav::PathNodes
Nav::PathEmpty
Nav::DirectFallback
```

중요한 경계:

- 이 범용 Engine path는 local/non-authoritative agent용이다.
- 네트워크로 복제되는 서버 champion의 truth를 Client가 이 시스템으로 다시 계산하면 안 된다.
- threshold 16은 현재 상수이지 Release A/B로 최적이라고 입증한 숫자는 아니다.
- agent당 작은 A*가 JobSystem dispatch 비용보다 작을 수도 있으므로 Conquest 06의 손익분기점 판단이 그대로 적용된다.

과거 2026-04-24 Client 프로파일에서는 의심했던 navigation이 건당 약 `0.003ms`였고 실제 병목은 `Minion::AnimUpdate 16ms`였다. 전체 frame은 `17.8ms → 9ms`로 개선됐다.

이 수치는 당시 Client frame 사건의 historical sample이다. 현재 서버 A* Release p50/p95를 뜻하지 않는다.

---

## 25. 현재·과거 실측·계획을 분리한다

| 주장 | 상태 | 근거 |
|---|---|---|
| Utility/brain/GameCommand/executor 구조 | 현재 코드 | read-only source audit |
| 512², 0.5, 32KiB NavGrid | 현재 코드·현재 파일 | 상수와 32,788-byte file |
| 5Hz, 0.8초 hold, 5초 memory | 현재 코드 | component/system 상수 |
| 3초 stuck Recall, 5cm progress | 현재 코드 + 과거 장기 결과 | MoveSystem/ChampionAISystem + S024 |
| 54,000-tick A/B liveness | 과거 실측 | 2026-07-14 v4 Release S024 |
| 8 actor 6,002 tick/s | 과거 실측 | 2026-07-14 process-isolated S029 |
| 64-record BC parity 0 | 과거 실측 | 2026-07-14 S029 |
| 2026-07-18 current AI behavior regression | 보존 실측 | Debug build·SimLab·harness PASS, same-seed hash `AE525C1392315007` |
| 현재 전체 AIResearch pipeline | 미완료 | correction sidecar SHA mismatch로 2 failure/6 error |
| 현재 HEAD/v5 54,000-tick soak | 미실행 | 이번 세션 제한 + 최신 변경 후 재실행 필요 |
| 실제 5v5 체감 공격성·bottom 3-wave·mid group 화면 | 미확인 | 2026-07-18 결과의 `CONFIRM_NEEDED` |

이 표가 면접 과장을 막는 가장 중요한 방어선이다.

---

## 26. 완벽하게 닫기 위한 다음 계획

이번 세션에서는 실행하지 않는다. 향후 실제 검증 순서는 다음이 안전하다.

### Stage 1 — 현재 HEAD 정합성

1. current keyframe v5 기준 SimLab same-seed/seed+1
2. AIResearch correction sidecar fixture SHA 갱신 또는 원인 분리
3. Debug/Release compile과 generated data check
4. `AiDecisionTraceV1 == 528`, `ChampionAIComponent == 2988`, `MoveTarget == 6204` ABI 확인

### Stage 2 — 기능·liveness

1. Release seed 42 1,800-tick 빠른 gate
2. 10-bot 54,000-tick A/B
3. command-active 10/10, inactive 0
4. movement stuck reason과 90-tick Recall count 기록
5. death/respawn, mana, target/combo reset
6. replay/world/final-state hash A/B 일치

### Stage 3 — 실제 5v5 장면

1. normal F5 roster를 숨기지 않고 replay capture
2. bottom 3-wave 장기 군집
3. enemy mid outer 파괴 후 side-lane 합류
4. 과집결·왕복 진동·split push 포기 확인
5. 요네 E2-R과 safety return 시각 확인

### Stage 4 — 성능 손익

필수 scope/counter:

```text
ChampionAI::PerceptionUs
ChampionAI::UtilityUs
ChampionAI::InfluenceUs
ChampionAI::CommandUs
Nav::RepathCalls / AStar::Nodes / DirectBypass
Minion::FlowHit / FlowFallback / PathBuild / Depenetration
GameRoom tick p50/p95/p99/max
```

판정 질문:

```text
AI 전체가 33.333ms tick budget의 몇 %인가?
5Hz throttle이 실제로 30Hz 대비 얼마나 줄였는가?
flow hit가 A*를 몇 건 줄였는가?
path budget 4가 backlog나 liveness를 만들지 않는가?
```

### Stage 5 — 병렬화 선택

1. 먼저 process actor scaling과 same-process multi-room을 분리 측정
2. room 단위 독립성이 확보되면 room-level 병렬이 우선
3. 단일 room 내부는 Perception snapshot/Decision/Apply 2-pass 후보만 검토
4. 작은 agent당 job은 dispatch 고정비와 비교
5. authoritative write는 deterministic merge 단계에만 적용

AI가 많다는 이유만으로 agent당 job을 만드는 것이 아니라, Release p95 workload가 손익분기점을 넘을 때만 채택한다.

### Stage 6 — learned policy promotion

1. 최소 10,000 Accepted decisions와 100+ frozen groups
2. lane/teamfight conflict scenario
3. multi-seed 5v5 holdout
4. shadow disagreement·safety override·rejection 분석
5. deterministic canary
6. 명시적 promotion manifest와 rollback

현재 64 records를 production 승급 근거로 사용하지 않는다.

---

## 27. 추천 이력서 문구

### 27.1 서버 권위 AI

> LoL 봇을 world state를 직접 수정하지 않는 `GameCommand` 생산자로 설계하고, Perception→4-way Utility→RuleBased/PlayerLike brain→챔피언별 최대 10-step combo→authoritative executor 경로를 구축했습니다. 5Hz 전략 판단에 저체력·포탑 위험의 30Hz emergency interrupt를 결합하고, F9에서 점수·legal mask·block reason·command sequence·executor 결과를 연결했습니다.

### 27.2 liveness 문제 해결

> 10-bot 54,000-tick soak에서 tick 16,920·41,190·18,210의 후퇴 dead-end를 재현하고, 좌표 변화가 아닌 waypoint까지 `5cm` 누적 진전을 liveness 기준으로 재정의했습니다. `3초(90 tick)` 무진전 시 기존 Recall 안전 전이로 복구해 최종 Release A/B에서 command-active `10/10`, inactive `0`, 사망/부활 `20/20`, AI reset·mana 실패 `0`을 검증했습니다.

### 27.3 navigation

> `512×512`, `0.5-unit`, `32KiB` bit-packed NavGrid와 8방향 octile A*를 구현하고, direct bypass·generation-stamped thread-local scratch·connected-component/nearest reachability cache·총 6개 결과 enum(`Success` 1개+실패 원인 5개)으로 경로 생성 비용과 silent failure를 제어했습니다. 서버 미니언은 flow가 stall하면 A* 방향으로 전환하고, 두 방향 모두 7방향 steering과 depenetration을 거치도록 구성했으며 tick당 path build를 `4개`로 제한했습니다.

### 27.4 actor scaling과 ML 경계

> 실제 10-bot GameRoom을 process-isolated `1/2/4/8 actor`로 확장해 8 actor에서 `6,002.369 world-tick/s`, speedup `6.132×`, parallel efficiency `76.655%`, miss `0`을 측정했습니다. 67-feature/4-candidate BC artifact는 64-record bootstrap에서 Python/C++ logit parity `0`을 검증했지만 실력 증거가 아니므로 `SHADOW_ONLY`로 유지했습니다.

### 27.5 한 문장 압축형

> 서버 권위 LoL 봇을 관찰·Utility·GameCommand·executor·A*·진행 감시로 연결하고, 54,000-tick A/B에서 10/10 liveness와 3초 stuck 복구를 검증했으며, 8개 독립 GameRoom actor에서 6,002 tick/s·76.7% 효율을 측정하되 작은 BC 정책은 shadow-only로 제한했습니다.

---

## 28. 쓰지 말아야 할 표현

### 금지 1

> MCTS와 BT로 현재 LoL 서버 봇을 완성했습니다.

정정:

> 현재 authoritative 봇은 Utility + RuleBased/PlayerLike + 챔피언별 profile/combo이며 MCTS/BT는 별도 Engine 기반입니다.

### 금지 2

> JobSystem으로 서버 AI를 8 actor 병렬화해 6,002 tick/s를 냈습니다.

정정:

> 8개의 독립 process actor를 병렬 실행한 수치이며 단일 GameRoom 내부 JobSystem 수치가 아닙니다.

### 금지 3

> AI를 강화학습으로 학습해 실전 성능 100%를 달성했습니다.

정정:

> 64-record masked behavior cloning bootstrap의 offline top1 1.0과 parity를 검증했으며 RL과 production promotion은 하지 않았습니다.

### 금지 4

> 완전한 Fog of War를 구현했습니다.

정정:

> 팀·사거리·cone·은신·concealment 관찰 필터와 5초 last-seen을 구현했으며 완전한 terrain LOS/FOW는 남았습니다.

### 금지 5

> 30분 동안 실제 10명이 접속해 플레이했습니다.

정정:

> 30분 분량의 simulation-time을 headless GameRoom에서 54,000 tick으로 가속 실행했습니다.

### 금지 6

> Flow field로 최단 경로를 계산했습니다.

정정:

> 현재 미니언 field는 authored lane의 최근접 segment 방향과 center pull을 cell마다 미리 저장한 정적 direction field입니다.

---

## 29. 면접 답변

### Q1. 봇 AI 구조를 설명해 주세요.

> 봇은 Perception에서 관찰 가능한 HP·아이템 구매 가치·거리·포탑 위험·웨이브를 모으고, Retreat/Fight/Farm/Siege 네 Utility를 비교합니다. RuleBased 또는 PlayerLike brain이 intent를 고른 뒤 챔피언별 profile과 최대 10-step combo가 Move·Attack·Skill 같은 GameCommand로 구체화합니다. 봇은 HP나 위치를 직접 쓰지 않고 플레이어와 같은 authoritative executor를 통과합니다.

### Q2. 왜 30Hz가 아니라 5Hz로 판단하나요?

> 전략 판단을 매 tick 다시 하면 계산량과 행동 진동이 커집니다. 그래서 기본 decision은 0.2초, 즉 5Hz로 제한하고 intent는 기본 0.8초 유지합니다. 대신 저체력·포탑 위험·근접 교전은 30Hz tick에서 timer를 무시하고 interrupt해 안전성과 반응성을 확보했습니다.

### Q3. Utility AI의 장점은 무엇인가요?

> 후보를 점수로 비교하므로 HP·경제·거리·포탑 위험 같은 이유를 같은 틀에서 설명할 수 있습니다. Winters에서는 후보마다 raw×weight contribution을 최대 4개 남기고 legal mask와 hard block도 기록해, “Fight 0.72”뿐 아니라 왜 그 점수가 나왔고 executor가 받아들였는지까지 추적합니다.

### Q4. 길찾기와 이동의 차이는 무엇인가요?

> 길찾기는 waypoint 목록을 만드는 계획이고, 이동은 그 waypoint를 따라 매 tick 실제 Transform을 바꾸는 실행입니다. A*가 성공해도 유닛 회피로 제자리에서 떨 수 있기 때문에, Winters는 waypoint까지 5cm 누적 진전을 별도로 측정하고 후퇴가 3초 막히면 Recall로 복구합니다.

### Q5. 가장 어려웠던 AI 버그는 무엇인가요?

> 54,000-tick soak에서 tick 16,920과 41,190에 후퇴 봇이 active path를 가진 채 영구 정지했습니다. 180도 회피만 추가하니 또 다른 위치에서 실패했고, 좌표 변화 counter도 tick 18,210에서 미세 진동을 progress로 오판했습니다. 그래서 현재 waypoint까지의 best distance가 5cm 이상 줄어야 진전으로 인정하고 3초 무진전 Retreat만 Recall로 넘겼습니다. 최종 A/B는 10/10 command-active, death/respawn 20/20, reset/mana failure 0이었습니다.

### Q6. A* 최적화는 무엇을 했나요?

> 직선이면 A*를 건너뛰고, 검색 배열은 thread-local generation stamp로 방문한 셀만 초기화합니다. 벽 클릭 보정은 connected component와 nearest map을 precompute해 같은 component면 조회로 해결합니다. 실패도 NullGrid·StartBlocked·GoalBlocked·NoRoute·BrokenPath로 나눠 silent empty path를 없앴습니다.

### Q7. 미니언은 왜 A*만 쓰지 않나요?

> 수십 개가 같은 lane으로 가므로 매 tick 개별 A*는 중복 계산입니다. 그래서 최대 6개의 정적 lane direction field를 먼저 보고 4 frame 진전이 없으면 A* waypoint 방향으로 전환합니다. 어느 방향이든 0/±35/±70/±90도 local steering과, 이미 겹쳤을 때의 depenetration을 거칩니다. 새 path build는 room 전체 tick당 4개로 제한합니다.

### Q8. AI 병렬화 수치를 설명해 주세요.

> 8 actor에서 6,002 world-tick/s와 76.7% 효율을 측정했지만, 이것은 단일 room 안에서 AI job을 분할한 결과가 아닙니다. 각각 10봇·1,800 tick인 독립 GameRoom을 8개 process로 띄운 수평 확장 preflight입니다. same-process multi-room과 networked production은 아직 별도 gate입니다.

### Q9. 학습 AI를 production에 썼나요?

> 아닙니다. 67-feature, 4-candidate masked BC artifact와 C++ runtime scorer를 만들고 64-record bootstrap에서 Python/C++ logit parity 0을 확인했지만, corpus가 너무 작아 일반화 성능 증거가 아닙니다. 서버에서는 shadow-only로 기존 선택과 비교하고, active 실행은 checkpoint restore를 쓰는 Debug SimLab canary에 한정했습니다.

### Q10. 다시 만든다면 무엇을 바꾸겠나요?

> 먼저 current v5에서 54,000-tick A/B와 실제 5v5 replay를 다시 닫겠습니다. 성능은 Perception·Utility·Influence·A*·flow fallback을 분리 계측하고, 병렬화는 agent당 작은 job보다 room 단위 독립성을 우선 검토하겠습니다. learned policy는 최소 10,000 Accepted decisions와 multi-seed 5v5 holdout 전에는 승급하지 않겠습니다.

---

## 30. 압박 꼬리질문

### “5cm와 3초는 최적값인가요?”

> 최적값이라고 주장하지 않습니다. 5cm는 미세 진동을 progress로 오판한 실패에서 도출한 현재 liveness threshold이고, 3초는 Retreat 상태에서 기존 Recall로 넘어가는 안전 상한입니다. 현재 장기 A/B에서 작동했지만 map·속도·crowd가 바뀌면 sensitivity A/B가 필요합니다.

### “54,000 tick A/B가 현재 코드에서도 통과하나요?”

> 보존된 강한 증거는 2026-07-14 v4 결과입니다. 현재 keyframe은 v5이고 7월 18일 AI 변경 뒤 Debug build·SimLab·harness는 통과했지만 current HEAD 54,000-tick A/B는 이번 read-only 세션에서 실행하지 않았습니다.

### “왜 AI main loop는 sorted iterator가 아닌 ForEach인가요?”

> 현재 champion AI loop는 component store의 `ForEach`를 사용하고, 같은 deterministic lifecycle에서 보존 hash를 검증해 왔습니다. 반면 minion loop는 명시적 EntityID 정렬을 사용합니다. 더 강한 구조적 보장을 원하면 champion AI도 sorted iteration으로 통일하고 current v5 hash gate를 다시 닫는 것이 개선점입니다.

### “thread_local cache면 worker가 많을수록 메모리가 커지지 않나요?”

> 맞습니다. A* scratch가 명목 3.25MiB/thread, reachability cache가 grid/radius 조합당 약 4.5MiB/thread입니다. bit-packed grid 자체는 32KiB지만 worker별 TLS가 실제 메모리 비용입니다. 그래서 worker count와 cache 조합을 포함한 private memory 측정이 필요합니다.

### “flow field 18MiB가 너무 크지 않나요?”

> 최대 6개 × 약 3MiB의 direction payload라 작지는 않습니다. 대신 대량 미니언의 runtime lane 방향을 O(1) cell lookup으로 바꿉니다. 현재는 실제 flow hit율과 A* 절감량 A/B가 없으므로, 메모리 대비 이득을 완전히 입증했다고 말하지 않습니다.

---

## 31. 본인 말하기 체크

아래 질문에 문서를 보지 않고 답하면 이 도메인은 `MASTERED`로 올릴 수 있다.

- [ ] AI, Navigation, Movement의 차이를 20초 안에 설명한다.
- [ ] 봇이 직접 HP/Transform을 수정하지 않는 이유를 설명한다.
- [ ] 5Hz decision과 30Hz emergency interrupt를 설명한다.
- [ ] Retreat/Fight/Farm/Siege 네 후보를 말한다.
- [ ] RuleBased와 PlayerLike의 차이 `1.5×`, `0.30 HP`를 말한다.
- [ ] NavGrid `512²`, `0.5`, `32KiB`를 계산한다.
- [ ] Stage1.navgrid `32,788 bytes = 20 + 32,768`을 설명한다.
- [ ] direct bypass, generation stamp, reachability cache를 설명한다.
- [ ] path와 movement가 왜 별도인지 설명한다.
- [ ] stuck 실패 tick `16,920 / 41,190 / 18,210`의 의미를 설명한다.
- [ ] `5cm`, `3초=90 tick`, 최종 `10/10`을 말한다.
- [ ] 미니언의 flow→stall 시 A* 방향 전환과 공통 7-angle/depenetration을 말한다.
- [ ] path build `4/tick`이 room 전체 상한임을 설명한다.
- [ ] 8 actor `6,002 tick/s`, `76.7%`가 process scaling임을 설명한다.
- [ ] 64-record top1 1.0이 실력 증거가 아닌 이유를 설명한다.
- [ ] 현재 v5 54,000-tick 재검증이 남았음을 숨기지 않는다.

---

## 32. 근거 지도

### 현재 코드

- `Server/Private/Game/GameRoomTick.cpp`
- `Server/Private/Game/GameRoomChampionAI.cpp`
- `Server/Private/Game/ServerAICommandProducer.cpp`
- `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`
- `Shared/GameSim/Systems/ChampionAI/ChampionAIBrain.cpp`
- `Shared/GameSim/Systems/ChampionAI/ChampionAIValuation.cpp`
- `Shared/GameSim/Systems/ChampionAI/ChampionAIPolicy.cpp`
- `Shared/GameSim/Components/ChampionAIComponent.h`
- `Shared/GameSim/Components/MoveTargetComponent.h`
- `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- `Engine/Public/Manager/Navigation/NavGrid.h`
- `Engine/Private/Manager/Navigation/NavGrid.cpp`
- `Engine/Public/Manager/Navigation/Pathfinder.h`
- `Engine/Private/Manager/Navigation/Pathfinder.cpp`
- `Engine/Private/ECS/Systems/NavigationSystem.cpp`
- `Server/Private/Game/WalkabilityAuthority.cpp`
- `Server/Private/Game/GameRoomNav.cpp`
- `Server/Private/Game/ServerMinionFlowField.cpp`
- `Server/Private/Game/GameRoomUnitAI.cpp`
- `Data/LoL/ServerPrivate/Gameplay/SpawnObjectGameplayDefs.json`

### 보존 실측

- `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md`
- `.md/build/2026-07-14_S029_AI_ACTOR_SCALING_PREFLIGHT_REPORT.md`
- `.md/build/2026-07-13_S021_AI_CHRONO_DECISION_TRACE_REPORT.md`
- `.md/build/2026-07-13_S022_PYTORCH_BC_SHADOW_POLICY_REPORT.md`
- `.md/build/2026-07-14_S025_ACTIVE_POLICY_DAGGER_CANARY_REPORT.md`
- `.md/plan/2026-07-18_CHAMPION_AI_AGGRESSION_MID_GROUP_YONE_COMBO_MINION_STUCK_RESULT.md`

---

## 33. 마지막 암기 카드

```text
AI       = 무엇을 할지
Nav      = 어디로 갈지
Move     = 이번 tick에 실제로 얼마나 갈지

30Hz GameSim
5Hz macro decision
0.8s intent hold
5s last-seen
4 utility candidates

512×512
0.5 unit
32KiB grid
6 path result kinds
Direct + A* + reachability cache

5cm goal progress
3s / 90-tick Retreat stuck → Recall
54,000-tick A/B
10/10 active
20/20 death/respawn

Minion:
Flow → stall 시 A* 방향 전환
두 방향 모두 7-angle steering → depenetration
path build budget 4/tick

Actor scaling:
8 processes
6,002.369 world-tick/s
6.132× speedup
76.655% efficiency
miss 0

ML:
67 features
4 candidates
64 records
860-byte WBC
Python/C++ parity 0
SHADOW_ONLY
```
