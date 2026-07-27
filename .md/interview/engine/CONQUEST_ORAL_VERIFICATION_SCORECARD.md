# Winters Engine 구두 검증 스코어카드

> 목적: 13개 도메인을 “읽어서 아는 상태”에서 “자료 없이 30~90초 동안 구조·수치·경계를 설명할 수 있는 상태”로 승격한다.
>
> 기준일: 2026-07-19  
> 근거 문서: `CONQUEST_01`~`CONQUEST_13`, `CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`  
> 답변 후 교정: `CONQUEST_ORAL_VERIFICATION_ANSWER_KEY.md`의 해당 문항만 확인  
> 현재 상태: 문서·근거 정리는 완료, 본인 구두 답변은 미검증

---

## 1. 진행 규칙

한 번에 한 질문만 답한다. 답변은 자료를 보지 않고 한국어 `3~6문장`, 약 `30~90초`를 목표로 한다.

각 답변은 4점 만점이다.

| 점수 | 판정 기준 |
|---:|---|
| 1 | 쉬운 말로 본질을 먼저 정의했다. |
| 1 | Winters의 실제 데이터 흐름이나 소유권을 설명했다. |
| 1 | 정확한 수치·코드 구조·실패 사례 중 하나를 제시했다. |
| 1 | 과거 실측·현재 코드·미완성 범위의 경계를 스스로 말했다. |

도메인 통과 기준:

- A/B 두 질문 합계 `7/8` 이상
- 숫자를 보지 않고 최소 1개 정확히 회상
- 압박 꼬리질문에서 과장 금지선을 먼저 말함
- `4/8` 이하는 설명을 다시 읽고 재시험
- `5~6/8`은 약한 항목만 보충해 재시험

상태 값:

```text
PENDING  = 아직 답하지 않음
RETRY    = 보충 후 다시 답해야 함
PASSED   = 7/8 이상 + 경계 답변 통과
MASTERED = 며칠 뒤 무자료 재시험도 통과
```

---

## 2. 전체 진척표

| # | 도메인 | A | B | 합계 | 압박 | 상태 | 보충할 한 가지 |
|---:|---|---:|---:|---:|---:|---|---|
| 01 | Frame · Tick · Game Loop | - | - | -/8 | - | `PENDING` | - |
| 02 | 성능 숫자 읽기 | - | - | -/8 | - | `PENDING` | - |
| 03 | Engine 계층 경계 | - | - | -/8 | - | `PENDING` | - |
| 04 | ECS · EntityHandle | - | - | -/8 | - | `PENDING` | - |
| 05 | 수명 · 소유권 · 메모리 | - | - | -/8 | - | `PENDING` | - |
| 06 | JobSystem · Scheduler | - | - | -/8 | - | `PENDING` | - |
| 07 | Renderer · RHI · GPU | - | - | -/8 | - | `PENDING` | - |
| 08 | Resource · Asset | - | - | -/8 | - | `PENDING` | - |
| 09 | UI · Tool · Editor | - | - | -/8 | - | `PENDING` | - |
| 10 | Server Authority · GameSim | - | - | -/8 | - | `PENDING` | - |
| 11 | Network · Replication | - | - | -/8 | - | `PENDING` | - |
| 12 | Determinism · Replay | - | - | -/8 | - | `PENDING` | - |
| 13 | AI · Navigation · Movement | - | - | -/8 | - | `PENDING` | - |

---

## 3. 도메인별 A/B 질문

### 01. Frame · Tick · Game Loop

**A.** Frame과 Tick은 무엇이 다르고, Winters Server의 30Hz는 왜 `33.333ms` 예산인가?

**B.** Client `CEngineApp::Run()`과 Server `CGameRoom::Tick()`이 각각 어떤 순서로 진행되며, 두 루프를 분리해야 하는 이유는 무엇인가?

숫자 anchor: `30Hz`, `33.333ms`, S024 p99 `3.440/3.551ms`.

### 02. 성능 숫자를 읽는 법

**A.** median·p95·p99·max는 각각 무엇을 보여 주며, 평균 하나만 보면 왜 위험한가?

**B.** Lazy Pose의 `0.723→0.177/0.172ms`, `-75.5/-76.2%`와 실행 간 `±18%`를 어떻게 해석해야 하는가?

