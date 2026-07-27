# CONQUEST 06 — JobSystem · Scheduler · 병렬화 손익분기점

> 목표: “worker를 여러 개 만들었다”에서 멈추지 않고, Winters의 JobSystem이 어떤 일을 하고,
> Client와 Server에 어디까지 연결됐으며, 왜 실게임 성능 개선은 아직 주장할 수 없는지를
> 코드와 수치로 쉽게 설명한다.
>
> 상태: `LEARNING` — 현재 코드·기존 검증 수치·면접 답변 작성 완료, 본인 말하기 확인 전
>
> 기준일: 2026-07-19

---

## 0. 이번 단원의 결론부터

가장 먼저 네 문장만 정확히 기억한다.

1. **worker thread는 매 Frame 새로 만들지 않는다.** Engine/Server 시작 때 pool을 한 번 만들고 재사용한다.
2. **JobSystem은 CPU 일을 나누는 장치다.** job이 끝났다고 GPU에 자동 제출되는 것은 아니다.
3. **Client는 실제 Scheduler 병렬 batch까지 연결됐다.** 하지만 확인된 폭은 `2 jobs/frame`이고 대상 구간은 median `0.0675ms`로 매우 작았다.
4. **Server는 pool과 startup probe까지만 연결됐다.** 실제 권위 `GameRoom` Tick의 production job 제출은 현재 `0곳`이다.

현재 상태를 한 표로 정리하면 다음과 같다.

| 영역 | 현재 상태 | 완료로 말해도 되는 것 | 아직 말하면 안 되는 것 |
|---|---|---|---|
| JobSystem core | 구현·stress 검증 | Submit, counter, Chase–Lev, work stealing, 세 실행 mode | production 전체 부하에서 무조건 빠름 |
| FiberFull | pool·wait/resume 구현 | worker당 64개 pooled Fiber, origin-worker resume | Client/Server frame 개선 |
| Client pool | 실제 runtime 연결 | 기본 ThreadOnly worker pool 재사용 | 모든 Client 계산이 병렬 |
| Client Scheduler | 실제 Frame 연결 | `MaxBatchSize 2`, `1 parallel batch/frame`, `2 jobs/frame` | FPS 개선률 |
| Client 내부 fan-out | 일부 System에 구현 | Transform/Nav/LocalAI의 조건부 job 분할 | 현재 network-authoritative replay에서 항상 발화 |
| Server pool | 실제 process 연결 | CLI mode/worker 수, 2-job startup probe | GameRoom 계산 병렬화 |
| Server GameRoom | 직렬 single-writer | 30Hz 권위 Tick과 결정적 순서 유지 | Scheduler/JobSystem을 통한 speedup |

따라서 가장 정확한 전체 평가는 이렇다.

> Winters의 Job/Fiber runtime 자체는 상당 부분 구현·검증됐고 Client Scheduler의 실제 worker 실행도 확인했다. 다만 병렬화 대상이 너무 작아 제품 Frame 개선을 입증하지 못했으며, Server는 worker pool lifecycle만 연결되고 권위 GameRoom workload는 아직 직렬이다.

---

## 1. JobSystem을 식당으로 이해하기

### 1.1 Main thread는 주방장, worker는 요리사다

한 명이 주문 접수, 재료 준비, 요리, 포장까지 전부 하면 일이 많을 때 느려진다.
그래서 주방장이 일을 작은 주문표로 나눠 여러 요리사에게 준다.

```text
Main thread  = 이번 Frame의 일을 정하고 결과를 합치는 주방장
Job          = “양파 20개 썰기” 같은 작업표
Worker       = 작업표를 가져가 실행하는 요리사
Queue/Deque  = 아직 처리하지 않은 작업표 보관대
Counter      = 남은 작업표 수
Wait/Join    = 남은 작업표가 0이 될 때까지 기다리는 경계
```

여기서 중요한 것은 요리사를 주문마다 새로 고용하지 않는다는 점이다.

```text
프로그램 시작: worker pool 생성
Frame 1: 기존 worker들이 job 처리
Frame 2: 같은 worker들이 다음 job 처리
...
프로그램 종료: worker join
```

그래서 과거 표현인 “worker 생성 비용 때문에 이득이 사라졌다”는 현재 구조의 정확한 원인이 아니다.
현재 실제 문제는 **매번 worker를 생성하는 비용**이 아니라 **아주 작은 일을 job으로 관리하는 고정비**다.

### 1.2 Scheduler는 작업표를 나눠 주기 전에 충돌을 검사하는 반장이다

요리사 두 명이 같은 칼과 같은 도마를 동시에 바꾸면 사고가 난다.
반대로 한 명은 샐러드를 만들고 다른 한 명은 수프를 끓이면 같이 진행해도 된다.

Winters Scheduler도 같은 일을 한다.

```text
System A: TransformComponent Write
System B: TransformComponent Read
=> 같은 데이터에 한쪽이 Write하므로 충돌, 직렬

System C: StatusEffectComponent Write
System D: VisionComponent Write
=> 접근 데이터가 다르면 같은 batch에서 병렬 가능
```

JobSystem은 **실행 도구**, Scheduler는 **무엇을 같이 실행해도 되는지 결정하는 도구**다.

---

## 2. job 하나가 실제로 끝나는 과정

Winters의 일반적인 fork/join 흐름은 다음과 같다.

