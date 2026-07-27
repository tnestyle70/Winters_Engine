# Winters Engine 최종 면접 플레이북

> 목표: 13개 도메인을 외운 문장이 아니라 **내가 겪은 문제·선택·수치·한계**로 설명한다.
>
> 기준일: 2026-07-19
>
> 상태: `ORAL_VERIFY_PENDING` — 코드·문서·보존 실측 감사와 답변 작성은 끝났고, 본인 말하기 검증이 남아 있다.
>
> 이번 세션 범위: 문서 통합과 현재 파일 범위 정적 재감사. 소스 수정·빌드·실행·새 프로파일링은 하지 않았다.

---

# 0. 이 문서의 사용법

긴 문장을 통째로 외우지 않는다. 모든 답변을 다음 네 칸으로 말한다.

```text
결론   : 무엇을 만들거나 판단했는가?
근거   : 어떤 흐름과 수치로 확인했는가?
판단   : 그래서 무엇을 채택하거나 버렸는가?
경계   : 그 수치가 증명하지 않는 것은 무엇인가?
```

예를 들어 JobSystem은 이렇게 답한다.

> persistent worker pool과 Chase–Lev work stealing을 구현했습니다. 100,000회 마지막 원소 경합에서
> 누락·중복 0과 합성 처리량 +25.4%를 확인했지만, 실제 LoL Scheduler 대상은 median 0.0675ms에
> 불과했습니다. 따라서 작은 system을 무조건 job으로 만들지 않고 큰 immutable workload만 후보로
> 삼았습니다. +25.4%는 합성 pure-worker 수치이며 LoL FPS 개선률은 아닙니다.

이 네 문장을 자연스럽게 말할 수 있으면 숫자를 단순 암기한 것이 아니라 경험으로 소유한 것이다.

---

# 1. Winters 전체를 한 장으로 보기

```mermaid
flowchart LR
    I["Client Input"] --> C["GameCommand"]
    C --> S["Server 30Hz GameRoom"]
    S --> G["Shared GameSim<br/>이동·피해·쿨다운 확정"]
    G --> R["Snapshot / Event"]
    R --> V["Client Visual State"]
    V --> E["Engine<br/>Frame·ECS·RHI·Renderer·UI"]
    E --> GPU["GPU"]

    J["JobSystem"] -. "CPU workload만 보조" .-> E
    J -. "현재 startup lifecycle까지만" .-> S
    A["Offline Asset Cook"] --> E
    T["Replay / Keyframe / Profiler"] -. "검증" .-> S
    T -. "검증" .-> E
```

가장 중요한 문장은 이것이다.

> Client가 요청하고, Server가 게임의 정답을 만들고, Client와 Engine이 그 정답을 화면으로 표현한다.

JobSystem은 이 흐름을 대신하지 않는다. CPU 계산을 worker에게 나누는 실행 장치다. GPU 제출도 Renderer와
RHI의 별도 책임이다.

---

# 2. 13개 도메인 정복 카드

## 2.1 Frame · Tick · Game Loop

### 가장 쉬운 본질

- Frame은 Client가 화면 한 장을 만드는 반복 단위다.
- Tick은 Server가 게임 세계의 정답을 한 번 갱신하는 반복 단위다.
- Winters Server는 30Hz이므로 tick 예산은 `1000 / 30 = 33.333ms`다.

### 실제 흐름

```text
Client Frame : input → network apply → update → render data → draw → present
Server Tick  : command drain → validation → GameSim → Snapshot/Event → replay
```

### 대표 수치와 판단

- 60FPS 예산은 `16.67ms`, 144FPS 예산은 `6.94ms`다.
- Server p99 `3.440/3.551ms`는 30Hz 예산의 약 `10.3/10.7%`다.
- 따라서 현재 서버의 단일 GameRoom tick은 p99 기준 병렬화가 급한 상태가 아니다.

### 면접 첫 답

> Client Frame은 화면 한 장을 만드는 단위이고 Server Tick은 게임의 진실을 한 번 확정하는 단위입니다.
> Winters는 서버를 30Hz, 즉 tick당 33.333ms 예산으로 운영하며, 입력 검증부터 GameSim과 복제까지 이
> 예산 안에서 끝나는지를 p95·p99로 봅니다.

### 과장 금지

- 높은 FPS와 Server tick 안정성을 같은 숫자로 말하지 않는다.
- accelerated 54,000-tick 실행을 wall-clock 30분 online soak라고 부르지 않는다.

## 2.2 성능 숫자를 읽는 법

### 가장 쉬운 본질

평균 하나만 보면 평소에는 빠르지만 가끔 멈추는 문제를 숨길 수 있다.

```text
median = 평소 중앙값
p95    = 느린 쪽 5%가 시작되는 경계
p99    = 느린 쪽 1%가 시작되는 경계
max    = 최악의 한 번
```

### Winters의 판정 순서

```text
같은 binary·replay·해상도·설정
→ warm-up
→ 여러 번 capture
→ median/p95/p99/max와 표본 수
→ CPU/GPU scope와 counter 분리
→ 결과가 실행 간 변동보다 큰지 확인
```

### 대표 사례

- Lazy Pose는 Update median `0.723→0.177ms`, `-75.5%`였다.
- 전체 frame은 실행에 따라 크게 흔들렸기 때문에 `-75.5%`를 전체 FPS 개선이라고 쓰지 않았다.
- Job Scheduler scope는 median `0.0675ms`, p95 `0.1006ms`라 고정비를 넘는 개선을 분리해 입증하지 못했다.

### 면접 첫 답

> 저는 개선율보다 먼저 측정 범위와 분모를 확인합니다. median으로 평소 비용을 보고 p95·p99·max로
> hitch를 확인하며, CPU와 GPU를 분리합니다. 그래서 Winters의 -75.5%는 전체 Frame이 아니라 Update
> scope라고 제한해서 기록했습니다.

