# Winters Engine 구두 검증 답안 키

> 목적: `CONQUEST_ORAL_VERIFICATION_SCORECARD.md`의 26개 문항을 채점하고, 답변 직후 빠진 본질·흐름·수치·경계를 보충한다.
>
> 기준일: 2026-07-19  
> 사용 순서: 먼저 자료 없이 답한다 → 스코어카드에 점수를 기록한다 → 이 문서의 해당 답안만 본다 → 30초로 다시 말한다.  
> 주의: 이 문서는 읽기용 요약이 아니라 **말하기 교정용**이다. 답하기 전에 전부 외우려 하지 않는다.

---

# 0. 채점자가 보는 네 칸

각 문항은 아래 네 칸이 하나씩 들어가면 4점이다.

```text
본질: 쉬운 말로 무엇인가?
흐름: Winters에서 어디서 어디로 가는가?
수치: 실제로 무엇을 측정했는가?
경계: 무엇까지는 아직 증명하지 않았는가?
```

모범답안은 암기문이 아니다. 첫 문장과 숫자 하나, 과장 금지선 하나를 자기 말로 재구성하면 된다.

---

# 01. Frame · Tick · Game Loop

## 01-A. Frame과 Tick, 30Hz와 33.333ms

### 만점 요소

- Frame은 Client가 화면 한 장을 만드는 presentation 반복이다.
- Tick은 Server가 gameplay truth를 한 번 갱신하는 simulation 반복이다.
- `1000ms / 30 = 33.333ms`이므로 30Hz tick의 wall-clock 예산이 나온다.
- fixed `1/30초`와 실제 실행 시간이 같은 개념은 아니며, S024는 accelerated headless였다고 제한한다.

### 60초 모범답안

> Frame은 Client가 입력과 복제 상태를 갱신하고 GPU에 명령을 보내 화면 한 장을 만드는 단위이고, Tick은 Server가 입력을 검증해 위치·피해·쿨다운 같은 게임의 정답을 한 번 확정하는 단위입니다. Winters Server는 초당 30번 Tick하므로 한 Tick의 wall-clock 예산은 `1000/30=33.333ms`입니다. GameSim 안에는 매번 같은 fixed `1/30초`를 넣어 결정론과 Replay 기준을 유지합니다. 과거 10-bot A/B의 p99는 `3.440/3.551ms`였지만, 이는 accelerated headless 54,000-tick 범위이며 실제 온라인 30분 soak라고 넓혀 말하지 않습니다.

### 압박 경계

`30Hz`는 서버 정답 갱신률이고 `60/144FPS`는 Client 표시율이다. 서로 같은 성능 수치가 아니다.

## 01-B. Client Run과 Server Tick 순서, 분리 이유

### 만점 요소

- Client: 메시지 → deltaTime → Engine service → Update → LateUpdate → Render/Present → 입력 마감/limiter.
- Server: ingress → owner lock/tick context → command/Bot → GameSim → Event/Snapshot → keyframe/replay.
- Client는 가변 Frame, Server GameSim은 fixed Tick이다.
- Client는 Snapshot 사이를 보간할 수 있지만 최종 truth는 Server가 가진다.

### 60초 모범답안

> `CEngineApp::Run()`은 Win32 메시지를 먼저 처리하고 가변 `deltaTime`을 계산한 뒤 Engine service, Scene Update, LateUpdate, Render와 Present, 입력 상태 마감과 limiter 순으로 한 Frame을 만듭니다. 반면 `CGameRoom::Tick()`은 network ingress를 owner thread로 가져와 fixed TickContext를 만들고, player와 Bot의 GameCommand를 실행한 뒤 GameSim, Event, 수신자별 Snapshot, 필요 시 keyframe과 Replay를 처리합니다. 둘을 분리한 이유는 화면은 하드웨어에 따라 60~144FPS로 부드럽게 보간해야 하지만 gameplay truth는 30Hz의 고정 시간과 순서로 재현돼야 하기 때문입니다. IOCP나 Client render callback이 World를 직접 수정하지 않고 GameRoom Tick이 단일 owner가 되는 것도 이 경계를 지키기 위한 선택입니다.

### 압박 경계

Client 함수 이름의 `Tick_Engine`은 Client Frame마다 도는 service update이지 Server의 30Hz fixed Tick이 아니다.

근거: [CONQUEST 01](CONQUEST_01_FRAME_TICK_GAME_LOOP.md)

---

# 02. 성능 숫자를 읽는 법

## 02-A. median · p95 · p99 · max

### 만점 요소

- median은 평소 중앙값이다.
- p95/p99는 느린 쪽 5%/1%가 시작되는 tail 경계다.
- max는 실제 관측된 최악 한 번이다.
- 평균이나 median 하나만 보면 hitch와 deadline miss를 숨길 수 있다.

### 60초 모범답안