```text
1. Main이 callable을 준비한다.
2. WorkItem을 heap에 생성한다.
3. 완료 Counter를 먼저 +1 한다.
4. 실행 가능한 queue에 WorkItem*을 게시한다.
5. 잠든 worker 하나를 깨운다.
6. worker가 job을 꺼내 실행한다.
7. 성공/예외와 관계없이 Counter를 -1 한다.
8. Main의 WaitForCounter가 Counter 0을 확인하고 다음 단계로 간다.
```

관련 코드:

- `Engine/Public/Core/JobSystem.h`
- `Engine/Private/Core/JobSystem.cpp`
- `Engine/Public/Core/JobCounter.h`
- `Engine/Public/Core/JobSystem/WorkStealingDeque.h`

### 2.1 Main이 기다릴 때 완전히 놀지는 않는다

`ThreadOnly`의 `WaitForCounter`는 단순 수면이 아니다.
기다리는 thread도 queue에서 다른 job을 꺼내 실행한다.

```text
Main: job 2개 제출
Main: “둘 다 끝났나?” 확인
아직 남음
Main: 남은 job 하나를 직접 가져와 실행할 수도 있음
Worker: 다른 job 실행
Counter 0
Main: 다음 phase 진행
```

그래서 raw event에서 항상 두 job 모두 non-main worker가 실행돼야 정상인 것은 아니다.
한 job은 worker, 다른 job은 Main의 help-execute 경로가 처리할 수 있다.

### 2.2 CPU job과 GPU 제출은 자동으로 연결되지 않는다

“worker가 계산한 뒤 GPU에게 던진다”는 말은 일부 workload에만 맞는다.

```text
CPU System job
-> AI 판단, Transform 계산, 가시성 계산, 데이터 생성
-> Counter join
-> Render owner가 결과를 읽음
-> 필요한 경우 RHI/DX 호출로 GPU command 제출
```

현재 Scheduler의 LocalStatus/Vision batch는 CPU ECS 계산이다. job 자체가 GPU command를 제출하는
구조가 아니다. Loader도 worker에서 CPU 파일 파싱을 하고, RHI resource 생성은 main/render-owner
경계에서 마무리한다.

GPU API와 resource lifetime은 thread affinity가 있으므로 “CPU에서 독립적”이라는 이유만으로
generic worker job 안에서 D3D 호출까지 해서는 안 된다.

---

## 3. 작은 job에서 손해가 생기는 진짜 이유

### 3.1 병렬화는 계산 시간을 공짜로 나누는 마법이 아니다

직렬로 A와 B를 실행하면 다음과 같다.

```text
직렬 시간 = A + B
```

두 일을 완벽하게 병렬로 실행하면 이상적으로는 다음과 같다.

```text
이상적 병렬 시간 = max(A, B)
이론상 최대 절약 = min(A, B)
```

하지만 실제 병렬 시간에는 관리비가 더 붙는다.

```text
실제 병렬 시간
= job 준비·게시 비용
+ max(A, B)
+ 완료 확인·합류 비용
+ cache 이동과 불균형 비용
```

따라서 병렬화가 이기려면 최소한 다음 조건이 필요하다.

```text
겹쳐서 절약할 수 있는 계산량 > 병렬 관리 고정비
```

### 3.2 Winters에서 실제로 발생하는 고정비

현재 `Submit` 경로에는 다음 비용이 존재한다.

| 비용 | 쉬운 뜻 | 현재 코드 근거 |
|---|---|---|
| `WorkItem` 할당 | 작업표 객체를 heap에 만듦 | `make_unique<WorkItem>` |
| `std::function` 보관 | callable을 type-erasure 객체로 감쌈 | `WorkItem::fn` |
| Counter atomic 증가 | 남은 일 수를 원자적으로 +1 | publish 전 increment |
| Queue 게시 | Main 제출은 global queue lock을 거침 | `m_GlobalMutex`, `m_GlobalQueue` |
| worker wake | 잠든 worker에 알림 | `m_WakeCV.notify_one()` |
| dequeue/steal | worker가 일감을 찾음 | local → global → victim 순서 |
| cache 이동 | Main이 만진 데이터가 다른 core에서 필요 | hardware cache coherence |
| Counter atomic 감소 | 완료 수를 원자적으로 기록 | completion path |
| join/help-execute | Main이 완료를 확인하고 남은 일을 도움 | `WaitForCounter` |

여기서 꼭 지킬 표현은 다음과 같다.

> 위 항목이 존재한다는 것은 코드로 확인했지만, queue·atomic·wake·cache 비용을 각각 따로 ns 단위로 측정한 것은 아니다.

그러므로 “각 오버헤드의 합이 정확히 0.0675ms였다”라고 말하면 안 된다.
`0.0675ms`는 실제 System 실행까지 포함한 **Scheduler 전체 scope의 median**이다.

### 3.3 현재 Scheduler 수치만으로도 알 수 있는 것

대표 Release replay capture에서:

```text
Scheduler median = 0.0675ms = 67.5μs
Scheduler p95    = 0.1006ms
전체 Frame median = 0.808ms
전체 Frame p95    = 1.271ms
```

144Hz 한 Frame 예산은 약 `6.944ms`다.

```text
0.0675 / 6.944 × 100 ≈ 0.97%
```

즉 Scheduler 안의 모든 계산을 마법처럼 0으로 없애도 144Hz 예산의 약 1%밖에 되지 않는다.
실제로는 그중 일부 System만 겹치고 병렬 관리비도 있으므로 기대 가능한 절대 이득은 더 작다.

전체 Frame `0.808ms`와 비교하면 `0.0675ms`는 산술상 약 8.4%지만, 이것도 Scheduler를 전부
없앤다는 불가능한 상한이다. co-batch 두 System만 병렬화해서 그 전체를 절약할 수는 없다.