### 과장 금지

- 한 번의 benchmark 차이를 일반 성능 향상으로 확정하지 않는다.
- throughput `jobs/s`를 latency `ms/frame`으로 바꾸어 말하지 않는다.

## 2.3 Engine 구조 · 계층 경계

### 가장 쉬운 본질

기능 이름보다 **누가 최종 결정을 소유하는가**로 계층을 나눴다.

| 계층 | 소유하는 것 |
|---|---|
| Shared/GameSim | 결정론 규칙과 데이터 계약 |
| Server | 위치·피해·쿨다운·경제의 최종 truth |
| Engine | Frame·ECS·Job·RHI·Renderer 같은 제품 무지의 실행 능력 |
| Client | 입력·보간·Animation·FX·UI |
| Tools | 변환·저작·검증 |

### 현재 정적 감사

- `Engine/Public`, `Engine/Private`, `Engine/Include`의 h/hpp/cpp/inl `283개`에서 제품 경로 직접 include `0건`.
- `Client/Public`의 같은 확장자 `173개`에서 `ID3D11*`/`D3D11_*` 노출 `0건`.
- Shared 경계는 PreBuild lint로 위반 시 빌드를 실패시키는 구조다.

### 면접 첫 답

> Winters는 gameplay truth와 presentation의 소유권으로 계층을 나눴습니다. Server와 Shared가 결과를
> 확정하고 Client와 Engine이 표현합니다. 현재 정적 감사에서 Engine 소유 source 283개는 제품 직접
> include 0건, Client/Public 173개는 DX11 concrete 노출 0건이었습니다.

### 과장 금지

- GameSim `World`가 아직 Engine `CWorld` alias이므로 링크 수준까지 완전히 독립됐다고 말하지 않는다.
- Engine UI에 Dragon/Baron 같은 LoL 어휘가 남은 semantic coupling도 숨기지 않는다.

## 2.4 ECS · EntityHandle

### 가장 쉬운 본질

ECS는 같은 종류의 데이터를 모아 순회하고, generation handle은 죽은 번호가 새 Entity를 잘못 가리키는
문제를 막는다.

```text
Entity 7, generation 1 : 살아 있음
삭제                    : generation 2, 죽음
같은 slot 재사용        : generation 3, 새 Entity
옛 handle (7,1)         : 현재 (7,3)과 달라 거절
```

### 구조

- ComponentStore는 `sparse / dense / data` 세 배열을 사용한다.
- `Has/Get`은 sparse index로 O(1)에 찾는다.
- 삭제는 dense 마지막 원소와 swap-remove한다.
- `EntityHandle`은 32-bit index와 32-bit generation을 64-bit에 묶는다.
- 홀수 generation은 live, 짝수는 free slot이다.

### 검증과 판단

- 실제 GameRoom 투사체 probe에서 같은 EntityID가 새 generation으로 재사용돼도 이전 source/target handle이
  무효가 되는 것을 확인했다.
- 성능 Before/After가 없으므로 “ECS로 몇 % 빨라졌다”가 아니라 **수명 안전성과 O(1) 조회 구조**를 말한다.

### 면접 첫 답

> sparse-set으로 Component를 연속 저장하고 index+generation EntityHandle로 stale reference를
> 거절했습니다. 같은 ID slot이 재사용돼도 generation이 달라 이전 투사체 참조가 새 대상을 가리키지
> 않는 것을 실제 GameRoom probe로 확인했습니다.

### 과장 금지

- CommandBuffer는 구현됐지만 production `Flush()` 연결은 현재 확인되지 않는다.
- legacy `EntityID` API가 모두 사라진 것은 아니다.

## 2.5 객체 수명 · 소유권 · 메모리

### 가장 쉬운 본질

메모리 관리의 질문은 `delete` 문법이 아니라 다음 다섯 개다.

```text
누가 소유하는가?
누가 보기만 하는가?
언제 파괴할 수 있는가?
어느 thread에서 파괴하는가?
반복 생성 대신 재사용할 것인가?
```

### Winters의 선택

- 단일 소유: `unique_ptr`과 값 객체.
- 마지막 사용자가 비동기로 달라지는 Model cache·IOCP Session: `shared_ptr`.
- 오래 저장되는 Entity/RHI 참조: generation handle.
- 반복 hot path: free-list, object pool, thread-local scratch.
- 종료: worker/loader/session을 먼저 drain하고 Scene/Renderer/RHI Device 순으로 파괴한다.

### 대표 수치

- 54,000-tick 두 run의 prepared→peak private growth는 `2.902/2.594MiB`.
- steady handle delta는 `9/9`.
- 이것은 headless GameRoom 범위에서 시간에 비례한 무한 증가가 관측되지 않았다는 근거다.

### 면접 첫 답

> hot Entity에는 shared_ptr refcount 비용을 넣지 않고 generation handle을 사용하고, 비동기 IOCP Session처럼
> 마지막 사용자가 달라지는 객체에만 shared ownership을 사용했습니다. 종료 시에는 callback과 worker를
> 먼저 drain해 observer가 owner보다 오래 사는 경로를 막았습니다.

### 과장 금지

- headless GameRoom 메모리 수치가 Client renderer와 GPU resource leak까지 증명하지 않는다.
- shared_ptr을 썼다는 사실만으로 thread safety가 생기지 않는다.

## 2.6 JobSystem · Scheduler · 병렬화 손익분기점

### 가장 쉬운 본질

worker는 매 Frame 생성하지 않는다. 시작할 때 만든 persistent pool이 job을 반복 처리한다.