> median은 표본의 가운데라 평소 비용을 보여 주고, p95와 p99는 각각 느린 쪽 5%와 1% 영역의 경계를 보여 줍니다. max는 이번 측정에서 실제로 관측된 가장 느린 한 번입니다. 평균 하나만 보면 대부분 빠른 표본이 일부 큰 hitch를 희석할 수 있고, median만 보면 tail을 아예 놓칠 수 있습니다. 그래서 Winters에서는 표본 수와 조건을 고정한 뒤 median·p95·p99·max와 deadline miss를 함께 보고, CPU/GPU scope와 throughput도 분리합니다.

### 압박 경계

`p99 3.551ms`는 모든 Tick의 상한이 아니다. p99 밖에서 max `40.926ms`와 miss `6건`이 존재할 수 있다.

## 02-B. Lazy Pose 수치와 ±18% 해석

### 만점 요소

- Update median `0.723→0.177/0.172ms`, 약 `-75.5/-76.2%`.
- 개선 분모는 전체 Frame/FPS가 아니라 Update scope다.
- GPU `0.781→0.903/0.782ms`, Draw `488→488/485`로 큰 동반 감소가 없었다.
- 동일 코드 Frame 실행 간 약 `±18%` 변동 때문에 단일 run 전체 Frame 개선율을 폐기했다.

### 60초 모범답안

> Lazy Pose는 화면 밖 캐릭터까지 Update에서 중복 계산하던 Pose를 실제 bone upload나 질의 시점에만 평가하도록 바꾼 사례입니다. 동일 Release replay에서 Update median이 `0.723ms`에서 `0.177/0.172ms`, 약 `75.5~76.2%` 줄었습니다. GPU median은 `0.781→0.903/0.782ms`, Draw는 `488→488/485`여서 CPU 개선과 같은 큰 동반 감소가 없었고, 화면을 덜 그린 것이 아니라 CPU의 중복 Pose 평가를 제거한 효과로 분리했습니다. 다만 동일 코드 전체 Frame 실행도 약 `±18%` 흔들렸으므로 이 수치를 전체 FPS `+75%`라고 주장하지 않고 Update scope 개선으로만 기록했습니다.

### 압박 경계

GPU와 Draw를 “완전 불변”이라고 단정하지 않는다. 정확한 표현은 **CPU만큼 크게 함께 줄지 않았다**이다.

근거: [CONQUEST 02](CONQUEST_02_PERFORMANCE_NUMBERS.md), [CONQUEST 07](CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md)

---

# 03. Engine 구조 · 계층 경계

## 03-A. 누가 truth를 소유하는가

### 만점 요소

- Shared/GameSim은 결정론 규칙과 데이터 계약을 가진다.
- Server가 위치·피해·쿨다운·경제를 최종 확정한다.
- Engine은 제품을 모르는 Frame/ECS/Job/RHI/Renderer 능력이다.
- Client는 입력·보간·Animation·FX·UI, Tool은 cook·저작·검증을 가진다.

### 60초 모범답안

> Winters는 기능 이름보다 누가 최종 truth를 소유하는지로 계층을 나눴습니다. Shared/GameSim은 결정론 규칙과 데이터 계약을 제공하고, Server가 30Hz에서 위치·피해·쿨다운·사망을 최종 확정합니다. Client는 입력을 GameCommand로 보내고 돌아온 Snapshot/Event를 보간·Animation·FX·UI로 표현하며, Engine은 특정 게임을 모르는 Frame·ECS·Job·RHI·Renderer 기반을 제공합니다. Tool과 Editor는 데이터를 저작·검증·cook하지만 편집 중 상태 자체가 runtime truth는 아닙니다.

### 압박 경계

Client가 GameSim library를 링크해도 authoritative owner가 되는 것은 아니다.

## 03-B. 빌드 강제와 283/173/0

### 만점 요소

- 프로젝트 분리와 `IWintersApp` dependency inversion을 말한다.
- Shared 위반은 PreBuild lint가 exit 1로 빌드를 막는다.
- Engine source-scope `283개`의 제품 직접 include `0건`.
- Client/Public `173개`의 DX11 concrete 노출 `0건`; 완전 링크 독립은 아니라고 제한한다.

### 60초 모범답안

> 경계는 문서 권고만이 아니라 DLL/static library/application 프로젝트 그래프와 PreBuild lint로 강제했습니다. Shared가 Engine·DX·제품 경로를 직접 include하면 `Check-SharedBoundary.ps1`이 exit 1로 빌드를 실패시킵니다. 2026-07-19 정적 감사에서 Engine 소유 h/hpp/cpp/inl `283개`의 Client·Server·Shared 직접 include는 `0건`, Client/Public `173개`의 `ID3D11*`와 `D3D11_*` 공개 노출도 `0건`이었습니다. 다만 이 숫자는 해당 source scope의 정적 감사이며, Shared `World`가 아직 Engine `CWorld` alias이고 Engine UI에 LoL 어휘가 남아 있어 완전한 링크·semantic 독립이라고 말하지 않습니다.

### 압박 경계

`283/173`은 저장소 전체 파일 수가 아니라 명시한 확장자와 디렉터리 범위다.

근거: [CONQUEST 03](CONQUEST_03_ENGINE_ARCHITECTURE_BOUNDARY.md)

---