경계 anchor: Lazy Pose 구간 개선이지 전체 Frame/FPS 개선율이 아니다.

### 03. Engine 구조 · 계층 경계

**A.** Winters의 Engine·Shared/GameSim·Client·Server·Tool 계층을 “누가 truth를 소유하는가” 기준으로 설명하라.

**B.** 의존성 경계를 문서가 아니라 빌드에서 어떻게 강제하며, 현재 정적 감사의 `283/173/0`은 무엇인가?

경계 anchor: Engine 283 source-scope, Client/Public 173, 금지 include 0. 파일 총량이나 전체 저장소 수치가 아니다.

### 04. ECS · EntityHandle

**A.** sparse/dense/data 구조가 Component 조회·순회·삭제를 어떻게 처리하는가?

**B.** index만 있는 Entity ID의 문제와 generation handle의 해결 방법을 S018 projectile 사례로 설명하라.

경계 anchor: O(1) 구조와 stale rejection을 검증했지 ECS 전환 성능 %는 측정하지 않았다.

### 05. 객체 수명 · 소유권 · 메모리

**A.** `unique_ptr/shared_ptr/raw pointer/generation handle`을 어떤 수명에 나눠 사용했는가?

**B.** Engine 종료 순서와 가짜 async 문제에서 “producer를 먼저 닫고 consumer를 나중에 파괴한다”는 원칙을 설명하라.

숫자 anchor: S024 private growth `2.902/2.594MiB`, post-stop handle delta `9/9`.

### 06. JobSystem · Scheduler

**A.** Job 제출부터 worker 실행·work stealing·counter wait까지의 흐름을 쉽게 설명하라.

**B.** 합성 throughput `439,389→550,902 jobs/s(+25.4%)`가 있는데도 실제 LoL Frame speedup을 주장하지 않는 이유와 Server의 현재 연결 상태를 설명하라.

경계 anchor: persistent worker, Scheduler median `0.0675ms`, p95 `0.1006ms`, Server GameRoom workload는 아직 serial.

### 07. Renderer · RHI · GPU

**A.** Renderer·RHI·DX11/DX12 backend는 각각 무엇을 책임지는가?

**B.** 현재 DX12가 어디까지 구현됐고 왜 production parity라고 말할 수 없는가? Lazy Pose와 GPU/CPU 수치를 함께 설명하라.

숫자 anchor: CPU `1.686ms`, GPU `0.781ms`, draw `488`, profiler overhead `0.020ms`의 보존 표본.

### 08. Resource · Asset Pipeline

**A.** FBX가 `.wmesh/.wskel/.wanim/.wmat`를 거쳐 화면에 나오기까지 cook→validate→load→upload 흐름을 설명하라.

**B.** `48.1배`와 `3.15배`는 각각 무엇을 무엇으로 나눈 값이며, 왜 모델 전체 48배라고 말하면 안 되는가?

숫자 anchor: source FBX `60,002,668B`, geometry `1,248,418B`, skeleton+material+68 anim `19,058,750B`, texture 제외.

### 09. UI · Tool · Editor

**A.** Runtime UI·Tool·Editor의 차이를 데이터 소유권과 저장 권한으로 설명하라.

**B.** 현재 UI가 왜 완전한 RHI-neutral 구조가 아니며, WFX와 두 Editor의 구현·미완성 경계를 설명하라.

숫자 anchor: static atlas `6 textures/276 sprites`; production WFX 보존 기준 `2026-07-12, 13 champions/112 cues/452 emitters`; current inventory `143 JSON/508 emitters`는 existence·parse 감사.

### 10. Server Authority · GameSim

**A.** Player와 Bot이 Q를 선택한 순간부터 피해가 확정되고 Client FX가 재생될 때까지의 흐름을 설명하라.

**B.** 30Hz GameRoom의 S024 수치와 현재 Server 병렬화 판단을 설명하고, 어떤 작업부터 병렬 후보로 삼을지 말하라.

숫자 anchor: p99 `3.440/3.551ms`, Tick 예산 약 `10.7%` 사용, headroom 약 `89%`; historical v4 accelerated headless.

### 11. Network · Replication

**A.** TCP/UDP, Snapshot/Event, ReliableOrdered/UnreliableSequenced를 각각 구분하라.