```text
Main/외부 submit → global queue
worker submit     → 자기 Chase–Lev deque bottom
worker            → local pop → global → steal
완료              → counter 감소
기다리는 쪽       → wait/help 또는 fiber suspend/resume
```

### 구현·정확성 수치

- worker별 `4,096-slot` Chase–Lev deque.
- worker별 `64개` pooled Fiber.
- `100,000-job` fan-out 완료.
- `100,000회` owner/thief last-item 경합에서 누락·중복 `0`.
- 합성 pure-worker 처리량 `439,389→550,902 jobs/s`, 산술상 `+25.4%`.

### 실제 LoL 적용 결과

- Client Scheduler는 `MaxBatchSize 1→2`, parallel batch `0→1/frame`, `2 jobs/frame`과 non-main worker 실행을 확인했다.
- 대상 전체 Scheduler scope는 median `0.0675ms`, p95 `0.1006ms`였다.
- frame은 실행 간 약 `±18%` 흔들려 제품 개선을 분리해 입증하지 못했다.
- Server는 pool lifecycle과 2-job startup probe까지만 있으며 production GameRoom `Submit/Wait`는 `0곳`이다.

### 본질적 판단

```text
병렬 이득 ≈ 가장 긴 직렬 작업 시간 - 가장 긴 병렬 chunk 시간
실제 이득 = 병렬 이득 - submit/queue/atomic/wake/steal/cache/wait/join 고정비
```

작업 자체가 수십 μs라면 고정비와 load imbalance가 이득을 삼킨다. 한타라고 자동으로 빠른 것이 아니라
**그 Frame에 서로 독립적이고 충분히 큰 CPU 작업이 실제로 생겼는지**를 측정해야 한다.

### 면접 첫 답

> JobSystem core와 correctness는 구현했지만 작은 job의 제품 speedup은 실패가 아니라 채택하지 않은
> 결과입니다. 실제 Scheduler가 median 0.0675ms라 분할 고정비를 이길 여지가 작았고, 큰 immutable
> workload만 후보로 삼는 기준을 세웠습니다.

### 과장 금지

- `+25.4%`는 통제된 LoL FPS 개선률이 아니다.
- queue·atomic·cache 비용을 항목별로 각각 측정한 값은 없다.
- Server GameRoom 병렬화 완료라고 말하지 않는다.

## 2.7 Renderer · RHI · GPU 파이프라인

### 가장 쉬운 본질

Renderer는 무엇을 그릴지 정하고, RHI는 그 명령을 backend 공통 언어로 표현하며, DX11/DX12 backend가
실제 API로 번역한다.

```text
Snapshot/View data
→ Renderer가 pass·shader·resource 결정
→ RHI command
→ DX11 또는 DX12 backend
→ GPU queue
→ 화면
```

### 현재 구현 범위

- LoL production 기본 경로는 DX11 포워드 렌더러다.
- RHI와 DX12 device/backend, 정적 메시 공용 SceneRenderer는 점진 이관 경로다.
- DX11 skinned bone palette는 `1,024 × 64B = 65,536B` StructuredBuffer SRV다.
- 6,000-frame Release 기준선은 CPU median `1.686ms`, GPU median `0.781ms`, `488 draws`, profiler overhead p95 `0.020ms`였다.

### 대표 최적화

- 사용하지 않는 화면 밖 캐릭터 pose 중복 계산을 실제 bone upload/질의 시점으로 미뤘다.
- Update median `0.723→0.177ms(-75.5%)`.
- GPU median과 draw 수가 거의 유지돼 CPU animation 중복 제거임을 분리했다.

### 면접 첫 답

> production DX11을 유지하면서 RHI와 DX12 backend를 private 구현으로 점진 이관했습니다. CPU/GPU를
> timestamp로 분리 측정해 애니메이션 pose 중복 계산을 찾았고, 소비 시점 lazy evaluation으로 Update
> median을 75.5% 줄였습니다.

### 과장 금지

- DX12 backend 존재는 LoL DX12 production port나 visual parity 완료가 아니다.
- RHI 자체로 FPS가 올랐다고 주장하지 않는다.
- 현재 공용 snapshot은 skinned·FX·범용 compute/transition을 모두 닫지 못했다.

## 2.8 Resource · Asset Pipeline

### 가장 쉬운 본질

사람이 편집하는 FBX/GLB를 게임 시작 때 무겁게 해석하지 않고, offline converter에서 런타임 전용 `.w*`
파일로 미리 cook한다.

```text
FBX/GLB
→ Assimp offline import·검증
→ .wmesh/.wskel/.wanim/.wmat
→ runtime loader/cache
→ CPU object
→ GPU buffer/texture
```

### 구현·수치

- 16-byte versioned header와 고정 layout/상한선/skeleton hash 검증.
- 2026-04 당시 FBX/GLB `27종` batch FAIL `0`.
- Irelia source `60,002,668B` 대비 geometry `.wmesh 1,248,418B`: `48.1배` 감소.
- skeleton·material·68 animation 포함 cooked set `19,058,750B`: `3.15배` 감소, texture 제외.

### 면접 첫 답

> Assimp를 런타임이 아니라 offline converter로 옮기고 versioned `.w*` 계약을 만들었습니다. 27종 batch
> FAIL 0을 기록했고, Irelia는 geometry-only 48.1배, animation 포함 texture 제외 cooked set은 3.15배
> 작아졌습니다.

### 과장 금지

- `60MB→1.2MB`를 모델 전체 50배 압축이라고 말하지 않는다.
- 현재 batch script의 모든 mode가 실패를 exit code에 반영하는 것은 아니다.
- 완전한 async IO/GPU upload budget과 RHI 중립 resource 생성은 남아 있다.

## 2.9 UI · Tools · Editor

### 가장 쉬운 본질

