# 홍건보 — Game Server / Client Programmer

`C++20` · `Gameplay` · `Engine` · `Client` · `Server/GameSim`

**연락처** 010-9758-5388 · **이메일** tnestyle70@gmail.com

**GitHub** [Winters Engine](https://github.com/tnestyle70/Winters_Engine) · **출시작** [Liberation on Steam](https://store.steampowered.com/app/2014540/Liberation/)

> **생각의 한계가 인간의 한계이고, 엔진의 한계가 게임의 한계라고 생각합니다.**

## 자기소개

안녕하세요. 혼자 끝까지 출시해 본 경험과, 더 큰 게임을 함께 만들기 위해 제 방식을 바꾼 경험을 가진 게임 클라이언트·서버 프로그래머 홍건보입니다. UE Blueprint 공포 게임 Liberation을 Steam에 출시하며 완주와 1인 판단의 한계를 배웠습니다. 이후 WinAPI StarCraft와 5명 시작·4명 완주 DirectX9 팀 프로젝트에서 기본기·협업·서버를 익혔고, 지금은 OOP와 수동 Reference Count의 한계를 지나 **ECS·Server Authority GameSim·RHI·Data Driven·Tool·Backend를 분리한 C++20 자체 엔진 Winters**를 개발하고 있습니다.

제 개발 방식은 두 가지로 요약됩니다. 먼저 **측정 장치를 만들어** Profiler·Replay·결정론 Hash·Self-play League로 개선을 감이 아니라 숫자로 판정합니다. 그리고 **CS 지식과 검증 Gate로 AI Agent를 지휘합니다.** Claude와 Codex를 별도 Lane에서 사용하되 같은 Convention·계획·비평·회귀 기준을 적용합니다. “AI가 짰다”가 아니라 제가 문제를 정의하고 직접 검토한 결과가 Build·실행·회귀 Gate를 통과했는지를 반영 기준으로 삼습니다. 빠르게 구현하고, 검증으로 닫는 것이 제 강점입니다.

## 30초 요약

| 관점 | 대표 근거 |
|---|---|
| 완주 | Liberation 1인 개발·Steam 상용 출시 |
| 협업 | DirectX9 Minecraft Dungeons 5명 시작·4명 완주 팀장, Server·Boss·Map Editor·Git 통합 |
| C++·System | 30Hz Server Authority GameSim, ECS, RHI, Data Pipeline을 갖춘 C++20 자체 엔진 |
| Gameplay·문제 해결 | A*·Unit Attack-Move, Dragon IK·Sine·Gerstner, Server Authority 기반 이동·투사체·피해 판정 |
| 측정·검증 | Release Profiling, Product Replay, 결정론 Hash, Simulation Lab, AI Agent Harness |

## 성장 경로

```text
Liberation — 혼자 출시하며 완주와 1인 판단의 한계를 경험
→ StarCraft — WinAPI/GDI로 상용 엔진이 대신하던 원리를 직접 구현
→ Minecraft Dungeons — 5명 시작·4명 완주 팀장으로 협업·Packet 계약·Multiplayer 완주
→ NYPC — 정답 없는 문제를 Trace·Replay·평가 Gate로 다루는 법 학습
→ Winters Engine — Server Authority·Client·Tool·Data·회귀 검증으로 통합
```

## 목차

1. Winters Engine — 자체 C++20/DX11 Engine과 Server Authority MOBA
2. Minecraft Dungeons — 팀장, 자체 DX9 Engine과 전용 Server
3. NYPC — Game Bot 연구와 평가 Infrastructure
4. StarCraft — WinAPI/GDI Low-level RTS Core
5. Liberation — Steam 상용 출시
6. AI Harness Engineering — Model보다 일하는 환경을 설계

> 각 프로젝트는 **한눈 요약 → 구현 근거 → ▶ 깊이 보기** 순서로 구성했습니다. 필요한 항목만 펼쳐 보실 수 있습니다.

## 대표 영상

- [Winters Engine Gameplay](https://www.youtube.com/watch?v=cg4Zo1Rj9Ts)
- [Winters Engine Replay](https://www.youtube.com/watch?v=PYoJNxjy6ZA)
- [Minecraft Dungeons](https://www.youtube.com/watch?v=yLxcqZRXezw)
- [StarCraft](https://www.youtube.com/watch?v=X-KJvC9OCoU)
- [Liberation](https://www.youtube.com/watch?v=uFKKaZLZ27g)

---

# 1. Winters Engine — 자체 C++20/DX11 Engine과 Server Authority MOBA

[![Winters Engine Gameplay — 영상 재생](https://img.youtube.com/vi/cg4Zo1Rj9Ts/maxresdefault.jpg)](https://www.youtube.com/watch?v=cg4Zo1Rj9Ts)

| 항목 | 내용 |
|---|---|
| 인원·역할 | 1인 · Engine·Client·Server/GameSim·Tools/Data·Local Backend 전체 |
| 기간·상태 | 2026.04 ~ 진행 중 · 미출시 · 개인 Local E2E Play 가능 |
| 기술 | C++20, DirectX 11, 자체 RHI와 제한적 DX12 실험 Backend, IOCP, FlatBuffers, ImGui, FMOD, Go, PostgreSQL, Redis, Kafka, Docker |
| 저장소 | [Winters Engine](https://github.com/tnestyle70/Winters_Engine) |

## 왜 만들었는가 — 질문 하나에서 시작했습니다

DirectX9 팀 프로젝트에서 Asset을 여러 Thread로 Loading하는 모습을 보며 질문했습니다.

> **에셋은 여러 Thread가 나눠 Loading하는데, CPU Update도 Worker에게 나누면 더 빨라지지 않을까?**

이 질문을 따라 ECS·JobSystem·Fiber·Scheduler·RHI·Server Authority·Replay·Profiler·Data Driven·Backend를 학습했습니다. 당시 제가 알던 것이 전체의 작은 일부였다는 사실이 충격이었습니다. 그래서 이름만 공부하지 않고 Winters 안에서 직접 구현하고, 실제 입력으로 측정한 뒤, 결과에 따라 채택 여부를 결정했습니다. 뒤의 Domain 지도는 기술 목록이 아니라 `의문 → 구현 → 측정 → 판단`의 기록입니다.

DX9 프로젝트에서 TCP Server와 20TPS 동기화를 만들며 “누가 판정을 소유하고 변경을 어떻게 재현할 것인가”도 배웠습니다. 그래서 Winters는 LoL형 MOBA 하나에 집중해 다음 Cycle을 직접 통제하도록 설계했습니다.

```text
Client Input → GameCommand → Server GameSim → Snapshot/Event → Client Visual
```

그래서 저는 엔진의 본질을 **만드는 사람이 한 번의 Build 안에서 의문을 플레이 가능한 변화로 만들고, 같은 조건으로 측정하고, 고쳐서 다시 확인할 수 있는 반복 속도**로 정의합니다. 현재 로그인부터 계정·상점·로비·밴픽·30Hz 인게임·결과·MMR·Replay 저장까지 개인 Local E2E Cycle을 연결했고, 이 한 바퀴가 실제로 도는 것을 엔진의 증명 기준으로 삼고 있습니다.

## Domain 지도 — 구현 → 문제 → 판단

| Domain | 구현과 판단 |
|---|---|
| ECS · Lifetime | Component Store와 `index+generation` Handle을 구현해 파괴·재사용된 Slot의 stale 참조를 O(1)에 거절했습니다. StarCraft의 Pending Delete와 Dungeons의 수동 RefCount를 거쳐 얻은 답입니다. |
| JobSystem · Scheduler | 4,096-slot Chase-Lev Deque, Persistent Worker, Worker당 64개 Fiber와 접근 충돌 기반 Scheduler를 구현했습니다. 실제 Worker 실행은 확인했지만 대상 Scope가 너무 작아 Frame 개선을 입증하지 못했습니다. |
| Profiler · Animation | Release CPU/GPU Scope, Draw Counter와 Replay Capture를 연결했습니다. Debug와 Release의 병목 순위가 달라진 경험 뒤 모든 최적화 수치를 같은 입력으로 반복 측정합니다. |
| RHI · Asset | DX11 기본 실행 경로를 `IRHIDevice` 뒤에 두고 제한적 DX12 Backend를 분리했습니다. Asset은 Assimp Offline Cook을 거쳐 versioned `.wmesh/.wskel/.wanim/.wmat`으로 Loading합니다. |
| Data · FX · UI · Tool | JSON → Validator·Codegen → immutable C++ Pack으로 Gameplay Definition을 관리하고, Effect·Balance·AI·Profiler용 ImGui Tool과 UI View-State 경계를 구성했습니다. |
| Server · Network | 30Hz Server Authority와 FlatBuffers Command·Snapshot·Event 계약을 구성했습니다. 기본 Transport는 TCP이고 UDP IOCP는 Local Vertical Slice로 제한합니다. |
| Replay · Bot AI | `.wrpl`을 Network 없이 재생하고, same-seed 결정론 Gate를 운영합니다. Bot도 World를 직접 수정하지 않고 Player와 같은 GameCommand 검증을 통과합니다. |
| Backend | Go Service군과 PostgreSQL·Redis·Kafka·Docker로 전투 밖의 계정·상점·Matchmaking·전적·Replay Local E2E를 연결했습니다. |

<details>
<summary><strong>▶ 깊이 보기 — Server Authority와 결정론</strong></summary>

### Server Authority — Client를 신뢰하지 않습니다

Minecraft Dungeons에서 Dragon 공격이 시간이 지날수록 여러 마리가 동시에 공격하는 것처럼 중첩되는 Bug를 겪었습니다. 이 경험을 계기로 Winters에서는 위치·피해·Cooldown·상태이상·경제·승패를 Server/Shared에서만 확정합니다. Client는 입력·약한 예측·보간·Animation·FX·UI를 담당하고, 사람과 Bot 모두 같은 GameCommand 입구에서 Sequence와 `CanMove/CanCast` 검증을 통과합니다. 현재 17개 Champion GameSim Module이 30Hz Server Simulation에 등록돼 있습니다.

즉시 반응과 Server 보정의 충돌에는 최대 12 Snapshot의 예측 보호 규약을 적용했습니다. Server의 6-tick/200ms 위치 History는 Projectile의 previous-tick swept collision에 사용하지만, Client RTT를 반영한 Command Rewind는 아직 연결하지 않았습니다. Snapshot은 수신자별로 만들고 있으며 팀 시야·AOI Filter는 다음 단계입니다.

### 결정론 — 검증을 기계에게 맡깁니다

Product Replay는 Server에서 Snapshot·Event와 별도 Command Journal을 `.wrpl`에 기록합니다. 현재 Client Playback은 Network 없이 Snapshot/Event를 기존 Applier로 재생하며, Command Record는 검증·보존하지만 Faithful Resimulation 실행에는 아직 사용하지 않습니다. 이와 별도로 same-seed GameRoom의 Replay Stream·World Keyframe·Final State를 Hash로 비교해 숨은 State Divergence를 검사합니다.

과거 keyframe v4에서 10-bot GameRoom을 54,000 Tick씩 두 번 가속 실행해 p99 `3.440/3.551ms`, Replay·World·Final-state Hash 일치와 Deadline Miss `6/0`을 확인했습니다. 이는 30분의 Simulation-time이며 실제 30분 Online Soak가 아닙니다. 현재 keyframe v5와 이후 AI 변경을 합친 HEAD의 동일 장기 A/B는 재실행이 남아 있습니다.

</details>

<details>
<summary><strong>▶ 깊이 보기 — Release 계측과 Lazy Pose</strong></summary>

### 성능 — 감이 아니라 계측으로 판단합니다

Debug에서 잡은 병목 순위가 Release에서 뒤집히는 경험 뒤, 최적화 Build에 CPU/GPU Scope·Draw Counter·Replay Capture를 연결했습니다. 외부에 사용하는 최적화 수치는 같은 입력에서 반복 측정합니다. Profiler Overhead p95는 `0.016~0.020ms`, 당시 Frame의 약 `1.5%`였고 절대 예산 `0.069ms` Gate를 통과했습니다.

Release Replay가 지목한 1위 병목은 화면 밖 Character까지 매 Frame 수행하던 Animation Pose 평가였습니다. Update에서는 시간만 진행하고 Pose는 실제 Render·Bone 조회 시점에 한 번 계산하도록 바꿔 Update median을 `0.723ms → 0.177ms(-75.5%)`로 줄였습니다. GPU median `0.781→0.903/0.782ms`와 Draw `488→488/485`에는 같은 폭의 감소가 없었으므로, 전체 Frame이나 GPU 개선이 아니라 CPU Update Scope의 개선으로 한정합니다.

</details>

## Engine Core — 가장 비싼 교훈은 실패였습니다

CPU Update를 Worker에게 나누면 빨라질 것이라는 의문을 확인하려고 4,096-slot Chase-Lev Deque, Persistent Worker Pool, Worker당 64개 Fiber와 ECS Scheduler를 구현했습니다. 100,000회 Owner/Thief 경합에서는 누락·중복 `0`을 확인했고, Owner-push 규약을 위반한 Race도 직접 찾아 수정했습니다.

합성 correctness stress에서는 pure-worker 처리량 `439,389→550,902 jobs/s`가 관찰됐습니다. 그러나 반복 통계·주파수·Affinity를 통제한 성능 Benchmark가 아니므로 Fiber의 제품 우위를 뜻하지 않습니다.

실제 LoL Replay에서는 `MaxBatchSize 1→2`, `ParallelBatches 0→1/frame`, `2 jobs/frame`과 non-main Worker 실행을 확인했습니다. 하지만 Scheduler 전체 Scope는 median `0.0675ms`, p95 `0.1006ms`였고 실행 편차 `±18%` 안에서 전후 Frame 범위가 겹쳤습니다. 따라서 “병렬화해서 빨라졌다”거나 “확실히 느려졌다”고 결론내리지 않고, 현재 대상은 Scheduling 비용을 정당화하기에 너무 작았다고 판정했습니다.

이 경험 이후 기준을 바꿨습니다. 최신 기술을 먼저 넣지 않고, 충분히 크고 독립적인 immutable Workload에서만 병렬화를 검토합니다. 구현의 존재와 제품 성능 향상을 분리해서 말하는 것이 이 프로젝트에서 얻은 가장 큰 교훈입니다.

> **생각의 한계가 인간의 한계이고, 엔진의 한계가 게임의 한계라고 생각합니다.**

<details>
<summary><strong>▶ 깊이 보기 — Data·Tool·Asset·Backend와 현재 경계</strong></summary>

### Data와 Tool — 역할을 분리합니다

초기에는 Champion Data·Skill Effect·Animation 정보를 Client Code에 직접 넣었습니다. 빠르게 화면을 확인하기에는 좋았지만, 기능이 늘자 기획 수치·실행 규칙·표현이 한곳에 섞였습니다. 이를 `JSON 저작 → Validator·Codegen → immutable C++ Pack → Server GameSim`으로 분리했습니다.

현재 SimLab DataContract는 `17 Champions / 85 Skills / 98 Gameplay Stages`를 검사하고, Visual Timing Export는 별도 `101 Stages / mismatch 0`으로 관리합니다. Release Server의 Gameplay Definition 경로에서는 Runtime JSON Parsing을 제거했습니다.

Effect·Balance·AI·Profiler용 ImGui Tool과 LoL/Elden Editor를 구성했고, UI는 Client가 만든 View State만 Engine에 전달합니다. 2026-07-19 감사 기준 Atlas는 `6 Textures / 276 Sprites`이며 RHI Quad·ImGui Overlay·Lua 경로를 함께 사용합니다. Tool 진입 통합, Debug/Release 정책, Editor의 Atomic Save·Viewport 완성은 후속 과제입니다.

Asset은 Assimp Offline Converter에서 versioned `.wmesh/.wskel/.wanim/.wmat`으로 Cook합니다. Irelia Source `60,002,668B`와 비교한 크기 비율은 Geometry `1,248,418B(48.1배)`, Skeleton·Material·68 Animation을 포함한 Texture 제외 Cooked Set `19,058,750B(3.15배)`였습니다. 이는 압축률이 아니라 Runtime에 불필요한 Source 정보의 제거·정규화 결과입니다.

### Match 밖까지 한 Cycle로 연결했습니다

Go Service군과 PostgreSQL·Redis·Kafka·Docker를 사용해 가입 → Champion 구매 → Match → 결과·MMR → 전적·Replay 저장을 개인 Local E2E로 연결했습니다. 이는 상용 Live Service 운영 경험이 아닙니다.

행복 경로 외에도 Lobby 이탈·Pick 없이 시작·Loading 실패·Server 종료·악성 Command를 감사했습니다. Code 감사 범위에서는 Crash 경로를 발견하지 못했지만 Silent Failure와 복구 우선순위를 확인했습니다. 이 경험으로 Client Gate는 UX를, Server Gate는 보안을 담당하며 둘 다 필요하다는 기준을 세웠습니다.

### 현재 경계와 다음 검증

- **RHI**: DX11이 기본 실행 경로입니다. DX12는 Device·SwapChain·Static Draw·PSO와 제한된 Resource Transition까지 검증했으며 Skinned·FX·Compute·전체 Visual Parity는 남아 있습니다. Vulkan은 구현·등록하지 않았습니다.
- **Network**: 기본 Transport는 TCP입니다. UDP v3는 Localhost에서 `22,104B` Reassembly와 TCP/UDP Dual Smoke를 검증했지만 현 HEAD 재검증과 MAC/AEAD·Congestion Pacing·WAN Chaos Soak가 남아 있습니다.
- **JobSystem**: Server에는 Pool과 Startup Probe가 연결됐지만 실제 GameRoom Workload의 `Submit/Wait` 병렬화는 아직 없습니다.
- **Replay·Backend**: 54,000-tick 장기 결과는 과거 keyframe v4 근거이며 current v5 A/B가 남아 있습니다. Backend는 개인 Local E2E이고 상용 Traffic 운영 경험이 아닙니다.

</details>

---

# 2. Minecraft Dungeons — 팀장, 자체 DX9 Engine과 전용 Server

![Minecraft Dungeons Ender Dragon Raid](https://raw.githubusercontent.com/tnestyle70/Winters_Engine/main/docs/media/dungeons_dragon_4split.gif)

| 항목 | 내용 |
|---|---|
| 인원·역할 | 5명 시작·4명 완주 · 팀장 · Server·Ender Dragon·Map Editor·Repository 통합 |
| 기간 | 2026.03.06 ~ 2026.04.06 · 4주 |
| 기술 | C++, DirectX9 자체 Engine DLL, TCP `select`, 20TPS Snapshot, HLSL, ImGui, FMOD |
| 협업 근거 | Git main History 342 Commits · 본인 Author Alias 220 Commits(64.3%, Merge·통합 포함; Code 기여율 의미 아님) · Unique Merged PR 135건 |
| 저장소·영상 | [GitHub](https://github.com/tnestyle70/SR_Minecraft_Dungeons) · [Play Video](https://www.youtube.com/watch?v=yLxcqZRXezw) |

같은 Wi-Fi에서 팀원 3명과 4인 Ender Dragon Raid를 실제로 시연했고, 중도 이탈로 남은 UI Part도 인수해 마감을 닫았습니다.

## 구현

- `select` 기반 TCP 전용 Server와 20TPS Snapshot Broadcast를 구현했습니다. Login·Input·StateSnapshot·Dragon·Projectile·Damage 등을 포함한 18개 Active Packet Type이 있으며, Code에는 Header·Deprecated를 포함한 21개 `PKT_` Structure 선언이 남아 있습니다.
- Block Picking과 Stage별 Save·Load를 지원하는 ImGui Map Editor를 구현했습니다.
- Block Vertex로 날개를 만들고 CCD IK·Follow-the-Leader와 Sine 움직임으로 Dragon 날갯짓을 구성했습니다.
- Block Face Culling, Batch Buffer, QuadTree Frustum Culling을 구현했습니다. 두 Rendering 경로는 결합 Pipeline이 아니라 Stage별 대체 Mode이며, Network Stage는 Batch, RedStone Stage는 QuadTree를 선택합니다. 원시 FPS·Draw Call이 남아 있지 않아 전역 우위나 개선율은 주장하지 않습니다.
- 파도 Stage에는 중첩 Sine·Gerstner·Tessendorf 계열 FFT를 구현했고, FFT는 Frame Drop과 이상 파형 때문에 최종 경로에서 제외했습니다.

<details>
<summary><strong>▶ 깊이 보기 — 협업과 실패를 다음 구조로 환전한 과정</strong></summary>

한 저장소에서 5명이 시작해 4명이 프로젝트를 완주했습니다. 처음에는 팀장이 구조와 문제를 모두 직접 해결해야 한다고 생각했지만, 지쳐 갈 때 “팀장은 전부 만드는 사람이 아니라 동료의 판단을 믿고 완료를 확인해 주는 사람”이라는 조언을 들었습니다. 마지막 10일에는 각자가 다른 팀원의 Engine·Tool·Gameplay를 이해해 자신의 Stage에 응용하는 방식을 제안했습니다.

Dragon 돌진은 처음 의도한 한 번의 관통과 달리, Duration 동안 최신 Player 위치를 다시 추적하면서 지나친 뒤 방향을 바꿔 재진입하는 움직임이 나타났습니다. 현재 Code에 명시적인 `2-pass State`가 있는 것은 아니지만, 당시 직접 Playtest했을 때 한 번의 돌진보다 더 위협적이고 재미있어 그 결과를 Pattern에 남겼습니다. 계획과 다른 결과도 실제 Gameplay 가치로 다시 판단할 수 있다는 것을 배운 사건입니다.

장시간 Play에서 Dragon 공격이 중첩되어 보인 문제와 FFT Ocean의 Frame Drop·이상 파형은 마감 안에 해결하지 못했습니다. 사후 Code Audit으로 Dragon은 Server·Client 양쪽의 연출 발화, Local Timer, Stage Trigger를 원인 후보로 나눴고, FFT는 매 Frame Allocation·세 번의 2D IFFT·전체 Vertex Buffer 갱신과 잘못 구성된 `conj(h0(-k))`를 강한 후보로 좁혔습니다. 수정 후 Runtime Capture는 아직 없으므로 해결했다고 말하지 않습니다. 대신 Winters에서는 Event의 Owner를 Server 한 곳으로 모으고, 같은 입력을 Replay와 측정으로 다시 확인하는 구조로 이 실패를 환전했습니다.

</details>

---

# 3. NYPC — Game Bot 연구와 평가 Infrastructure

| 항목 | 내용 |
|---|---|
| 기간·역할 | 2026.06 ~ 2026.07 · 약 5주 · 개인 |
| 기술 | C++, Python, Deterministic Simulator, Decision Trace, Replay, Self-play, Local Evaluation |
| 결과 | 본선 진출 실패 · 평가 방법과 행동 규칙으로 환전 |

정답이 정해져 있지 않은 Game Bot에서는 강한 Bot보다 먼저 “정말 좋아졌는지”를 판정할 환경이 필요했습니다. 같은 조건에서 신·구 Version을 대전시키고, Decision Trace와 Replay로 특정 Turn을 다시 보며, 한 장면을 고친 변경도 다른 Map·상대·진영에서 회귀하면 채택하지 않았습니다.

```text
규칙 재현 → Decision Trace → Replay → 소규모 Battery → 넓은 회귀 → 승급
```

공식 Arena 결과와 Local Self-play는 섞지 않습니다. 또한 공식 Archive에 올라오기 전에는 문제별 전략·평가 수식·상대 Bot 분석·Source Link를 공개 성과로 사용하지 않습니다.

<details>
<summary><strong>▶ 깊이 보기 — 기술보다 더 큰 실패</strong></summary>

초반에 얻은 성과를 잃을까 두려워 불확실한 큰 실험보다 확실하게 닫히는 작은 개선을 반복했고, 더 큰 방향 전환을 시도했을 때는 시간이 부족해 본선에 진출하지 못했습니다. 최선을 다했기 때문에 노력 부족이라는 핑계 대신, 확보한 결과를 지키려는 제 본질적인 약점을 인정할 수 있었습니다.

이후에는 외부 Deadline을 먼저 정하고, 실패할 수 있는 큰 실험을 일정 앞쪽에 배치하며, 이해한 내용을 Code·측정 결과·지원서처럼 외부에서 확인할 수 있는 산출물로 바꾸는 규칙을 세웠습니다. 이 평가 Pipeline은 Winters의 결정론 Replay, Bot GameCommand 단일 경계, AI Debug Trace로 이어졌습니다.

확보한 결과를 지키려던 생각이 제 행동의 한계를 만들었습니다.

</details>

> **생각의 한계가 인간의 한계이고, 엔진의 한계가 게임의 한계라고 생각합니다.**

---

# 4. StarCraft — WinAPI/GDI Low-level RTS Core

![StarCraft Gameplay](https://raw.githubusercontent.com/tnestyle70/Winters_Engine/main/docs/media/starcraft_swarm_battle.gif)

| 항목 | 내용 |
|---|---|
| 인원·역할 | 개인 · Game Loop·Object·Command·Production·Path Finding·UI 구현 |
| 기간 | 2025.12 ~ 2026.01 |
| 기술·규모 | C++20, WinAPI/GDI, FMOD · 자체 `.cpp` 약 4.9만 줄 · Unit 32종 · Building 40종 · 128×128 Tile Map |
| 저장소·영상 | [GitHub](https://github.com/tnestyle70/Starcraft) · [Play Video](https://www.youtube.com/watch?v=X-KJvC9OCoU) |

상용 Engine이 대신하던 Game Loop, 입력, Object Lifetime, Path Finding, Production, UI와 GDI 합성을 직접 구현했습니다. StarCraft 1 Resource 위에 제가 좋아했던 StarCraft 2의 기능을 재해석하며, 원하는 Gameplay가 Framework를 성장시키는 과정을 경험했습니다.

## 구현

- Warp Gate와 Blink는 단순화해 구현했습니다. Charge는 속도를 올리는 Prototype까지 시도했지만 Duration·Cooldown·Target 추적과 Research 해금 연결은 완성하지 못했습니다.
- Octile A*의 8방향 이동, Corner-cut 방지, Nearest-walkable 보정과 Unit Attack-Move를 Runtime에 연결했습니다. `deque<Order>` Command Queue와 9-state FSM을 나누며 “명령은 의도이고 State는 실행”이라는 구분을 배웠습니다.
- Steering/Flocking은 Separation·Alignment·Cohesion과 Path Following Module까지 만들었지만 현재 Unit Update에는 연결되지 않아 군집 이동 성과로 주장하지 않습니다.
- UNKNOWN·EXPLORED·VISIBLE 3상태 Fog of War를 구성하고 0.5초마다 상태를 다시 계산합니다. Dirty Flag와 Cache DC는 생성돼 있지만 현재 Runtime 소비 경로와 연결되지 않아 최적화 성과로 사용하지 않습니다.
- Unit과 Building이 자신의 Command Card를 제공하게 해 UI가 개별 Gameplay 분기를 직접 소유하지 않도록 했습니다.

<details>
<summary><strong>▶ 깊이 보기 — 끝내 닫지 못한 Alpha Blending</strong></summary>

Zergling의 보라색 가장자리가 사라지고 Archon과 UI의 색이 오염되는 Bug를 프로젝트 종료까지 해결하지 못했습니다. 현재 배포 PNG는 Runtime이 읽기 전부터 Alpha가 `0 또는 255`뿐이라 원본 추출·Palette 변환 단계에서 반투명 정보가 사라졌을 가능성이 큽니다. Runtime의 Alpha 이진화와 Magenta·Cyan 임시 보정도 남은 Pixel을 추가로 훼손할 수 있습니다.

GDI+ 원본 Image와 `AC_SRC_ALPHA`용 Premultiplied DIB 경로도 함께 존재해 합성 계약이 일관되지 않습니다. 그러나 원본 추출 Script와 당시 호출 경로가 없어 최초 원인은 확정하지 못했습니다. 해결 방향은 원본 indexed Sprite와 Palette/Mask에서 Resource를 다시 추출하고, 색상별 임시 보정을 제거한 뒤 `Straight Alpha → Premultiplied BGRA` 변환과 Blending을 한 경로로 통일하는 것입니다. 실제 Resource 재추출과 실행 화면 검증 전에는 해결 완료라고 말하지 않습니다.

이 경험은 Winters에서 Resource Format과 Rendering 계약을 먼저 분리하고 검증해야 한다는 문제로 이어졌습니다.

</details>

---

# 5. Liberation — Steam 상용 출시

| 항목 | 내용 |
|---|---|
| 인원·역할 | 1인 · 기획·개발·Packaging·Store 심사·가격·출시 운영 전체 |
| 기간·출시 | 2022.06 ~ 2023.06 · 2023.06.05 Steam 출시 · ₩5,600 |
| 기술 | Unreal Engine 5 Blueprint |
| 링크·영상 | [Steam](https://store.steampowered.com/app/2014540/Liberation/) · [Play Video](https://www.youtube.com/watch?v=uFKKaZLZ27g) |

AI 도구를 사용하지 않던 시기에 문서·서적·강의·개발자 커뮤니티를 통해 Unreal Engine Blueprint를 익혔고, 전략 생존 공포 게임을 혼자 기획하고 개발했습니다. Steam Partner 등록, Store 심사, Build Packaging, 가격 책정과 출시 운영까지 제품 Lifecycle 전체를 완주했습니다.

<details>
<summary><strong>▶ 깊이 보기 — 혼자 끝낸 뒤 협업을 선택한 이유</strong></summary>

실제 수익은 약 `$91`이었습니다. 이를 성공작처럼 포장하기보다, **제품을 완성해 시장에 내는 것과 시장에서 성공하는 것은 다른 문제**라는 사실을 배운 결과로 설명합니다.

수백 시간 Play한 제작자는 처음 Play하는 사람의 시선과 난이도의 객관성을 잃기 쉬웠고, 혼자서는 방향을 교정할 Feedback도 부족했습니다. 기술만큼 Marketing과 협업이 중요하다는 것을 깨달아 카투사 전역 당일 게임아카데미에 들어갔고, StarCraft의 기본기와 Minecraft Dungeons의 팀 협업을 거쳐 Winters의 협업 가능한 구조까지 왔습니다. Liberation은 자랑으로 끝나는 출시작이 아니라, 제가 혼자 만드는 방식에서 함께 검증하는 방식으로 방향을 바꾼 출발점입니다.

</details>

---

# 6. AI Harness Engineering — Model보다 일하는 환경을 설계합니다

> Prompt가 “이렇게 해 달라”는 요청이라면, Harness는 잘못된 변경이 통과하기 어렵게 만드는 작업 환경입니다.

AI 시대에 제 일은 **문제를 정확한 언어로 정의하는 것**과 **출력이 통과해야 할 검증 환경을 설계하는 것**이라고 생각합니다. 잘못 정의된 문제는 더 빠르게 잘못된 결과에 도달하게 합니다. Claude와 Codex를 함께 사용하며 핵심 운영 규칙·계획·검증 결과·Handoff를 저장소에 남깁니다.

<details>
<summary><strong>▶ 깊이 보기 — Context·Constraints·Orchestration·Verification</strong></summary>

### 네 개의 기둥

| 기둥 | Winters에서의 적용 |
|---|---|
| Context | 모든 Code 변경 세션은 `AGENTS.md`와 `.claude/gotchas.md`에서 시작합니다. Claude Code 또는 Claude 전용 Hook 작업에서는 `CLAUDE.md`를 추가로 읽고, Architecture·GameSim·ImGui·Performance 문서는 해당 Domain 작업에서만 읽습니다. |
| Constraints | Server Authority 흐름, Engine/Shared/Server/Client 의존 방향, 최소 수정과 기존 작업 보존 규칙을 문서·Boundary Script로 제한합니다. |
| Orchestration | 의도·취향·우선순위처럼 사용자만 아는 사실은 질문하고 Code·Build·실측 사실은 Agent가 조사합니다. Dated Implementation 작업은 PLAN → 독립 비평 → 구현 → RESULT·Handoff 순으로 진행합니다. |
| Verification | 변경 위험에 따라 Build·Smoke·Replay·Simulation Lab·Authority·Network·결정론 Hash·Release Profiler를 선택하고, 작성 주체가 아니라 Gate 결과로 채택 여부를 판단합니다. |

```text
실제 요구·평가 기준
→ 필요한 사용자 질문과 저장소 근거 감사
→ 문제 정의·성공 조건
→ PLAN
→ 독립 비평(P0/P1 잔존 0까지 수정)
→ 구현
→ Build·Smoke·Runtime·회귀 검증
→ RESULT에 예측과 실제 차이 기록
→ 반복 실수는 Gotchas, 구조 결정은 Compass에 환류
→ Handoff로 다음 세션에 승계
```

Claude Code의 특정 PLAN·Handoff 요청에는 PreTool·Stop Hook이 물리적으로 작동합니다. Codex를 포함한 Cross-agent 경계는 `AGENTS.md`와 계획·비평 계약으로 공유되며, 문서 규칙과 Hook의 강제력을 같은 것으로 표현하지 않습니다. 반복 실수는 `gotchas.md`의 `실수 → 예방 규칙`으로 남기며, 정확한 개수보다 다음 변경에서 같은 실수를 막는 Check로 재사용되는 것을 중요하게 봅니다.

AI 활용은 질문·답변 중심의 학습기에서 File 단위 수정, 그리고 Agent가 일하는 환경 자체의 설계로 발전했습니다. AI 이전에도 책·강의·커뮤니티를 통해 Kotlin과 UE Blueprint를 익히고 Breakpoint로 Code 흐름을 추적했기 때문에, 지금도 생성된 Code를 그대로 받아들이지 않고 직접 읽고 Debug합니다.

</details>

**제가 말하는 AI 활용 능력은 “AI로 빨리 Coding한다”가 아닙니다. AI가 빠르게 일해도 기존 기능을 깨뜨리지 않도록 Context·Constraints·Orchestration·Verification을 설계하고, 실패를 다음 작업의 규칙으로 바꾸는 능력입니다.** AI는 구현 범위를 넓히지만 문제 정의와 최종 판단을 대신하지 않습니다.

## 프로젝트를 관통하는 개발 원칙

1. **실제 입력으로 다시 확인합니다.** 같은 Replay·Seed·대전 조건으로 변경 전후를 비교합니다.
2. **더 빠르게 계산하기 전에 없앨 수 있는 계산인지 봅니다.** Lazy Pose처럼 불필요한 작업 제거를 병렬화보다 먼저 검토합니다.
3. **변경 가능한 Gameplay의 진실은 한 Owner가 적용합니다.** 순서가 중요한 결과는 하나의 Authority 경로로 수렴합니다.
4. **구현 존재와 완료를 구분합니다.** DX12 실험과 DX11 기본 경로, UDP Vertical Slice와 TCP 기본 전송, Local 평가와 공식 성적을 섞지 않습니다.
5. **회귀를 입증하지 못한 변경은 채택하지 않습니다.** 한 장면을 고쳤더라도 다른 동작을 무너뜨리면 보류합니다.

## 마지막으로

저는 처음부터 정답을 알고 있던 개발자가 아닙니다. Single Thread가 당연한지 의심했고, 최신 기술이면 빠를 것이라 믿었고, 직접 구현한 뒤 측정에서 확신할 수 없음을 확인했습니다. Client에 모든 것을 넣었다가 협업의 한계에 부딪혀 Data Driven으로 옮겼고, 팀장이 모든 것을 해야 한다고 믿었다가 동료에게 책임을 맡기는 법을 배웠습니다. NYPC에서는 생각의 한계가 실제 행동의 한계가 되는 순간도 겪었습니다.

더 크게 생각하고, 의문을 구현하고, 결과를 측정하고, 틀렸다면 기준을 바꾸겠습니다. 그렇게 엔진이 할 수 있는 일을 넓혀 사람들이 함께 경험할 수 있는 게임의 범위를 넓히겠습니다.

> **생각의 한계가 인간의 한계이고, 엔진의 한계가 게임의 한계라고 생각합니다.**