# 04. ECS · EntityHandle

## 04-A. sparse · dense · data

### 만점 요소

- sparse는 Entity index에서 dense 위치를 찾는 역색인이다.
- dense는 실제 보유 Entity를 연속 저장한다.
- data는 dense와 같은 순서로 Component 값을 저장한다.
- 삭제는 마지막 원소와 swap-remove하고 sparse mapping을 고친다.

### 60초 모범답안

> ComponentStore는 `sparse`, `dense`, `data` 세 배열을 사용합니다. Entity index로 sparse를 조회하면 dense의 위치를 O(1)에 찾고, dense와 data는 같은 순서로 Entity와 Component를 연속 저장해 순회 locality를 얻습니다. 삭제할 때 중간을 전부 당기지 않고 마지막 원소를 빈자리에 옮기는 swap-remove를 사용한 뒤, 옮겨진 Entity의 sparse 위치만 수정합니다. 그래서 조회와 삭제는 빠르지만 dense 순서가 안정적이라는 보장은 없으므로 결정론이 필요한 곳은 별도 정렬 기준을 사용합니다.

### 압박 경계

O(1)은 자료구조 복잡도이지 ECS 전환으로 Frame이 몇 % 빨라졌다는 실측이 아니다.

## 04-B. index 재사용과 generation handle

### 만점 요소

- index만 저장하면 삭제 후 같은 slot의 새 Entity를 옛 참조가 가리킬 수 있다.
- handle은 32-bit index + 32-bit generation이다.
- 삭제·재사용 때 generation이 바뀌어 stale handle을 거절한다.
- S018 GameRoom projectile probe의 실제 재사용 검증과 성능 미측정 경계를 말한다.

### 60초 모범답안

> Entity index만 오래 저장하면 Entity 7이 삭제된 뒤 같은 slot에 새 Entity가 생겼을 때 옛 투사체가 전혀 다른 대상을 7번이라고 오인할 수 있습니다. Winters의 `EntityHandle`은 32-bit index와 32-bit generation을 64-bit에 묶고, slot 삭제와 재사용 때 generation을 바꿉니다. 따라서 저장된 `(7,1)`과 현재 `(7,3)`이 다르면 stale reference로 거절합니다. S018 GameRoom 투사체 probe에서도 같은 EntityID가 재사용돼도 이전 source/target handle이 무효가 되는 것을 확인했지만, 이 결과를 ECS 성능 향상률로 바꾸어 말하지는 않습니다.

### 압박 경계

legacy `EntityID` API가 전부 제거된 것은 아니며 CommandBuffer의 production `Flush()` 연결도 미확인이다.

근거: [CONQUEST 04](CONQUEST_04_ECS_ENTITY_HANDLE.md)

---

# 05. 객체 수명 · 소유권 · 메모리

## 05-A. unique/shared/raw/handle 선택

### 만점 요소

- 단일 owner는 `unique_ptr` 또는 값 객체다.
- 마지막 사용자가 달라지는 cache/IO session만 `shared_ptr`이다.
- raw pointer는 짧은 non-owning observer다.
- 오래 저장되는 Entity/RHI 참조는 generation handle, hot path는 pool/scratch다.

### 60초 모범답안

> 포인터 종류가 아니라 수명 질문으로 나눴습니다. Engine manager와 current Scene처럼 owner가 하나면 `unique_ptr`, cache와 renderer가 함께 보관하는 Model이나 pending IO가 남는 Session처럼 마지막 사용자가 달라지면 `shared_ptr`를 사용했습니다. raw pointer는 파괴 권한이 없는 짧은 관찰에만 쓰고, 오래 저장되는 Entity와 RHI resource는 주소 대신 index+generation handle로 stale 접근을 검출했습니다. 반복 hot path에는 refcount와 allocation을 넣기보다 free-list, object pool, thread-local scratch를 사용했습니다.

### 압박 경계

`shared_ptr` control block의 refcount가 thread-safe여도 공유 객체 내부 상태가 자동으로 thread-safe인 것은 아니다.

## 05-B. producer-first shutdown과 가짜 async

### 만점 요소

- 새 callback/job 진입을 먼저 막는다.
- 이미 들어온 작업과 counter/future를 drain하고 worker를 join한다.
- worker가 사용할 manager/Scene/resource를 그 뒤에 파괴하고 RHI Device는 마지막에 내린다.
- 버린 `std::async` future 소멸자가 기다려 사실상 동기가 된 사건과 현재 future 소유를 말한다.

### 60초 모범답안

> 비동기 종료의 핵심은 consumer를 지우기 전에 producer를 닫는 것입니다. 먼저 새 callback과 job 진입을 막고, in-flight counter와 pending future를 drain한 뒤 worker를 join해야 합니다. 그 다음 Scene·UI·resource cache·shader를 내리고 마지막에 RHI Device와 Window를 파괴해야 worker나 GPU resource가 이미 죽은 owner를 보지 않습니다. 과거에는 `std::async(std::launch::async, ...)`의 반환 future를 버려 임시 future 소멸자가 완료까지 기다리면서 가짜 async가 됐고, 현재 HTTP client는 pending future를 소유하고 소멸 시 전부 wait합니다. 다만 current Scene보다 cache clear가 먼저인 세부 계약은 아직 정리할 부채입니다.