---

## 4. Chase–Lev work stealing은 무엇인가

### 4.1 각 worker는 자기 개인 작업대를 가진다

Winters는 worker마다 고정 `4,096` slot Chase–Lev deque를 둔다.

```text
owner worker: bottom에서 Push / Pop
다른 worker: top에서 Steal
```

자기 일은 최근에 넣은 것부터 꺼내므로 LIFO에 가깝고, 다른 worker는 오래된 큰 가지를 top에서
훔친다. 대부분은 owner 혼자 bottom을 만지므로 모든 worker가 하나의 lock에 몰리는 것을 줄인다.

### 4.2 왜 Main은 worker deque에 직접 Push하면 안 되는가

Chase–Lev의 핵심 불변식은 “bottom은 owner 한 명만 변경한다”다.
과거 Main이 worker deque에 직접 Push한 경로는 이 전제를 깨뜨려, job을 잃고 Counter가 0으로
내려가지 않는 hang을 만들었다.

현재 경로는 다음처럼 막혀 있다.

```text
이 JobSystem의 owner worker가 Submit
-> 자기 local deque bottom에 Push

Main / 외부 thread / 다른 JobSystem worker / local overflow
-> mutex 기반 global queue에 Push
```

수정의 본질은 memory order를 임의로 강하게 만든 것이 아니라, **owner가 아닌 thread가 bottom에
접근하는 경로 자체를 없앤 것**이다.

### 4.3 마지막 job 하나를 둘이 잡으면 어떻게 되는가

owner의 `Pop`과 thief의 `Steal`이 마지막 한 개를 동시에 노릴 수 있다.
이때 둘 다 `top`의 CAS에 참여하고 정확히 한쪽만 성공한다.

이 경계는 `100,000회` 직접 경합에서 다음 결과를 냈다.

| 결과 | 수치 |
|---|---:|
| owner Pop 승리 | 59,659 |
| thief Steal 승리 | 40,341 |
| 누락·중복·size/value 위반 | 0 |
| 경과 시간 | 59.2859ms |

이 수치는 deque correctness의 근거다. LoL Frame 성능의 근거는 아니다.

---

## 5. ThreadOnly · FiberShell · FiberFull

### 5.1 ThreadOnly — 현재 기본 mode

일반 OS worker thread의 call stack에서 job을 실행한다.
job이 Counter를 기다리면 같은 stack에서 다른 job을 help-execute한다.

- Client 기본: `ThreadOnly`
- Server 기본: `ThreadOnly`
- Client worker 수 0 전달 시: `max(1, hardware_concurrency - 2)`
- Server 기본 worker 수: `max(1, hardware_concurrency - 6)`

Server는 IOCP와 Tick 같은 다른 runtime thread를 위해 더 많은 hardware thread를 예약한다.

### 5.2 FiberShell — job마다 Fiber를 만들고 지우는 실험 mode

`FiberShell`은 worker를 Fiber host로 바꾸고 job마다 `CreateFiberEx` → switch → delete를 수행한다.
이 mode는 “Fiber 위에서 job callable이 실행되는가?”를 확인하는 중간 수직 슬라이스다.

따라서 FiberShell에서는 **job마다 Fiber 생성/삭제 비용**이 실제로 존재한다.
하지만 Client와 Server의 기본 mode는 FiberShell이 아니므로, 이 비용을 일반적인 Frame 병렬화 실패
원인으로 말하면 안 된다.

### 5.3 FiberFull — worker마다 미리 만든 Fiber pool

`FiberFull`은 worker 시작 시 Fiber를 미리 만든다.

```text
worker당 Fiber 수 = 64
stack commit       = 64KiB
stack reserve      = 256KiB
```

job이 다른 Counter를 기다릴 때 현재 Fiber stack을 park하고, 같은 OS worker가 다른 ready job을
실행한다. Counter가 목표에 도달하면 기다리던 Fiber를 **원래 worker의 ready inbox**로 보내 resume한다.

장점:

- nested fork/join에서 기다리는 stack을 보존할 수 있다.
- OS worker 전체를 block하지 않고 다른 job을 진행할 수 있다.

제약:

- yield를 넘어서 thread-affine lock을 들고 있으면 self-deadlock 위험이 있다.
- mutable `thread_local`이 Fiber별 상태라는 가정을 하면 안 된다.
- 현재는 cross-worker Fiber migration을 하지 않는다.
- pool 64개가 포화되면 fallback과 pool-miss가 발생한다.

Fiber는 “thread보다 무조건 빠른 것”이 아니라 **nested wait가 실제 병목일 때 필요한 실행 상태 관리
도구**다.

---

## 6. ECS Scheduler는 병렬 batch를 어떻게 만드는가

### 6.1 Phase는 큰 순서 장벽이다

Scheduler는 먼저 `GetPhase()` 순서대로 실행한다.
다른 Phase끼리는 현재 겹치지 않는다.

```text
Phase 0 완료
-> Phase 1 완료
-> Phase 2 완료
-> ...
```

같은 Phase 안에서만 접근 선언을 보고 병렬 batch를 만든다.

### 6.2 접근 충돌 규칙

`DescribeAccess`가 각 System의 ECS 접근을 선언한다.

```text
Read<A> + Read<A>   = 같이 실행 가능
Read<A> + Write<A>  = 충돌
Write<A> + Write<A> = 충돌
서로 다른 component = 접근 선언상 같이 실행 가능
```

Entity 생성/파괴는 World 구조를 바꾸므로 모든 것과 충돌한다.
접근을 선언하지 않은 System의 기본값은 `UnknownWritesAll()`이다.

