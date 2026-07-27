Session - 자료구조·알고리즘의 본질을 Winters 13개 도메인으로 재유도하는 학습 포털 구현 결과

좌표: 이해→환전 · 축: CS 기본기 × Winters 실코드 × 면접 발화

관련 계획: `.md/plan/2026-07-23_DATA_STRUCTURE_ALGORITHM_ESSENCE_WINTERS_DOMAIN_PORTAL_PLAN.md`

# 1. 결과

`PASS`

기존 자료구조·알고리즘 실물 카드의 사례 12개를 보존하면서, Winters 핵심 13개 도메인을 한 재생성 규칙으로 읽는 단일 HTML 학습 포털로 확장했다.

마스터 식:

```text
문제
→ 미리 심은 지식
→ 지켜야 할 불변식
→ 생략·재사용할 일
→ 옮겨간 비용
→ 캐시·CPU·GPU·네트워크의 물리적 결과
→ 측정과 반례
```

사용자의 방향은 맞다고 판정하되 다음 세 경계를 추가했다.

- 조회 이득은 정보량 하나가 아니라 갱신·메모리·지역성 유지 비용과 함께 판단한다.
- “안 보는 법”은 강력한 최적화 휴리스틱이지만 모든 알고리즘의 문자 그대로의 정의는 아니다.
- 이름 연결은 코드 독해의 시작이며 writer/reader·조건·부작용·소유권·실패 경로로 검증해야 한다.

# 2. 구현 내용

## 2.1 Winters 13개 핵심 도메인

아래 13개를 native `details` 카드로 추가했다.

1. Frame · Tick · Game Loop
2. Performance Numbers
3. Engine Architecture · Boundary
4. ECS · EntityHandle
5. Lifetime · Ownership · Memory
6. JobSystem · Scheduler
7. Renderer · RHI · GPU
8. Resource · Asset Pipeline
9. UI · Tools · Editor
10. Server Authority · GameSim
11. Network · Replication
12. Determinism · Replay
13. AI · Navigation · Movement

모든 카드는 `쉬운 비유 / 미리 아는 것 / 안 하는 일 / 이동한 비용 / 불변식 / 물리적 결과 / 실코드 / 깨지는 조건 / 면접 한 문장` 9개 항목을 가진다. 카드에 적은 canonical repo-relative path 40개는 모두 현재 workspace에 존재한다.

## 2.2 C1~C8

C1 기준계부터 C8 검증 가능성까지를 별도 대형 본문으로 반복하지 않고, 각 문제를 열 때 던지는 compact lens table과 도메인 tag로 연결했다.

## 2.3 봇 의사결정 구조

처음의 단순 모델을 실제 코드 순서로 교정했다.

```text
Dead guard
→ Perception
→ per-tick Utility evidence
→ Active Recall
→ 0.20초 cadence / same-tick interrupt gate
→ ActionLock·Yone·Retreat recovery
→ Emergency
→ Debug·Kalista contract·Item·Team ping
→ state dispatch
→ LaneCombat의 stored scores→BrainInput→Brain
→ GameCommand
→ authoritative executor
```

핵심 경계:

- `CWorld/TickContext/GameRoom`이 truth를 구성하며 `GameState`라는 단일 만능 구조체가 있는 구조가 아니다.
- `Behavior`도 단일 구조체가 아니라 Component 장기 상태, Perception, State·Intent·Action, LaneCombat Brain의 조합이다.
- `ChampionAIPerception` 46개 필드, `ChampionAIBrainInput` 8개 필드, State 8개, Intent 7개, Action 8개를 현재 source와 대조해 모두 나열했다.
- `selfGold/enemyGold`는 wallet gold가 아니라 관찰 가능한 inventory purchase value다.
- UtilityScores는 cadence gate 전에 매 tick evidence로 갱신된다.
- Brain은 stateless이며 상태는 `ChampionAIComponent`가 소유한다.
- Decision brain은 현재 RuleBased fallback이다.
- Recall은 단순 utility argmax 후보가 아니라 active recall 유지와 Retreat 도착·90-tick 무진전 복구 경로다.

## 2.4 읽기와 출력

- 화면 최대 폭과 글자 크기를 확대했다.
- 900px 이하에서 axes·cards·field grid·practice를 1열로 바꾼다.
- native summary에 keyboard focus 표시를 제공한다.
- 인쇄할 때 닫힌 `details` 본문도 강제로 출력한다.
- 새 JavaScript·외부 폰트·외부 asset·프레임워크는 추가하지 않았다.

# 3. 독립 비평

독립 비평을 반복해 최종 `P0 0 / P1 0 / accepted·held P0·P1 0`으로 통과했다.

주요 교정:

- Brain을 전체 AI의 선형 단계로 그린 오류를 다중 우회 경로로 수정.
- “30Hz 사실 갱신”을 per-tick 전술 사실/Utility와 0.20초 macro snapshot/influence로 분리.
- Dead guard와 Utility cadence의 실제 실행 순서 수정.
- 13개 도메인별 canonical path·면접 문장·수치 경계를 고정.
- D7 최종 암기 문장의 `속도=지식량` 과잉 일반화를 유지 비용 포함 문장으로 교체.
- D4의 고정 cache latency와 “prefetch=순차 only” 표현을 CPU 의존 범위와 stride 경계로 교정.

# 4. 검증

| 검증 | 결과 |
|---|---|
| 파일 구조 | 75,291 bytes, duplicate ID 0, 내부 링크 미해결 0 |
| 태그 균형 | details 13/13, summary 13/13, table 9/9, div 205/205, dl 13/13, dt 91/91, dd 91/91 |
| 13도메인 계약 | 카드 13개, 각 9항목, 누락 0 |
| AI 선언 대조 | Perception 46/46, BrainInput 8/8, State 8/8, Intent 7/7, Action 8/8 |
| 실코드 앵커 | canonical path 40개, missing 0 |
| 계획 일치 | §2.2 intended HTML block 10개, 적용 누락 0 |
| 수치 경계 | Update·synthetic throughput·Scheduler scope·replay v1·geometry-only·WFX audit date·accelerated run·padding drift·liveness 경계 존재 |
| 반응형·접근성·인쇄 | 900px media, `focus-visible`, closed details print 노출 규칙 존재 |
| placeholder | TODO/CONFIRM_NEEDED/PLACEHOLDER 0 |
| whitespace | trailing whitespace 0 |

HTML은 문서형 로컬 산출물이므로 C++ Client/Server build는 실행하지 않았다. 사용자가 브라우저 시각 테스트나 캡처를 요청하지 않아 브라우저 기반 visual QA는 범위에 포함하지 않았고, DOM·콘텐츠·반응형·인쇄 계약을 정적으로 검증했다.

# 5. 산출물과 범위

- 학습 포털: `.md/interview/cards/11_자료구조_알고리즘_본질_Winters실물.html`
- 계획: `.md/plan/2026-07-23_DATA_STRUCTURE_ALGORITHM_ESSENCE_WINTERS_DOMAIN_PORTAL_PLAN.md`
- 결과: `.md/plan/2026-07-23_DATA_STRUCTURE_ALGORITHM_ESSENCE_WINTERS_DOMAIN_PORTAL_RESULT.md`

기존 작업 트리의 다른 변경은 수정하지 않았다. 위 세 파일은 현재 untracked 상태이며 stage/commit하지 않았다.