### 압박 경계

S024의 private growth `2.902/2.594MiB`, steady handle delta `9/9`는 headless GameRoom 범위이며 Client/GPU 전체 zero-leak 증거가 아니다.

근거: [CONQUEST 05](CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md)

---

# 06. JobSystem · Scheduler

## 06-A. 제출부터 완료 대기까지

### 만점 요소

- worker는 매 Frame 만들지 않고 startup의 persistent pool이다.
- 외부/main submit은 global queue, worker submit은 local Chase–Lev bottom이다.
- worker는 local pop → global → 다른 worker top steal 순으로 일을 찾는다.
- 완료 counter 감소와 wait/help 또는 Fiber suspend/resume로 join한다.

### 60초 모범답안

> Winters JobSystem은 Frame마다 thread를 생성하지 않고 시작 시 만든 persistent worker pool을 재사용합니다. Main이나 외부 thread가 제출한 Job은 global queue로 가고, worker가 만든 자식 Job은 자기 Chase–Lev deque의 bottom에 넣습니다. Worker는 자기 local pop, global queue, 다른 worker의 top steal 순으로 일을 찾고, 실행이 끝나면 공유 completion counter를 감소시킵니다. 기다리는 쪽은 상황에 따라 다른 일을 돕거나 Fiber를 suspend했다가 counter가 0이 되면 resume합니다. 이 구조가 CPU 작업을 나누는 장치이지 GPU 제출이나 gameplay truth 자체를 대신하는 것은 아닙니다.

### 압박 경계

개별 queue·atomic·cache 비용을 항목별로 각각 microbenchmark한 수치는 없다.

## 06-B. +25.4%인데 제품 speedup이 아닌 이유

### 만점 요소

- `439,389→550,902 jobs/s(+25.4%)`는 합성 pure-worker throughput이다.
- correctness는 100,000-job fan-out과 100,000회 owner/thief 경합 오류 0이다.
- 실제 Client Scheduler는 `2 jobs/frame`, median `0.0675ms`, p95 `0.1006ms`, Frame 변동 `±18%`였다.
- Server는 pool/lifecycle/startup 2-job probe만 있고 GameRoom `Submit/Wait 0곳`이다.

### 60초 모범답안

> 합성 benchmark에서는 pure-worker 처리량이 `439,389→550,902 jobs/s`, 산술상 `25.4%` 증가했고 100,000-job fan-out과 100,000회 owner/thief 경합에서 누락·중복 0을 확인했습니다. 하지만 이것은 대량 Job throughput이지 LoL 한 Frame의 latency 개선률이 아닙니다. 실제 Client Scheduler는 parallel batch가 `0→1/frame`, `2 jobs/frame`까지 발화했지만 전체 Scheduler scope가 median `0.0675ms`, p95 `0.1006ms`였고 Frame은 실행 간 약 `±18%` 흔들려 개선을 분리해 입증하지 못했습니다. Server도 worker pool과 startup probe까지만 있고 production GameRoom의 `Submit/Wait`는 0곳이므로, 충분히 큰 immutable workload와 결정적 merge가 생길 때만 채택하는 상태입니다.

### 압박 경계

“병렬화 실패”보다 **core 구현·정확성 검증 후 작은 제품 workload의 채택을 보류했다**가 정확하다.

근거: [CONQUEST 06](CONQUEST_06_JOBSYSTEM_SCHEDULER.md)

---

# 07. Renderer · RHI · GPU

## 07-A. Renderer · RHI · backend 책임

### 만점 요소

- Renderer는 무엇을 어떤 pass/shader/resource로 그릴지 결정한다.
- RHI는 buffer/texture/pipeline/draw를 backend 공통 계약으로 표현한다.
- DX11/DX12 backend가 실제 API 명령으로 번역한다.
- 상위 계층은 native pointer 대신 strong generational handle과 snapshot/view data를 사용한다.

### 60초 모범답안

> Renderer는 장면에서 무엇을 어떤 순서와 shader로 그릴지 정하는 감독이고, RHI는 buffer·texture·pipeline·command list·draw를 DX11/DX12 공통 언어로 표현하는 경계입니다. DX11과 DX12 backend는 그 공통 명령을 실제 API 호출, resource table, frame/fence 수명으로 번역합니다. 상위 계층에는 `ID3D11*` 대신 type-tagged 64-bit index+generation handle과 `RenderWorldSnapshot`을 전달해 backend 누출과 stale resource 접근을 줄였습니다. LoL의 실제 production 기본 화면은 여전히 DX11 forward renderer입니다.

### 압박 경계

RHI가 존재한다는 사실만으로 FPS가 오르거나 모든 backend가 동등해지는 것은 아니다.

## 07-B. DX12 범위와 Lazy Pose의 CPU/GPU 분리

### 만점 요소