**B.** 현재 full Snapshot의 구조와 과거 p95 `19,808B/18 datagrams`를 바탕으로 worker보다 payload diet가 먼저인 이유를 설명하라.

현재 anchor: `EntitySnapshot 128 fields`, `deltaBaseTick=0`, per-recipient Build, TCP 기본, UDP v3 vertical slice.

### 12. Determinism · Replay

**A.** 같은 seed만으로 결정론이 되지 않는 이유와 fixed tick·RNG state·정렬 순회의 역할을 설명하라.

**B.** Replay hash는 같지만 World hash가 달랐던 padding 사건을 발견→범위 축소→수정→재검증 순으로 설명하라.

숫자 anchor: 초기 `393B`, 잔여 `26B`, historical v4 `54,000 Tick×2`, Replay `143,018 records`, current Keyframe v5.

### 13. AI · Navigation · Movement

**A.** AI·Navigation·Movement를 구분하고 Bot의 Retreat 판단이 GameCommand와 실제 이동이 되는 흐름을 설명하라.

**B.** Tick `16,920/41,190/18,210` stuck을 왜 단순 좌표 변화로 해결하지 못했고 `5cm/3초=90 Tick` 기준으로 어떻게 닫았는가?

경계 anchor: historical v4 10/10 active; 8 actor `6,002.369 tick/s`는 독립 process scale-out; 64-record BC는 shadow-only.

---

## 4. 권장 시험 순서

면접 서사를 먼저 만드는 1차 순서:

```text
01 Frame/Tick
→ 06 JobSystem
→ 10 Server Authority
→ 11 Network
→ 12 Determinism
→ 13 AI/Nav/Move
```

엔진 기반을 확인하는 2차 순서:

```text
03 Architecture
→ 04 ECS
→ 05 Lifetime
→ 07 Renderer
→ 08 Asset
→ 09 UI/Tool/Editor
→ 02 Performance numbers 종합
```

첫 여섯 도메인이 중요한 이유는 Winters의 가장 강한 서사를 한 줄로 연결하기 때문이다.

```text
고정 Tick의 Server Truth
→ Job 병렬화 손익 판단
→ Command 기반 권위 실행
→ Snapshot/Event 복제
→ Replay/Keyframe 결정론
→ Bot과 Movement liveness
```

---

## 5. 압박 질문 공통 규칙

압박 질문에는 방어부터 하지 않는다. 다음 순서로 답한다.

```text
1. 맞는 지적 인정
2. 실제 측정·코드 범위 제시
3. 현재 결론 설명
4. 다음 검증 gate 제시
```

예시:

> 맞습니다. Scheduler의 개별 queue·atomic 비용을 각각 microbenchmark한 것은 아닙니다. 실제로 확인한 것은 worker 발화와 Scheduler 구간 `median 0.0675ms/p95 0.1006ms`, 그리고 Frame 실행 간 `±18%` 변동입니다. 그래서 오버헤드와 정확히 같았다고 주장하지 않고, 작은 system 병렬화의 Frame 개선을 노이즈에서 분리해 입증하지 못했다고 결론냈습니다. 다음 채택 gate는 충분히 큰 immutable workload의 Release 반복 A/B입니다.

---

## 6. 답변 기록 양식

각 답변 후 아래 형식으로 기록한다.

```text
도메인/문항:
점수: 본질 _/1, 흐름 _/1, 수치 _/1, 경계 _/1 = _/4
잘한 점:
빠진 점:
과장 또는 부정확한 표현:
30초 교정 답변:
재시험 필요: YES/NO
```

---

## 7. 최종 완료 조건

- [ ] 26개 A/B 질문을 모두 답했다.
- [ ] 13개 도메인이 각각 `7/8` 이상이다.
- [ ] 압박 질문 12개 중 10개 이상을 경계부터 답했다.
- [ ] 1분 소개를 자료 없이 `60~90초`에 말했다.
- [ ] 지원 직무 하나를 정하고 4개 이력서 bullet을 선별했다.
- [ ] 가장 강한 War Story 두 개를 STAR 형식으로 각각 2분 안에 말했다.
- [ ] 48시간 뒤 숫자 덱 무자료 재시험에서 80% 이상 맞혔다.

이 조건을 통과하기 전에는 문서가 완성되어도 전체 목표를 `완료`로 처리하지 않는다.