- Runtime UI는 플레이어에게 결과를 보여 준다.
- Tool은 개발자가 실행 중 상태를 관찰·조정한다.
- Editor는 게임 밖에서 영속 데이터를 만든다.

### 현재 구조와 수치

- Client가 view state를 만들고 Engine은 현재 DX11 전용 quad renderer·DX11/DX12 ImGui draw list·Lua 화면을 혼합해 그린다.
- JSON WFX는 2026-07-12 production audit 기준 `13 챔피언 / 112 effect / 452 emitter block`.
- atlas는 현재 `6 texture / 276 sprite` 정의.
- 현재 `.wfx` 파일은 143개지만 새 31개까지 production cue 연결 전수 감사가 끝난 수치는 아니다.
- RHI UI overlay 내부 진단은 median `0.0249~0.0267ms`, p95 `0.0428~0.0435ms`였지만
  1280×720·약 5초라 정식 성능 gate로 채택하지 않았다.

### 면접 첫 답

> UI에는 gameplay truth를 넣지 않고 Client가 만든 view state만 전달합니다. FX는 Server Event cue를
> JSON WFX로 매핑해 13개 챔피언, 112개 effect, 452 emitter block을 데이터로 저작했고 ImGui 도구에서
> preview와 진단을 연결했습니다.

### 과장 금지

- 현재 파일 143개를 모두 production 검증 완료라고 말하지 않는다.
- LoL editor는 undo·원자 저장이, Elden editor는 실제 viewport preview·gizmo·ray-pick이 남아 있다.
- ImGui를 썼다는 이유만으로 Runtime UI·Tool·Editor를 같은 책임으로 묶지 않는다.

## 2.10 Server Authority · GameSim

### 가장 쉬운 본질

Client와 Bot은 요청만 만들고 Server가 성공 여부와 결과를 확정한다.

```text
Input/Bot intent
→ GameCommand
→ sequence·상태·사거리·자원 검증
→ 30Hz GameSim
→ 위치·피해·사망 확정
→ Snapshot/Event
→ Client Visual
```

### 구현·수치

- `17개 챔피언`, BA/Q/W/E/R `85개 슬롯`, animation `96 stage`의 데이터 경로.
- 10-bot 실제 GameRoom을 run당 `54,000 ticks` 실행.
- p50/p95/p99는 `1.868/3.043/3.440ms`, `1.979/3.294/3.551ms`.
- deadline miss `6/54,000`, `0/54,000`; 첫 run max `40.926ms`도 숨기지 않는다.
- p99 기준 30Hz 예산 여유는 약 `89%`다.

### 면접 첫 답

> Bot도 World를 직접 수정하지 않고 플레이어와 같은 GameCommand 검증 관문을 통과시켰습니다. 10-bot
> 54,000-tick A/B에서 p99 3.440/3.551ms와 결정론 hash 일치를 확인해 30Hz p99 예산 약 89%를
> 남겼습니다.

### 과장 금지

- max 40.926ms와 miss 6건이 있었으므로 outlier 없는 완벽한 서버라고 말하지 않는다.
- 17개 module과 매 tick 명시 호출되는 Tick 함수 수를 혼동하지 않는다.
- current authoritative GameRoom은 single-writer serial이다.

## 2.11 Network · IOCP · Snapshot · Event · Replication

### 가장 쉬운 본질

Transport는 바이트를 옮기고, Replication은 무엇을 보낼지 정하며, Client 적용기는 받은 결과를 화면 상태로
바꾼다.

```text
지속 상태 = Snapshot
한 번 발생한 사실 = Event
기본 transport = TCP IOCP
개발 경로 = UDP IOCP v3 vertical slice
```

### 현재 구조

- TCP가 제품 기준선이다.
- UDP에는 handshake·fragment/reassembly·lane별 ACK/재전송·adaptive RTO·bounded ingress가 있다.
- callback이 World를 직접 수정하지 않고 `(connectionId, generation)`을 owner tick drain에서 재검증한다.
- 현재 Snapshot은 수신자별 full build, `deltaBaseTick=0`, `EntitySnapshot 128 fields`다.

### 보존 실측과 판단

- 2026-07-13 replay v1 Snapshot `1,786개`: 평균 `15,415.77B`, p95 `19,808B`, max `22,104B`.
- 5 client 환산 traffic은 약 `2.506MiB/s`.
- p95는 약 `18 datagrams`; 4개 이하 목표에는 약 `76.9%` payload 감소가 필요했다.
- 따라서 encode 병렬화 전에 debug/AI field 제거, AOI, change mask, delta를 우선한다.

### 면접 첫 답

> TCP IOCP를 제품 기준선으로 두고 UDP의 fragment·ACK·재전송 vertical slice를 구현했습니다. 과거 replay
> 표본에서 Snapshot p95가 19.8KB, 약 18 datagram이라 worker encode보다 payload diet·AOI·delta가 먼저라는
> 순서를 세웠습니다.

### 과장 금지

- p95 19.8KB는 현재 HEAD가 아니라 2026-07-13 replay v1 표본이다.
- UDP는 post-handshake MAC/AEAD·congestion pacing·WAN chaos soak가 남은 개발 경로다.
- Event schema 19종 전부가 end-to-end 적용된 것은 아니다.

## 2.12 Determinism · Replay · Keyframe · Chrono

### 가장 쉬운 본질

같은 시작 상태와 입력과 규칙이면 같은 순서의 결과가 나와야 한다.

| 비교 | 보는 것 |
|---|---|
| Replay stream | 바깥으로 공개된 Snapshot/Event/Command 결과 |
| World keyframe | ECS·RNG·NetId를 포함한 내부 장부 |
| final SHA-256 | 마지막 내부 장부 byte identity |

### 강한 문제 해결 사례