- DX12에는 2-frame allocator/fence, descriptor heap, draw와 static SceneRenderer가 있다.
- generic Dispatch/Transition/RenderPass, skinned/FX/debug snapshot 소비와 visual parity가 남았다.
- strict backend identity도 현재 smoke로 입증되지 않았다.
- Lazy Pose Update와 GPU/Draw 실제 수치를 정확히 말한다.

### 60초 모범답안

> DX12 backend에는 2-frame command allocator/fence, back-buffer transition, `1,024` SRV와 `256` sampler heap, pipeline/bind/draw와 정적 메시 공용 SceneRenderer가 있습니다. 하지만 generic `Dispatch`와 resource `TransitionResource`, 일반 render pass는 no-op이고, 공용 snapshot도 static mesh만 소비해 skinned 캐릭터·FX·debug와 production stylized visual parity가 남았습니다. 현재 smoke도 실제 `--rhi=dx12` 선택과 pixel parity를 strict하게 증명하지 못하므로 완성된 DX12 port라고 말하지 않습니다. 별도 CPU 최적화인 Lazy Pose는 Update `0.723→0.177/0.172ms`였고 GPU `0.781→0.903/0.782ms`, Draw `488→488/485`여서 CPU animation 중복 제거로 분리했습니다.

### 압박 경계

기준선 CPU `1.686ms`, GPU `0.781ms`, `488 draws`는 한 6,000-frame DX11 replay의 진단 표본이지 DX12 우위 증거가 아니다.

근거: [CONQUEST 07](CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md)

---

# 08. Resource · Asset Pipeline

## 08-A. FBX에서 GPU까지

### 만점 요소

- FBX/GLB는 Assimp offline converter에서 import·validate한다.
- runtime 전용 `.wmesh/.wskel/.wanim/.wmat`로 cook한다.
- 16-byte versioned header, bounds/layout, skeleton hash/bone count를 검사한다.
- loader/cache가 CPU object를 만들고 owner thread가 GPU buffer/texture를 upload한다.

### 60초 모범답안

> 사람이 편집하는 FBX/GLB를 게임 실행 중 Assimp로 무겁게 해석하지 않고 offline converter에서 import와 검증을 수행합니다. 그 결과를 `.wmesh`, `.wskel`, `.wanim`, `.wmat`의 runtime 전용 binary로 cook하고, 각 파일은 16-byte versioned header와 크기·상한·layout 계약을 가집니다. loader는 skeleton hash와 bone count, vertex stride/offset 같은 교차 계약을 확인해 CPU object와 cache를 만들고, RHI owner thread가 GPU buffer와 texture를 생성합니다. 이렇게 authoring format의 복잡성과 runtime 신뢰 경계를 분리했습니다.

### 압박 경계

완전한 async IO/GPU upload budget과 완전한 RHI-neutral resource 생성은 아직 남아 있다.

## 08-B. 48.1배와 3.15배의 정확한 분모

### 만점 요소

- source FBX `60,002,668B`.
- geometry-only `.wmesh 1,248,418B`, 약 `48.1배`.
- skeleton+material+68 animation cooked set `19,058,750B`, 약 `3.15배`, texture 제외.
- 27종 FAIL 0은 2026-04 보존 범위이며 현재 전수 성공이 아니다.

### 60초 모범답안

> `48.1배`는 Irelia source FBX `60,002,668B`를 geometry-only `.wmesh 1,248,418B`와 비교한 값입니다. 반면 `3.15배`는 같은 source를 skeleton·material·68개 animation까지 포함한 cooked set `19,058,750B`와 비교한 값이고 texture는 제외돼 있습니다. 따라서 `60MB 모델 전체를 1.2MB로 48배 압축했다`고 말하면 비교 대상이 달라져 틀립니다. 2026-04 당시 FBX/GLB 27종 batch FAIL 0도 기록했지만 현재 모든 asset과 script mode가 전수 성공한다는 주장으로 넓히지 않습니다.

### 압박 경계

파일 크기 감소와 runtime loading/frame 성능 개선은 별도 실측 문제다.

근거: [CONQUEST 08](CONQUEST_08_RESOURCE_ASSET_PIPELINE.md)

---

# 09. UI · Tool · Editor

## 09-A. 세 책임과 저장 권한

### 만점 요소

- Runtime UI는 플레이어에게 이미 확정된 결과를 보여 준다.
- Tool은 개발자가 실행 중 상태를 관찰하거나 제한된 session command를 보낸다.
- Editor는 게임 밖에서 영속 document를 만든다.
- authority와 persistence를 Observer/Session/Server Command/File Authoring으로 구분한다.

### 60초 모범답안

> Runtime UI는 플레이어에게 HP·쿨다운·미니맵처럼 이미 확정된 상태를 보여 주는 shipping presentation입니다. Tool은 Profiler처럼 보기만 하거나, local session 값을 조정하거나, Server에 typed command를 보내는 개발용 표면입니다. Editor는 게임 밖에서 Stage·NavGrid·World Cell 같은 영속 document를 만들고 검증·저장합니다. 같은 ImGui를 써도 `Apply`가 Client 임시값인지 Server session command인지 canonical file 저장인지가 다르므로 authority와 persistence를 먼저 표시해야 합니다.