이 기본값의 의미는 다음과 같다.

> 안전하다고 증명한 System만 병렬화하고, 모르는 System은 자동으로 직렬화한다.

### 6.3 실제 batch 실행

현재 최소 병렬 batch 크기는 `2`다.

```text
batch size 1 또는 JobSystem 없음
-> 순서대로 Execute

batch size 2 이상
-> System 하나당 job 하나 Submit
-> Counter join
-> 다음 batch 진행
```

2026-07-17 replay에서는 `LocalStatusEffectSystem`과 `VisionSystem`의 component 접근 집합을
분리해 같은 Phase의 2-system batch를 만들었다.

```text
MaxBatchSize      1 -> 2
ParallelBatches   0 -> 1 / frame
SubmittedJobs     0 -> 2 / frame
SequentialBatches 5 -> 3
```

raw profiler event에서도 두 scope의 non-main thread 실행이 관측됐다.
다만 Main help-execute가 허용되므로 매 Frame 모든 job이 worker에서 실행되는 것은 정상 조건이 아니다.

### 6.4 Scheduler 병렬화와 System 내부 병렬화는 다른 층이다

Winters에는 두 종류의 분할이 있다.

```text
층 1: System Scheduler
     서로 다른 System을 동시에 실행

층 2: System 내부 fan-out
     한 System이 여러 Entity/chunk를 job으로 나눔
```

현재 내부 fan-out 예시는 다음과 같다.

| System | 병렬 진입 조건 | job 크기 | 주의점 |
|---|---:|---:|---|
| Transform | root 16개 이상 | root 8개/chunk | 독립 root subtree 단위 |
| Navigation | agent 16개 이상 | agent 1개/job | 작은 job 과다 가능성 |
| LocalUnitAI | minion 16개 이상 | minion 1개/job | Decision 병렬, Apply 직렬 |

`16`은 코드에 들어 있는 현재 heuristic threshold다. 여러 머신과 workload에서 손익분기점을
완전히 재검증한 보편적 수치가 아니다.

특히 Scheduler가 한 System을 job으로 실행했는데 그 System이 다시 entity job을 제출하면 nested
fork/join이 된다. 이것이 항상 나쁜 것은 아니지만, 병렬 폭·Counter·cache 비용을 함께 계측해야 한다.

---

## 7. Client에는 어디까지 반영됐는가

### 7.1 worker pool lifecycle

`CGameInstance`가 Engine 시작 때 `CJobSystem`을 만들고 `Initialize(0)`으로 초기화한다.
0은 현재 머신의 `hardware_concurrency - 2`를 선택한다. mode를 따로 바꾸지 않으므로 기본은
`ThreadOnly`다.

worker는 여기서 한 번 만들어지고, Loader와 InGame Scheduler가 같은 pool을 재사용한다.

### 7.2 InGame Scheduler

`CScene_InGame`은 `unique_ptr<CSystemSchedular>`를 소유한다.

```text
Scene bootstrap
-> GameInstance에서 JobSystem pointer 획득
-> Scheduler Initialize
-> System 등록

매 Frame Update
-> Scheduler::Execute(World, dt)
```

등록 경로는 `Client/Private/Scene/Scene_InGameLifecycle.cpp`, 실행 경로는
`Client/Private/Scene/Scene_InGame.cpp`의 `Scheduler` scope다.

### 7.3 실제 runtime mode에 따른 차이

network-authoritative 또는 replay mode에서는 Client가 gameplay truth를 계산하면 안 된다.
그래서 Local Navigation과 LocalUnitAI 같은 System은 등록하지 않는다.

```text
로컬 offline gameplay
-> Transform/Nav/LocalAI 등 조건부 내부 fan-out 가능

network-authoritative replay
-> local authoritative AI/Nav 생략
-> presentation/visibility/status 중심 Scheduler
```

따라서 “Client에 LocalAI 병렬 코드가 존재한다”와 “측정한 replay에서 LocalAI jobs가 매 Frame
실행됐다”는 다른 말이다.

### 7.4 Loader 사용

Loader는 CPU load 작업을 JobSystem에 제출한다. 다만 GPU resource 생성까지 worker에서 전부
끝내지 않는다.

```text
worker: 파일 읽기·CPU 파싱·중간 데이터 준비
main/render owner: RHI resource finalization
```

이것이 CPU 병렬화와 GPU thread affinity를 함께 지키는 형태다.

---

## 8. Server에는 어디까지 반영됐는가

### 8.1 반영된 것: process-global pool과 lifecycle

`CServerEntry`가 static `CJobSystem`을 소유한다.

```text
Stopped
-> Initializing
-> Ready
-> Stopping
-> Stopped
```

Server CLI:

```text
--job-mode=thread|fiber-shell|fiber-full
--job-workers=1..256
```

기본값:

```text
mode    = ThreadOnly
workers = max(1, hardware_concurrency - 6)
```

### 8.2 반영된 것: startup 2-job probe

Server 시작 시 parent job 하나가 child job 하나를 제출하고 기다린다.

```text
parent job Submit
-> parent가 child job Submit
-> parent가 child Counter Wait
-> child 완료
-> parent resume/완료
```

probe는 `submitted == 2`, `executed == 2`, failure 증가 없음 등을 확인한다.
FiberFull이면 wait/resume 수도 확인한다.

이것은 “Server binary에서 pool이 실제로 작동한다”는 증거다.

### 8.3 아직 반영되지 않은 것: production GameRoom workload