Replay hash는 같은데 raw World hash가 달랐다. gameplay 결과가 아니라 C++ implicit padding byte가
비결정적이었다. byte offset을 component까지 역추적해 초기 `393B`, 잔여 `26B` drift를 찾고 explicit
zero-reserved field, ABI assertion, version bump로 닫았다.

### 검증 수치

- seed 42, 10-bot, run당 `54,000 ticks`.
- run당 Snapshot `54,000`, Event `89,018`, Replay `143,018 records`.
- Replay stream FNV, World FNV, final-state SHA-256 A/B 일치.
- Replay `1,420,783,432B`를 `0.666/0.639초`에 finalize.

### 면접 첫 답

> 외부 Replay와 내부 ECS keyframe을 따로 hash해 보이는 결과와 숨은 상태를 모두 비교했습니다. Replay는
> 같지만 World가 달랐던 26B padding drift를 byte offset까지 추적해 ABI 계약으로 제거하고, 54,000-tick
> A/B hash 일치로 회귀를 닫았습니다.

### 과장 금지

- 장기 실측은 당시 keyframe v4이며 현재 source는 v5다.
- cross-platform/compiler bit determinism까지 증명한 것은 아니다.
- Debug Chrono는 keyframe restore/branch 중심이며 임의 tick command journal 완전 재실행은 남아 있다.

## 2.13 AI · Navigation · Movement

### 가장 쉬운 본질

```text
AI         = 무엇을 할지 결정
Navigation = 목표까지 갈 길을 계산
Movement   = 이번 tick에 실제로 이동
```

### 현재 제품 흐름

```text
관찰
→ Retreat/Fight/Farm/Siege Utility 비교
→ RuleBased/PlayerLike + champion combo
→ GameCommand
→ authoritative executor
→ NavGrid/A*
→ MoveSystem
→ Snapshot/Event
```

### 현재 상수와 구조

- 기본 전략 판단 `5Hz`, intent hold `0.8초`, last-seen memory `5초`.
- 위험·저체력·근접 교전은 30Hz tick에서 interrupt한다.
- NavGrid `512×512`, `0.5-unit`, bit-packed 약 `32KiB`.
- 8방향 octile A*, reachability cache, 총 6개 결과 enum(`Success` 1개+실패 원인 5개).
- room 전체 path build는 tick당 `4개`로 제한한다.

### liveness 문제 해결

54,000-tick 실행에서 Retreat dead-end를 tick `16,920·41,190·18,210`에 재현했다. 단순 좌표 변화는
벽을 따라 흔들려도 진행으로 오판했다. waypoint까지 `5cm` 이상 가까워졌는지를 progress로 바꾸고
`3초(90 tick)` 무진전 Retreat를 Recall로 복구했다.

- 최종 보존 A/B: command-active `10/10`, inactive `0`, 사망/부활 `20/20`, AI reset·mana failure `0`.
- process-isolated 8 actor: `6,002.369 world-tick/s`, speedup `6.132×`, efficiency `76.655%`, miss `0`.
- 67-feature/4-candidate BC, 64-record bootstrap에서 Python/C++ logit parity `0`; `SHADOW_ONLY` 유지.

### 면접 첫 답

> 봇을 World writer가 아니라 GameCommand producer로 만들고 Utility·combo·A*·진행 감시를 연결했습니다.
> 54,000-tick에서 waypoint 진전이 없는 3초 stuck을 Recall로 복구해 10/10 liveness를 확인했고, 독립
> GameRoom 8 actor에서 약 6,002 world-tick/s와 효율 76.7%를 측정했습니다.

### 과장 금지

- 8 actor는 process-isolated room이며 same-process multi-room 검증이 아니다.
- Engine의 과거 MCTS/BT를 현재 LoL production bot이라고 말하지 않는다.
- 64-record BC top1 1.0은 AI 실력이나 RL 성과가 아니다.

---

# 3. 숫자 덱 — 숫자와 경계를 한 쌍으로 외우기

| 숫자 | 증명하는 것 | 증명하지 않는 것 |
|---|---|---|
| `33.333ms` | 30Hz Server tick 예산 | Client Frame 예산 |
| `0.723→0.177ms(-75.5%)` | Release replay의 Update scope 개선 | 전체 Frame/FPS 75.5% 개선 |
| `4,096 slot / 64 Fiber` | Job deque·Fiber pool 설계 규모 | 제품 speedup |
| `100,000회, 오류 0` | last-item 경합 correctness 표본 | 모든 동시성 버그 부재 |
| `439,389→550,902 jobs/s(+25.4%)` | 한 합성 pure-worker 실행의 throughput 차이 | LoL Frame +25.4% |
| `0.0675ms / 0.1006ms` | 실제 Scheduler 전체 scope median/p95 | 순수 dispatch overhead 단독 수치 |
| `283 / 173 / leak 0` | 현재 source 확장자 범위의 계층·DX11 공개 경계 정적 감사 | semantic coupling까지 0 |
| `1.686 CPU / 0.781 GPU / 488 draws` | 한 6,000-frame DX11 기준선 | DX12 parity·RHI speedup |
| `27종 FAIL 0` | 2026-04 당시 asset batch 범위 | 현재 모든 asset freshness |
| `48.1배 / 3.15배` | Irelia geometry-only / texture 제외 cooked set 감소 | 범용 압축률 |
| `13 / 112 / 452` | 2026-07-12 production WFX audit | 현재 143파일 전부 연결 |
| `54,000 ticks, p99 3.440/3.551ms` | 10-bot accelerated GameRoom tick 안정성 | wall-clock 30분 online soak |
| `19,808B p95` | 2026-07-13 replay v1 Snapshot 표본 | 현재 HEAD payload |
| `143,018 records / 1.420GB` | 장기 Replay 규모와 finalize 경로 | 메모리에 전부 올렸다는 뜻 |
| `393B→26B→0` | padding drift 추적·제거 과정 | gameplay 로직 오류였다는 뜻 |
| `512² / 0.5 / 32KiB` | NavGrid 규격 | 모든 맵 경로 품질 완성 |
| `3초 / 90 tick / 5cm` | Retreat liveness 판정 기준 | 모든 이동 stuck 제거 |
| `8 actor / 6,002 / 76.7%` | 독립 process GameRoom scale-out | single-room 내부 병렬화 |
| `64 records / parity 0` | BC artifact Python/C++ 수치 일치 | policy 실력·production 승급 |