### 압박 경계

UI나 Tool의 slider가 값을 바꾼다고 authoritative truth를 직접 소유하는 것은 아니다.

## 09-B. RHI-neutral이 아닌 이유와 구현 경계

### 만점 요소

- Client view state → Engine의 현재 DX11 전용 quad + DX11/DX12 ImGui + Lua hybrid다.
- `IRHIDevice*`를 받더라도 quad/UI texture와 Lua 일부가 DX11 native handle에 묶였다.
- WFX `13/112/452`는 2026-07-12 production audit, 현재 `143/508`은 inventory/parse 범위다.
- LoL editor는 undo·pair atomic save, Elden editor는 viewport/gizmo/ray-pick이 남았다.

### 60초 모범답안

> Client가 Server 복제 상태를 HUD view state로 만들고 Engine이 그리지만, 현재 UI는 완전한 RHI-neutral 구조가 아니라 전환기 hybrid입니다. `CUIRenderer`는 `IRHIDevice*`를 받지만 quad와 일부 texture/Lua 경로는 DX11 native resource에 묶여 있고, ImGui layer만 DX11/DX12 backend를 모두 지원합니다. WFX는 2026-07-12 production audit에서 13개 챔피언·112 effect·452 emitter block을 확인했고, 현재 143 JSON·508 emitter는 존재와 parse inventory이지 새 31개의 production cue 연결 완료 수치가 아닙니다. LoL editor는 실제 Stage/NavGrid 편집이 있지만 undo와 두 파일 원자 저장이 없고, Elden editor는 transaction/validator가 있지만 viewport preview·gizmo·ray-pick이 deferred입니다.

### 압박 경계

독립 editor executable 2개가 있다는 것과 production authoring workflow가 완성됐다는 것은 다르다.

근거: [CONQUEST 09](CONQUEST_09_UI_TOOLS_EDITOR.md)

---

# 10. Server Authority · GameSim

## 10-A. Q 입력에서 Client FX까지

### 만점 요소

- Player/Bot은 `CastSkill GameCommand`만 만든다.
- Server가 sequence·생존·CC·cooldown·resource·range·stage를 검증한다.
- GameSim이 damage/cooldown/death를 확정한다.
- Snapshot은 지속 상태, Event cue는 순간 사실이며 Client는 animation/FX/UI만 재생한다.

### 60초 모범답안

> 플레이어나 Bot이 Q를 선택하면 HP를 직접 깎지 않고 `CastSkill` GameCommand를 만듭니다. Server ingress가 sequence와 accepted tick을 정리하고 같은 CommandExecutor에서 생존 여부, 침묵·기절, cooldown, mana, 사거리, skill stage를 검증합니다. 통과한 명령만 30Hz GameSim의 projectile·DamageQueue·Death 순서에서 피해와 쿨다운을 확정합니다. 그 뒤 지속 상태는 Snapshot으로, 한 번 재생할 스킬·충돌 사실은 Event cue로 보내고 Client는 보간·Animation·WFX·UI로 표현합니다. Bot도 같은 관문을 통과하므로 두 번째 truth 경로가 없습니다.

### 압박 경계

Client의 약한 prediction은 반응성을 위한 임시 표시이며 다음 Server Snapshot/Event에 수렴해야 한다.

## 10-B. S024와 Server 병렬화 판단

### 만점 요소

- 10-bot 54,000-tick A/B p99 `3.440/3.551ms`, 30Hz 예산 사용 약 `10.7%`, headroom 약 `89%`.
- max `40.926/22.644ms`, deadline miss `6/0`도 함께 말한다.
- 현재 GameRoom은 single-writer serial, Server JobSystem은 startup probe까지만이다.
- AI decision, path query, broad phase, immutable encode를 private output+stable merge 후보로 든다.

### 60초 모범답안

> 과거 Release 10-bot GameRoom을 run당 54,000 tick 실행했을 때 p99가 `3.440/3.551ms`로 33.333ms 예산의 약 `10.3/10.7%`, 즉 p99 headroom 약 `89%`였습니다. 다만 max는 `40.926/22.644ms`, deadline miss는 `6/0`이어서 outlier가 전혀 없었다고 말하지 않습니다. 현재 Server JobSystem은 process startup의 pool/lifecycle과 2-job probe까지만 있고 GameRoom `Submit/Wait`는 없어서 authoritative tick은 single-writer serial입니다. 다음 후보는 immutable TickView를 읽는 Bot AI decision, 독립 path query, spatial candidate, replication encode이며 worker-local 결과를 stable key로 정렬해 owner가 기존 직렬 apply phase에 commit해야 합니다.

### 압박 경계

S024는 30분 simulation-time의 accelerated headless v4 검증이며 socket/IOCP fanout과 현재 v5 재실행을 증명하지 않는다.

근거: [CONQUEST 10](CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md)

---

# 11. Network · Replication

## 11-A. TCP/UDP · Snapshot/Event · reliability lane

### 만점 요소