Server source에서 startup probe를 제외한 production `Submit`/`WaitForCounter`는 현재 `0곳`이다.
`CSystemSchedular`를 사용하는 곳도 `0곳`이다.

실제 `CGameRoom`은 전용 Tick thread 하나를 만들고, `m_stateMutex` 아래에서 다음 순서를 직렬로
실행한다.

```text
DrainIngress
-> state lock
-> status/buff
-> command drain
-> bot AI
-> command execute
-> simulation systems
-> lag compensation history
-> game-end check
-> event broadcast
-> snapshot build/send
-> keyframe
```

이는 현재 gameplay truth의 single-writer와 결정적 순서를 보존한다.

### 8.4 IOCP worker와 Job worker는 다른 역할이다

Server에 thread가 여러 개 있다고 모두 gameplay 병렬 worker인 것은 아니다.

```text
IOCP worker
-> socket completion 처리, ingress/outbound 운반

GameRoom Tick thread
-> 권위 World를 순서대로 변경

JobSystem worker
-> 현재 startup probe만 처리, future CPU workload용 pool
```

IOCP callback이 World를 직접 바꾸지 않고 owned queue를 통해 Tick single-writer에 전달하는 이유도
race와 지연 packet 문제를 막기 위해서다.

---

## 9. 기존 실측 숫자를 정확히 읽기

### 9.1 correctness stress

| Probe | 관측 결과 | 증명하는 것 |
|---|---:|---|
| last-item owner/thief race | 100,000회, violation 0 | deque 마지막 원소 유일 소유 |
| ThreadOnly fan-out | 100,000 jobs 완료 | 제출·실행·counter 완료 |
| FiberFull fan-out | 100,000 jobs 완료 | pooled Fiber 실행 경로 |
| nested waits/resumes | 16/16 | parent-child wait/resume |
| saturation waits/resumes | 64/64 | 64-Fiber pool 경계 |
| saturation pool misses | 17 | 포화가 실제로 계측됨 |

### 9.2 합성 처리량 관측

4-worker stress 실행에서 기록된 수치는 다음과 같다.

| mode/case | 100,000 jobs 시간 | 처리량 |
|---|---:|---:|
| ThreadOnly + caller help | 243.940ms | 409,936 jobs/s |
| ThreadOnly pure worker | 227.589ms | 439,389 jobs/s |
| FiberFull + caller help | 197.613ms | 506,038 jobs/s |
| FiberFull pure worker | 181.521ms | 550,902 jobs/s |

pure-worker 두 수치의 단순 차이는:

```text
(550,902 - 439,389) / 439,389 × 100 ≈ 25.4%
```

하지만 원본 결과 문서는 이 실행이 반복 통계·주파수·affinity를 통제한 정밀 benchmark가 아니라고
명시한다. 따라서 정확한 표현은 다음이다.

> 단일 4-worker correctness stress에서 FiberFull pure-worker 처리량이 ThreadOnly보다 25.4% 높게 관측됐다.

다음 표현은 금지한다.

- FiberFull이 일반적으로 25.4% 빠르다.
- LoL Client FPS가 25.4% 올랐다.
- Server Tick이 25.4% 빨라졌다.

### 9.3 실게임 Scheduler 구조와 시간

| 항목 | baseline | after |
|---|---:|---:|
| MaxBatchSize | 1 | 2 |
| ParallelBatches | 0 | 1/frame |
| SubmittedJobs | 0 | 2/frame |
| Scheduler median | - | 0.0675ms |
| Scheduler p95 | - | 0.1006ms |

전체 Frame 실행은 baseline `0.989~1.086ms`, after `0.808~1.325ms` 범위가 겹쳤고, 동일 코드
재실행에서도 약 `±18%` 변동이 관측됐다. 병행 편집으로 capture 비교도 오염됐다.

따라서 **병렬 구조 발화와 worker 실행은 입증**, **Frame 개선률은 미입증**이다.

### 9.4 Server 수치와 병렬화 우선순위

10-bot `54,000` Tick A/B의 p99는 `3.440/3.551ms`였다.
30Hz 예산은 `33.333ms`이므로 느린 run의 p99 사용률은 약 `10.7%`, p99 여유는 약 `89.3%`다.

이것은 현재 측정 시나리오에서 권위 Tick이 예산 안이라는 뜻이다. max `40.926/22.644ms`와 deadline
miss `6/0`은 따로 남아 있으므로 “모든 Tick이 안전하다”는 뜻은 아니다.

이 soak는 accelerated headless GameRoom 측정이며 Client rendering과 실제 TCP/UDP·IOCP traffic,
JobSystem/Fiber 실행 mode를 포함하지 않았다. 따라서 production 동시접속 수용량이나 Server
JobSystem 성능을 증명하는 수치로도 사용하지 않는다.

Server 병렬화는 원래 계획이 맞지만, 현재 수치만 보면 mutable gameplay 계산을 서둘러 병렬화할
이유는 약하다. 먼저 실제 client 수·room 수·Snapshot encode 비용이 커지는 시나리오를 계측해야 한다.

---

## 10. 한타 때는 유의미한가

### 10.1 한타는 좋은 stress 장면이지만 자동 합격 조건은 아니다

한타에서는 다음 일이 늘 수 있다.

- 가시성 source와 target 판정
- 상태이상과 buff
- 투사체·충돌 후보
- animation pose 준비
- particle/FX CPU 준비
- UI combat data 집계
- Server Snapshot/Event 직렬화

따라서 후보 workload를 찾기에는 좋다. 하지만 “한타니까 병렬화가 무조건 이득”은 아니다.