---

# 4. 면접에서 가장 강한 문제 해결 사례 네 개

## 4.1 Lazy Pose — 실제로 제거한 최적화

```text
문제   : 화면 밖 캐릭터까지 Update에서 pose를 매 Frame 계산
관측   : Release replay에서 Update가 큰 CPU 후보
변경   : pose를 실제 bone upload/질의 시점에 lazy evaluation
검증   : Update 0.723→0.177ms(-75.5%), GPU 0.781→0.903/0.782ms, Draw 488→488/485
판단   : 일을 다른 scope에 숨긴 것이 아니라 불필요한 평가를 제거
경계   : 전체 Frame -75.5%가 아님
```

## 4.2 JobSystem — 구현 성공, 제품 채택 보류

```text
문제   : 여러 CPU system을 worker로 나누면 빠를 것이라 예상
구현   : Chase–Lev, work stealing, counter, pooled Fiber
정확성 : 100,000회 last-item race 오류 0
합성   : pure-worker throughput +25.4%
실게임 : 2 jobs/frame, Scheduler median 0.0675ms
판단   : 작은 workload는 고정비를 못 이겨 큰 immutable workload만 채택 후보
경계   : worker 생성 비용 문제가 아님. pool은 재사용됨
```

## 4.3 Padding drift — 결과가 같아도 내부 상태는 다를 수 있다

```text
문제   : Replay hash는 같은데 World keyframe hash가 다름
분리   : gameplay output과 internal state를 이중 hash
추적   : differing byte offset → component/field → implicit padding
수정   : explicit zero-reserved field + ABI assertion + version bump
검증   : 54,000-tick A/B replay/world/final SHA 일치
교훈   : 결정론은 같은 seed 한 줄이 아니라 serialization byte 계약
```

## 4.4 Bot liveness — 움직임과 진행은 다르다

```text
문제   : 봇 좌표는 흔들리지만 목표에 가까워지지 않는 Retreat dead-end
재현   : tick 16,920·41,190·18,210
오판   : 좌표 변화만 보면 벽 옆 진동도 이동으로 판단
수정   : waypoint distance 5cm 진전 기준 + 3초 무진전 Recall 복구
검증   : 10/10 active, 20/20 death-respawn, reset/mana failure 0
교훈   : activity가 아니라 goal progress를 liveness로 측정
```

---

# 5. “한타 때 JobSystem이 유의미한가?”의 완성 답

> 한타는 Entity와 FX가 많아 병렬화 후보가 늘 수는 있지만, 한타라는 이름만으로 유의미하지는 않습니다.
> 먼저 profiler에서 skinning, visibility, particle update, immutable snapshot encode 같은 독립 CPU scope가
> 적어도 수백 μs 이상인지 봐야 합니다. 피해·사망·쿨다운·event 순서처럼 같은 World를 수정하는 권위
> 로직은 결과 순서가 중요하므로 single-writer를 유지합니다. 반대로 이전 tick에서 고정한 read-only
> snapshot을 입력으로 하는 visibility, pose, client별 encode는 chunk 결과를 결정적으로 merge할 수 있어
> 후보입니다. Winters에서 실제 Scheduler 대상은 median 0.0675ms, 2 jobs/frame에 그쳐 이득을 입증하지
> 못했기 때문에, 한타 replay를 따로 capture하고 payload time·queue delay·counter wait·steal·result hash를
> 측정한 뒤 serial보다 반복적으로 빠를 때만 켜겠습니다.

짧게 줄이면 다음과 같다.

> 한타가 아니라 **충분히 크고 독립적인 CPU workload**가 있을 때만 유의미합니다.

---

# 6. Winters 1분 소개

> Winters는 C++20으로 만든 자체 게임 엔진이자 LoL형 서버 권위 게임 검증 프로젝트입니다. Client는
> 입력만 GameCommand로 보내고, 30Hz Server GameRoom이 위치·피해·쿨다운을 확정해 Snapshot과 Event로
> 돌려줍니다. Engine에는 ECS, RHI, Renderer, Resource pipeline, JobSystem을 구현했습니다. 성능은 감으로
> 주장하지 않고 Release replay로 측정했습니다. 중복 애니메이션 pose를 소비 시점까지 미뤄 Update
> median을 0.723ms에서 0.177ms로 75.5% 줄였고, JobSystem은 100,000회 경합 오류 0과 합성 처리량
> +25.4%를 확인했지만 실제 Scheduler가 0.0675ms라 제품 FPS 개선은 주장하지 않았습니다. 서버는 10-bot
> 54,000-tick A/B에서 p99 3.440/3.551ms와 replay·world hash 일치를 검증했습니다. 제 강점은 기능을
> 구현하는 데서 끝내지 않고, 재현 입력과 수치로 채택 여부와 미완성 경계를 함께 설명하는 것입니다.

---

# 7. 지원 직무별 최종 4불릿

지원 공고가 정해지면 아래 한 세트만 고르고, 다른 문장은 면접 보조 근거로 남긴다.

## 7.1 엔진 · 시스템