- TCP/UDP는 바이트 운반 방법, replication은 무엇을 보낼지의 문제다.
- Snapshot은 지속 상태, Event는 한 번 발생한 사실이다.
- Command/Event/Control은 ReliableOrdered다.
- Snapshot/Heartbeat는 UnreliableSequenced이며 최신 상태가 과거를 대체한다.

### 60초 모범답안

> TCP와 UDP는 바이트를 어떻게 옮길지 정하는 transport이고, Snapshot과 Event는 어떤 gameplay truth를 복제할지 정하는 application 계약입니다. Winters의 제품 기본선은 TCP IOCP이고 UDP v3는 handshake·fragment·ACK·재전송이 있는 개발 vertical slice입니다. 위치·HP처럼 계속 존재하는 현재 상태는 Snapshot, 피해 숫자나 FX 발화처럼 한 번 일어난 사실은 Event입니다. Command와 Event는 잃거나 순서가 바뀌면 의미가 깨져 `ReliableOrdered`, Snapshot은 tick 100보다 101이 최신 정답이라 `UnreliableSequenced` latest-wins를 사용합니다.

### 압박 경계

UDP는 post-handshake MAC/AEAD와 congestion pacing, WAN chaos gate가 남아 production 기본이 아니다.

## 11-B. full Snapshot과 payload diet 우선순위

### 만점 요소

- 현재 `EntitySnapshot 128 fields`, 수신자별 full Build, `deltaBaseTick=0`, AOI 미반영이다.
- 2026-07-13 replay v1 1,786개 표본 p95 `19,808B`, 약 `18 datagrams`다.
- encode Job은 CPU만 줄이고 20KB wire payload는 그대로 둔다.
- debug field 분리 → AOI → quantization/change mask/delta → immutable encode Job 순서다.

### 60초 모범답안

> 현재 Snapshot은 `EntitySnapshot 128 fields`를 가진 full 상태이고, `deltaBaseTick=0`이며 recipient마다 World를 다시 순회해 Build합니다. 팀 시야/AOI와 공통 immutable world frame도 아직 적용되지 않았습니다. 과거 2026-07-13 replay v1 1,786개 표본에서는 Snapshot p95가 `19,808B`로 1,144B fragment data 기준 약 18 datagram이었습니다. encode를 worker로 두 배 빠르게 해도 20KB packet은 여전히 20KB이므로 production에서 AI debug telemetry를 분리하고 AOI, quantization/change mask, delta로 wire와 CPU 반복을 먼저 줄여야 합니다. 그 뒤 tick owner가 immutable replication frame을 한 번 만들고 client별 filter/encode만 JobSystem에 올리는 순서가 맞습니다.

### 압박 경계

`19.8KB`는 현재 HEAD payload가 아니라 날짜가 붙은 과거 replay 표본이다.

근거: [CONQUEST 11](CONQUEST_11_NETWORK_REPLICATION.md)

---

# 12. Determinism · Replay

## 12-A. same seed만으로 부족한 이유

### 만점 요소

- fixed Tick으로 시간 진행을 고정한다.
- RNG state와 호출 순서를 고정·저장한다.
- command/entity/system 순회와 병렬 merge 순서를 안정적으로 정렬한다.
- Replay stream과 World keyframe은 서로 다른 관측 범위다.

### 60초 모범답안

> 같은 seed는 난수의 시작점 하나만 같게 할 뿐 자동으로 결정론을 만들지 않습니다. 어떤 Entity가 먼저 RNG를 소비하는지, command와 system이 어떤 순서로 적용되는지, float와 worker 결과를 어떤 순서로 merge하는지가 달라지면 결과도 달라질 수 있습니다. Winters는 시간을 30Hz fixed Tick으로, 난수를 keyframe에 state를 저장할 수 있는 RNG로, Entity와 command 순회를 stable ID 순서로 고정했습니다. 검증도 Snapshot/Event/Command의 외부 Replay stream과 ECS·RNG·NetId를 가진 내부 World keyframe을 따로 hash해 보이는 결과와 숨은 상태를 모두 봅니다.

### 압박 경계

같은 host/build의 historical A/B이며 compiler·CPU·platform을 가로지르는 bitwise determinism까지 증명하지 않았다.

## 12-B. padding drift 문제 해결 순서

### 만점 요소

- Replay hash는 같고 raw World hash만 달라 gameplay divergence가 아님을 좁혔다.
- byte diff를 component offset에 매핑해 초기 `393B`, 잔여 `26B`를 찾았다.
- implicit padding을 explicit zero-reserved field와 ABI assertion, version bump로 바꿨다.
- historical v4 54,000-tick×2의 Replay/World/final SHA 일치로 닫았다.

### 60초 모범답안

> A/B에서 Replay stream hash는 같은데 raw World keyframe hash만 달라 먼저 gameplay 결과가 아니라 내부 표현 문제로 범위를 좁혔습니다. keyframe byte diff를 component와 offset에 매핑해 처음 `393B`, 수정 후 남은 `26B`가 C++ implicit padding에서 나온다는 것을 찾았습니다. 의미 없는 padding도 raw restore artifact와 bit-exact regression에서는 noise가 되므로 explicit zero-reserved field로 만들고 `sizeof/offsetof` ABI assertion과 keyframe version bump를 추가했습니다. 당시 v4 Release 10-bot을 54,000 tick씩 두 번 실행해 run당 Replay `143,018 records`, Replay/World hash와 final SHA-256 일치로 다시 닫았습니다.