```text
Entity 수가 늘어도 각 계산이 매우 싸면 손해
공유 World를 자주 쓰면 lock/cache 비용 증가
GPU가 병목이면 CPU job 개선이 Frame에 안 보임
Main-thread 전용 RHI/UI라면 generic worker로 못 옮김
```

### 10.2 LoL 프로젝트에서 유력한 Client 후보

1. 충분히 큰 animation pose/evaluation batch
2. 서로 독립적인 visibility 후보 계산
3. read-only spatial query의 chunk 처리
4. large asset CPU decode/parse
5. particle simulation처럼 GPU 제출 전 독립 CPU 준비

조건은 결과를 worker별 buffer에 쓰고, Main/render-owner가 합치는 형태여야 한다.

### 10.3 LoL 프로젝트에서 유력한 Server 후보

가장 먼저 볼 후보는 mutable GameSim 전체가 아니라 **Tick 경계의 immutable replication work**다.

```text
권위 Tick thread
-> World를 순서대로 계산
-> immutable ReplicationFrame/RecipientView를 한 번 capture
-> state lock 해제

Job workers
-> recipient/chunk별 encode
-> indexed output 생성

Tick/transport owner
-> sessionId 정렬 순서로 send enqueue
```

현재 Snapshot payload는 replay 측정에서 평균 `15,415.77B`, p95 `19,808B`, max `22,104B`였고,
client별 Snapshot을 직렬로 Build한 뒤 바로 Send한다. client/room 수가 늘수록 독립 encode work는 커질
가능성이 있다.

다만 먼저 World를 직접 참조하지 않는 immutable DTO를 만들어야 한다. worker가 mutable World를
동시에 순회하면 결정론과 수명 안전을 잃을 수 있다.

### 10.4 multi-room은 더 큰 병렬 단위가 될 수 있다

서로 다른 Room이 World를 공유하지 않는다면 Room 단위는 매우 큰 독립 작업이다.
작은 Entity job 수백 개보다 room 또는 recipient batch처럼 큰 작업이 병렬 고정비를 이기기 쉽다.

현재 `main`은 Room 하나를 만든다. process-global pool은 multi-room 기반만 준비됐을 뿐, Room Tick을
실제로 제출하는 구조는 아니다.

---

## 11. 앞으로 적용하는 기준

### 11.1 병렬화 전 체크리스트

아래 질문에 모두 답해야 한다.

1. 이 구간의 Release median/p95는 몇 ms인가?
2. job 하나의 실제 실행시간 분포는 얼마인가?
3. 몇 개의 독립 chunk로 나눌 수 있는가?
4. worker가 읽고 쓰는 데이터는 무엇인가?
5. World 구조·RHI·UI·socket owner에 접근하는가?
6. 결과를 deterministic order로 합칠 수 있는가?
7. 병렬 OFF인 serial fallback이 있는가?
8. 결과 byte/hash parity를 비교할 수 있는가?

### 11.2 추가해야 할 계측

현재 `SubmittedJobs`, `Steals`, batch 수만으로는 손익분기점을 직접 알기 어렵다.
향후에는 최소한 다음을 같은 capture에서 봐야 한다.

```text
job payload 실행시간
Submit -> worker 시작 대기시간
batch dispatch 전체 시간
Counter wait 시간
Main help-execute 수
non-main worker 실행 수
steal 성공/실패 수
batch critical path
serial/parallel 결과 hash
```

### 11.3 작은 job 대신 chunk를 만든다

Entity 하나당 job 하나는 관리비와 cache 산개가 커질 수 있다.

```text
나쁜 후보: 100개 Entity -> 100개 초소형 job
좋은 후보: 100개 Entity -> 측정된 크기의 4~8개 chunk job
```

정확한 chunk 크기는 하드웨어와 workload에 따라 Release 프로파일링으로 정한다.
현재 코드의 `16`, `8 roots/job`을 보편 법칙처럼 사용하지 않는다.

### 11.4 채택과 철회 기준을 먼저 정한다

기존 completion plan의 `0.5~1.0ms`는 **측정을 시작할 만한 후보 구간**이지 현재 입증된 손익분기점이
아니다. 실제 구현 전 baseline을 고정하고 다음처럼 판정한다.

```text
정확성 gate
- Debug/Release 결과 hash/byte parity
- 누락·중복·failure 0
- shutdown/포화 stress PASS

성능 gate
- 동일 binary·replay·설정으로 serial/parallel 반복 측정
- median뿐 아니라 p95/p99와 frame cadence 확인
- CPU 개선이 GPU wait로 이동하지 않았는지 확인
- 개선이 noise floor보다 클 때만 채택
```

실패하면 serial path를 유지한다. 구현했다는 이유로 병렬 path를 제품에 남기지 않는다.

---

## 12. Debug · Release 검증 계획 — 아직 실행하지 않음

이 절은 향후 실제 반영 세션의 검증 방향만 기록한다. 이번 학습 세션에서는 build와 runtime capture를
수행하지 않았다.

### Stage A — 현재 baseline 고정

- 다른 세션과 파일/build lane 충돌이 없는지 확인
- dirty source owner와 해시 확인
- 동일 replay, 해상도, no-vsync, capture 시간 고정
- Client/Server serial baseline Debug/Release 저장

### Stage B — correctness

- JobSystem 세 mode stress
- last-item 100,000회
- nested/saturation/shutdown/exception 경계
- Client Scheduler access conflict와 main-thread affinity
- Server serial/parallel Snapshot byte hash parity

### Stage C — Release 성능