- 4,096-slot Chase–Lev deque와 worker당 64개 pooled Fiber를 갖춘 C++20 JobSystem을 구현해 100,000회 owner/thief 경합 오류 0과 합성 처리량 `+25.4%`를 검증하고, 실제 Scheduler median `0.0675ms`를 근거로 작은 workload의 병렬화 채택을 보류했습니다.
- Release replay에서 중복 animation pose 평가를 찾아 lazy evaluation으로 전환해 Update median을 `0.723→0.177ms(-75.5%)` 줄였습니다. GPU median은 `0.781→0.903/0.782ms`, Draw는 `488→488/485`로 CPU 개선과 같은 큰 동반 감소가 없음을 확인해 원인을 분리했습니다.
- DX11 production과 DX12 backend를 RHI private 구현으로 격리하고, 현재 Engine source 283개와 Client/Public 173개 정적 감사에서 제품 역의존·DX11 concrete 공개 노출 0건을 확인했습니다.
- sparse-set ECS와 32-bit index+32-bit generation handle을 구현해 동일 EntityID slot 재사용 뒤 stale projectile 참조가 새 Entity로 해석되지 않도록 차단했습니다.

## 7.2 서버 · 네트워크

- 17개 챔피언의 30Hz 서버 권위 GameSim을 구성하고 Bot도 GameCommand 검증 관문을 통과시켜, 10-bot 54,000-tick A/B에서 p99 `3.440/3.551ms`와 결정론 hash 일치를 확인했습니다.
- TCP IOCP를 제품 기준선으로 두고 fragment/reassembly·ACK·재전송·bounded ingress를 갖춘 UDP vertical slice를 구현했으며, stale callback이 World를 수정하지 않도록 `(connectionId, generation)`을 owner tick에서 재검증했습니다.
- 과거 replay v1 Snapshot p95 `19.8KB/약 18 datagrams`를 분석해 encode worker 병렬화보다 payload 제거·AOI·delta snapshot을 먼저 적용하는 최적화 순서를 수립했습니다.
- 외부 Replay와 내부 ECS keyframe 이중 hash로 54,000-tick A/B를 검증하고, Replay는 같지만 World가 달랐던 `26B` implicit padding drift를 ABI·version 계약으로 제거했습니다.

## 7.3 클라이언트 · 그래픽스

- Release replay의 CPU/GPU timestamp와 draw counter로 animation 병목을 분리하고 lazy pose evaluation으로 Update median을 `-75.5%` 줄였습니다.
- DX11 production 경로를 유지하면서 RHI·DX12 backend·정적 SceneRenderer를 점진 이관하고, 6,000-frame 기준선에서 CPU `1.686ms`, GPU `0.781ms`, `488 draws`를 분리 계측했습니다.
- Assimp offline converter와 versioned `.wmesh/.wskel/.wanim/.wmat`을 구현해 2026-04 당시 27종 batch FAIL 0을 기록하고 Irelia geometry를 `48.1배`, texture 제외 cooked set을 `3.15배` 작게 구성했습니다.
- Server Event cue를 JSON WFX와 Client ECS emitter로 재생해 2026-07-12 production audit 기준 13개 챔피언·112 effect·452 emitter block을 C++ 재컴파일 없이 저작하도록 구성했습니다.

## 7.4 AI · 게임플레이

- LoL Bot을 World writer가 아닌 Perception→Utility→combo→GameCommand producer로 구성하고 F9 trace에 score·legal mask·block reason·executor outcome을 연결했습니다.
- 54,000-tick에서 Retreat dead-end를 재현해 waypoint까지 5cm 진전을 liveness로 정의하고 3초 무진전 Recall 복구로 command-active `10/10`, 사망/부활 `20/20`을 검증했습니다.
- `512×512`, 0.5-unit, 32KiB NavGrid와 octile A*·reachability cache·실패 enum을 구현하고 room 전체 path build를 tick당 4개로 제한했습니다.
- 독립 GameRoom 8 actor에서 `6,002 world-tick/s`, 효율 `76.7%`, miss 0을 측정했으며 64-record BC는 Python/C++ parity 0만 검증하고 `SHADOW_ONLY`로 유지했습니다.

---

# 8. 압박 질문에서 지켜야 할 정직한 경계

| 압박 질문 | 피해야 할 답 | 정확한 답 |
|---|---|---|
| JobSystem으로 빨라졌나요? | “25.4% 빨라졌습니다.” | 합성 throughput은 +25.4%, 실제 Frame 개선은 미입증 |
| worker를 매 Frame 만들었나요? | “생성 비용이 컸습니다.” | persistent pool 재사용, 문제는 작은 job의 고정 scheduling 비용 |
| Server도 병렬인가요? | “JobSystem을 연결했습니다.” | lifecycle/startup probe만, 권위 GameRoom workload는 serial |
| DX12가 완성됐나요? | “DX11/DX12를 지원합니다.” | backend와 정적 bridge 구현, production visual parity는 미완성 |
| ECS로 얼마나 빨라졌나요? | 임의의 % | 수명 안전성·O(1) 구조 검증, 성능 B/A 없음 |
| Asset을 50배 압축했나요? | “모델 전체 50배” | geometry-only 48.1배, 전체 cooked set 3.15배, texture 제외 |
| 30분 서버 soak인가요? | “실시간 30분” | 30분 simulation-time의 accelerated 54,000 ticks |
| Snapshot 19.8KB가 현재인가요? | “현재 p95입니다.” | 2026-07-13 replay v1 표본, current HEAD 재측정 필요 |
| AI를 RL로 학습했나요? | “BC/RL을 적용했습니다.” | 64-record BC parity만, shadow-only, RL promotion 없음 |
| 8 actor가 서버 내부 병렬화인가요? | “한 room을 8 core로 분할” | 독립 process GameRoom scale-out |

---