### 압박 경계

장기 근거는 historical keyframe v4이고 현재 source는 v5라 current 54,000-tick 재검증 전이다.

근거: [CONQUEST 12](CONQUEST_12_DETERMINISM_REPLAY.md)

---

# 13. AI · Navigation · Movement

## 13-A. 판단·경로·실제 이동의 분리

### 만점 요소

- AI는 무엇을 할지, Navigation은 길, Movement는 이번 Tick의 실제 변위를 결정한다.
- Perception → Retreat/Fight/Farm/Siege → RuleBased/PlayerLike/profile/combo 흐름이다.
- Bot은 World를 직접 쓰지 않고 GameCommand를 만든다.
- executor → NavGrid/A* → MoveSystem → Snapshot/Event 순으로 간다.

### 60초 모범답안

> AI는 무엇을 할지 결정하고, Navigation은 목표까지의 waypoint를 계산하며, Movement는 그 waypoint를 따라 이번 Tick에 Transform을 실제로 얼마나 바꿀지 실행합니다. Bot은 Perception에서 보이는 상태를 모아 Retreat·Fight·Farm·Siege Utility를 비교하고 RuleBased/PlayerLike brain과 champion profile/combo로 행동을 구체화합니다. 결과는 HP나 위치 직접 쓰기가 아니라 플레이어와 같은 Move·Attack·Skill·Recall GameCommand입니다. authoritative executor가 검증한 뒤 필요하면 NavGrid direct/A* 경로를 만들고 MoveSystem이 적용하며 Snapshot/Event로 Client에 복제합니다.

### 압박 경계

현재 LoL production bot은 Utility/RuleBased/PlayerLike이며 과거 Engine의 MCTS/BT를 현재 제품 경로라고 말하지 않는다.

## 13-B. 세 번의 stuck과 goal progress

### 만점 요소

- tick `16,920`과 `41,190`에서 Retreat dead-end를 재현했다.
- 180도 회피는 첫 위치만 우회했고, displacement 방식은 tick `18,210`의 미세 진동을 진행으로 오판했다.
- waypoint까지 best distance가 누적 `5cm` 이상 줄어야 progress로 인정했다.
- Retreat `3초=90 tick` 무진전이면 기존 안전 행동 Recall로 복구하고 historical v4 `10/10 active`를 확인했다.

### 60초 모범답안

> 54,000-tick soak에서 tick `16,920`과 `41,190`에 Retreat 봇이 active path를 가진 채 dead-end에 멈췄습니다. 회피 각도를 180도까지 늘리니 첫 지점은 통과했지만 다른 지점에서 다시 실패했고, 단순 좌표 변화 counter는 tick `18,210`의 벽 주변 미세 진동도 이동이라고 오판했습니다. 그래서 현재 waypoint까지 기록한 best distance가 누적 `5cm` 이상 줄어야 실제 progress로 인정하도록 기준을 바꿨습니다. Retreat 상태에서 `3초`, 즉 30Hz 기준 `90 tick` 동안 진전이 없으면 기존 안전 행동인 Recall로 복구했고, historical v4 Release A/B에서 command-active `10/10`, inactive `0`을 확인했습니다.

### 압박 경계

`5cm/3초`는 보존 A/B를 통과한 현재 threshold이지 모든 map·속도·crowd에서 수학적으로 최적인 값은 아니다.

근거: [CONQUEST 13](CONQUEST_13_AI_NAVIGATION_MOVEMENT.md)

---

# 14. 실제 말하기 운영

## 14.1 첫 회차

```text
질문을 본다
→ 30~90초 답한다
→ 본질/흐름/수치/경계를 각각 1점으로 채점한다
→ 해당 답안 키만 읽는다
→ 30초 교정 답변을 다시 말한다
```

## 14.2 재시험

- 같은 날 바로 맞힌 답은 `PASSED`가 아니라 임시 통과다.
- `48시간 뒤` 자료 없이 다시 답해 `7/8` 이상이면 도메인을 `MASTERED` 후보로 올린다.
- 숫자는 단독으로 외우지 않고 항상 **분모와 과장 금지선**을 붙인다.

예:

```text
0.0675ms
→ Client Scheduler 전체 scope median
→ 개별 atomic 비용이 아님
→ 그래서 작은 Job의 Frame speedup을 입증하지 못함
```

## 14.3 이력서 환전 규칙

구두로 설명하지 못하는 숫자는 이력서에 넣지 않는다. 이력서 bullet 하나는 다음 네 문장을 말할 수 있을 때만 채택한다.

```text
왜 만들었는가?
어떻게 구현했는가?
어떤 조건에서 무엇을 측정했는가?
무엇을 아직 주장하지 않는가?
```