- 같은 binary로 serial/parallel 3×3 이상 교차 실행
- job payload/queue/wait/worker 실행 계측
- Frame/Tick median, p95, p99, max, deadline miss 비교
- Client CPU/GPU/cadence 분리

### Stage D — 채택 판정

- correctness 하나라도 실패하면 철회
- 성능 차이가 실행 변동과 겹치면 “미입증” 유지
- workload가 작으면 serial fallback 유지
- 실제로 큰 immutable workload에서만 기본 활성화 검토

---

## 13. 이력서 문장으로 환전하기

### 13.1 가장 안전한 통합형

> C++20 기반 4,096-slot Chase–Lev work-stealing JobSystem과 worker당 64개 Fiber pool을 구현하고, 100,000-job fan-out 및 100,000회 owner/thief 마지막 원소 경합에서 누락·중복 0을 검증했습니다. ECS 접근 충돌 기반 Scheduler를 LoL replay에 연결해 `MaxBatchSize 1→2`, `ParallelBatches 0→1/frame`, `2 jobs/frame`과 non-main worker 실행을 확인했지만, 대상 구간이 median `0.0675ms`에 불과해 Frame 개선은 주장하지 않고 큰 immutable workload만 병렬화하는 채택 기준을 세웠습니다.

### 13.2 Fiber 합성 관측을 포함한 버전

> C++20 Chase–Lev JobSystem에 ThreadOnly/FiberShell/FiberFull 실행 mode와 worker당 64개 pooled Fiber의 counter wait/resume을 구현했습니다. 4-worker 100,000-job correctness stress에서 pure-worker 처리량이 `439,389→550,902 jobs/s(+25.4%)`로 관측됐지만, 통제된 제품 벤치마크가 아니므로 LoL Frame 개선과 분리해 기록했습니다.

### 13.3 Server 현재 상태를 포함한 버전

> Server process에 `ThreadOnly/FiberShell/FiberFull` 선택 가능한 JobSystem lifecycle과 parent/child 2-job startup probe를 연결했습니다. 다만 30Hz 권위 GameRoom은 single-writer 결정론을 위해 직렬로 유지했으며, 10-bot 54,000-tick A/B p99 `3.440/3.551ms`를 근거로 mutable simulation보다 immutable per-recipient Snapshot encode를 우선 병렬화 후보로 선정했습니다.

### 13.4 피해야 할 문장

- worker thread 생성 비용 때문에 병렬화가 실패했다.
- JobSystem으로 LoL 성능을 25.4% 높였다.
- Scheduler overhead를 0.0675ms로 측정했다.
- Server도 Scheduler로 GameSim을 병렬화했다.
- 한타에서 병렬화가 무조건 빨라진다.

---

## 14. 면접 답변

### Q1. “왜 병렬화했는데 성능이 안 올랐나요?”

> worker는 매 Frame 생성한 것이 아니라 시작 때 만든 pool을 재사용했습니다. 실제로 추가된 비용은 WorkItem과 std::function 준비, global queue 게시, counter atomic, worker wake/steal, cache 이동, join 같은 job 관리비입니다. LoL replay에서 병렬화한 Scheduler 전체 구간이 median 0.0675ms, p95 0.1006ms에 불과해 절약 가능한 절대 계산량 자체가 작았습니다. 구조적으로는 2 jobs/frame과 non-main worker 실행을 확인했지만 Frame 편차가 약 ±18%여서 개선률은 주장하지 않았고, 이후에는 큰 immutable chunk만 후보로 고르는 기준을 세웠습니다.

### Q2. “worker를 매번 만든 것 아닌가요?”

> 아닙니다. Client는 Engine 초기화 때, Server는 CServerEntry 초기화 때 worker pool을 한 번 만들고 종료 때 join합니다. 기본 ThreadOnly에서는 Frame마다 OS thread를 만들지 않습니다. FiberShell 실험 mode만 job마다 Fiber를 생성·삭제하고, FiberFull은 worker당 64개를 시작 때 미리 만들어 재사용합니다.

### Q3. “Work stealing을 쉽게 설명해보세요.”

> 각 worker가 자기 deque에서 일을 처리하고, 일이 없는 worker만 다른 worker의 반대쪽에서 일을 훔치는 방식입니다. owner만 bottom을 Push/Pop하고 thief는 top만 Steal해 평소 경합을 줄입니다. 과거 Main이 worker bottom에 직접 Push해 single-owner 불변식을 깨뜨린 hang을 겪었고, 현재는 owner worker만 local deque를 쓰고 Main과 외부 제출은 global queue로 보내도록 경로를 차단했습니다. 마지막 한 job 경합은 100,000회 테스트에서 누락·중복 0을 확인했습니다.

### Q4. “FiberFull의 +25.4%는 무슨 뜻인가요?”

> 4-worker 100,000-job correctness stress 한 번에서 pure-worker 처리량이 ThreadOnly 439,389 jobs/s, FiberFull 550,902 jobs/s로 관측돼 산술상 25.4% 차이가 났다는 뜻입니다. 반복 통계, CPU affinity와 주파수를 통제한 정밀 제품 benchmark가 아니므로 FiberFull의 일반적 우위나 Client FPS 개선으로 해석하지 않습니다. correctness와 실행 경로 관측 수치로만 사용합니다.

### Q5. “Client Scheduler는 실제로 병렬 실행되나요?”

> 네. InGame Scene이 Scheduler를 소유하고 매 Frame Execute하며, LocalStatusEffect와 Vision을 같은 non-conflicting batch로 묶어 MaxBatchSize 2, ParallelBatches 1/frame, SubmittedJobs 2/frame을 확인했습니다. raw profiler에서도 non-main thread 실행을 관측했습니다. 다만 WaitForCounter가 Main help-execute를 허용하므로 두 job 모두 worker에서 실행돼야 하는 것은 아니며, Frame 개선은 별도 실측에서 입증하지 못했습니다.