# 9. 구두 검증 규칙

## 9.1 답변 점수

각 질문은 4점 만점이다.

| 점수 | 기준 |
|---:|---|
| 1 | 쉬운 말로 본질을 정의했다. |
| 1 | Winters의 실제 데이터 흐름을 설명했다. |
| 1 | 정확한 수치나 코드 구조를 하나 제시했다. |
| 1 | 미완성·측정 범위·과장 금지 경계를 말했다. |

도메인 졸업 기준은 다음과 같다.

- [구두 검증 스코어카드](CONQUEST_ORAL_VERIFICATION_SCORECARD.md)의 도메인별 A/B 두 질문에서 합계 `7/8` 이상.
- 답변 후 [구두 검증 답안 키](CONQUEST_ORAL_VERIFICATION_ANSWER_KEY.md)에서 빠진 본질·흐름·수치·경계만 확인하고 30초로 다시 말함.
- 숫자를 보고 읽지 않고 한 개 이상 정확히 회상.
- 압박 질문에서 스스로 경계를 먼저 말함.
- 답변 길이 30~90초.

## 9.2 13개 대표 기본 질문

아래는 도메인별 대표 A 질문이다. 실제 졸업 검증은 [구두 검증 스코어카드](CONQUEST_ORAL_VERIFICATION_SCORECARD.md)의 A/B 총 26문항으로 진행한다.

1. Frame과 Tick은 무엇이 다르고 Winters의 30Hz 예산은 얼마인가?
2. median만 보면 왜 부족하며 `-75.5%`는 정확히 어떤 범위인가?
3. Winters의 다섯 계층을 “누가 truth를 소유하는가”로 설명해 보라.
4. sparse-set과 generation handle이 각각 해결하는 문제는 무엇인가?
5. unique/shared/raw/generation handle을 어떤 수명에 나눠 썼는가?
6. JobSystem은 어떻게 흐르며 왜 실제 LoL Frame speedup을 주장하지 않았는가?
7. Renderer·RHI·backend는 무엇이 다르고 DX12는 어디까지인가?
8. FBX가 화면에 나오기까지의 cook/load/upload 흐름과 `48.1배/3.15배`의 분모는 무엇인가?
9. Runtime UI·Tool·Editor는 무엇이 다르고 WFX 수치의 기준일은 언제인가?
10. Player와 Bot command가 실제 피해로 확정되는 Server Authority 흐름을 설명하라.
11. TCP/UDP, Snapshot/Event, full/delta의 차이와 현재 병목 우선순위는 무엇인가?
12. Replay가 같은데 World가 달랐던 원인과 해결 과정을 설명하라.
13. AI·Navigation·Movement를 구분하고 3초 stuck을 어떻게 검출했는가?

## 9.3 압박 질문

1. 작은 job의 정확한 dispatch overhead를 측정하지 않았는데 왜 고정비 탓이라고 말할 수 있는가?
2. Scheduler가 0.0675ms라면 아예 JobSystem 구현이 불필요했던 것 아닌가?
3. Server tick p99가 3.5ms인데 왜 Server 병렬화 계획이 있었는가?
4. single-writer를 유지하면 multicore를 포기하는 것 아닌가?
5. DX12 visual parity가 없는데 RHI 구현 가치가 있는가?
6. generation이 wrap되면 stale handle이 다시 살아날 수 있지 않은가?
7. shared_ptr control block은 thread-safe여도 객체는 왜 안전하지 않은가?
8. 27종 FAIL 0인데 converter가 완성됐다고 할 수 없는 이유는 무엇인가?
9. UDP가 있는데 TCP를 제품 기본으로 둔 이유는 무엇인가?
10. 54,000-tick hash 일치가 모든 결정론을 증명하지 않는 이유는 무엇인가?
11. Bot이 10/10 active여도 “잘 플레이한다”를 증명하지 않는 이유는 무엇인가?
12. 본인이 구현한 것과 문서·도구가 자동 생성한 부분을 어떻게 구분해 설명할 것인가?

---

# 10. 최종 졸업 체크리스트

- [x] 13개 도메인의 현재 코드·문서·보존 실측 근거를 분리했다.
- [x] 각 도메인의 쉬운 정의와 전체 데이터 흐름을 작성했다.
- [x] 이력서에 쓸 수치와 쓰면 안 되는 해석을 한 쌍으로 정리했다.
- [x] Engine/Server/Client/AI 직무별 4불릿을 준비했다.
- [x] Lazy Pose·JobSystem·padding·Bot liveness 문제 해결 사례를 준비했다.
- [ ] 13개 기본 질문을 본인 말로 답한다.
- [ ] 압박 질문에서 측정 범위와 미완성 경계를 먼저 말한다.
- [ ] 지원 공고 하나를 정해 최종 4불릿을 실제 이력서에 선별한다.
- [ ] 1분 소개를 60~90초 안에 자료 없이 말한다.
- [ ] 현재 HEAD 재실행이 필요한 수치를 “보존 실측”으로 정확히 표시한다.

문서 작성 완료가 정복 완료는 아니다. 마지막 다섯 칸은 실제 답변을 통해 닫는다.

---

# 11. 첫 구두 훈련 세트

아래 세 질문에 각각 3~6문장으로 답한다. 완벽하게 말하려 하지 말고 현재 이해 그대로 답하면 된다.

1. Frame과 Tick은 무엇이 다르고, Winters Server의 30Hz는 왜 `33.333ms` 예산인가?
2. JobSystem worker는 언제 만들어지며, `+25.4%`가 있는데도 왜 LoL이 빨라졌다고 말하지 않는가?
3. Bot이 Q를 쓰기로 결정한 순간부터 Client 화면에 FX가 나올 때까지의 authoritative 흐름은 무엇인가?