### Q6. “Server에도 적용됐나요?”

> 기반은 적용됐고 workload는 아직입니다. ServerEntry가 process-global JobSystem을 초기화하고 CLI로 세 mode와 worker 수를 선택하며, 시작 때 parent/child 2-job counter probe를 통과시킵니다. 그러나 production GameRoom의 Submit과 WaitForCounter는 현재 0곳이고, Tick은 state mutex 아래 single-writer로 직렬 실행됩니다. 다음 후보는 mutable GameSim 전체가 아니라 Tick 후 immutable recipient Snapshot encode입니다.

### Q7. “한타 때 유의미할까요?”

> 한타는 visibility, animation, FX, projectile, Snapshot work가 늘 수 있어 좋은 stress 시나리오지만 자동으로 이득이 생기지는 않습니다. 현재 Scheduler scope는 median 0.0675ms라 매우 작았습니다. 한타 capture에서 특정 read-only 구간이 최소 수백 μs 이상으로 커지고 독립 chunk를 만들 수 있으며, CPU가 실제 critical path일 때만 후보가 됩니다. GPU 병목이거나 D3D/UI처럼 main-thread 전용이면 generic job으로 나눠도 Frame 이득이 없습니다.

### Q8. “다시 적용한다면 무엇부터 측정하겠습니까?”

> job payload 시간, Submit부터 worker 시작까지의 queue delay, Counter wait, Main help 실행 수, steal 성공 수를 같은 Release capture에서 측정하겠습니다. 그 뒤 serial과 chunk별 parallel 결과의 byte/hash parity를 먼저 확인하고 동일 binary와 replay로 반복 비교합니다. 결과가 실행 변동과 겹치면 serial을 유지하고, 큰 immutable workload에서만 병렬 path를 채택하겠습니다.

---

## 15. 내가 이해했는지 확인하는 질문

답을 보지 않고 입으로 설명한다.

1. JobSystem과 Scheduler의 차이는 무엇인가?
2. worker thread는 언제 만들어지고 언제 파괴되는가?
3. Main이 worker deque bottom에 Push하면 왜 안 되는가?
4. Main이 `WaitForCounter` 중 job을 실행할 수 있는 이유는 무엇인가?
5. `0.0675ms`에는 무엇이 포함돼 있는가?
6. `+25.4%`를 Client FPS 개선으로 말하면 왜 안 되는가?
7. Client에서 System 간 병렬화와 System 내부 fan-out은 어떻게 다른가?
8. network-authoritative replay에서 LocalAI/Nav가 빠지는 이유는 무엇인가?
9. Server에 JobSystem이 “연결됐다”와 GameRoom이 “병렬화됐다”는 왜 다른가?
10. 한타에서 workload가 늘어도 병렬화가 손해일 수 있는 이유 세 가지는?
11. Server의 첫 병렬 후보가 mutable GameSim보다 immutable Snapshot encode인 이유는?
12. serial/parallel 채택 전에 어떤 correctness와 performance gate가 필요한가?

---

## 16. 근거 지도

### 코드

- `Engine/Public/Core/JobSystem.h`
- `Engine/Private/Core/JobSystem.cpp`
- `Engine/Public/Core/JobCounter.h`
- `Engine/Public/Core/JobSystem/WorkStealingDeque.h`
- `Engine/Public/Core/Fiber/FiberPool.h`
- `Engine/Public/ECS/SystemScheduler.h`
- `Engine/Private/ECS/SystemScheduler.cpp`
- `Engine/Public/ECS/SystemAccess.h`
- `Engine/Public/ECS/ISystem.h`
- `Engine/Private/ECS/Systems/TransformSystem.cpp`
- `Engine/Private/ECS/Systems/NavigationSystem.cpp`
- `Client/Private/GamePlay/System/LocalUnitAISystem.cpp`
- `Client/Private/Scene/Scene_InGameLifecycle.cpp`
- `Client/Private/Scene/Scene_InGame.cpp`
- `Client/Private/Scene/Loader.cpp`
- `Server/Public/Game/ServerEntry.h`
- `Server/Private/Game/ServerEntry.cpp`
- `Server/Private/main.cpp`
- `Server/Private/Game/GameRoomTick.cpp`
- `Server/Private/Game/GameRoomReplication.cpp`
- `Tools/Harness/JobSystemStress.cpp`

### 결과·계획 문서

- `.md/build/2026-07-13_UDP_JOB_SYSTEM_CHASE_LEV_FIBER_RESULT.md`
- `.md/build/2026-07-17_SCHEDULER_PARALLEL_BATCH_IGNITION_REPORT.md`
- `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md`
- `.md/plan/performance/PROFILING_LEDGER.md`
- `.md/plan/2026-07-18_ENGINE_JOB_SYSTEM_SCHEDULER_PARALLEL_COMPLETION_PLAN.md`

---

## 17. 이 단원의 최종 한 문장

> Winters는 재사용 worker pool, Chase–Lev work stealing, Counter, pooled Fiber, ECS 접근 충돌 Scheduler까지 구현해 정확성과 실제 worker 발화를 검증했지만, Client 대상이 median 0.0675ms로 작고 Server GameRoom workload 제출은 0곳이어서 제품 speedup은 아직 주장하지 않으며, 다음 단계는 충분히 큰 immutable chunk를 계측 후 선택하는 것이다.
