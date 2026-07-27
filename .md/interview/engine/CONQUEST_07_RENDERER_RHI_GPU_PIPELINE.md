# CONQUEST 07 — Renderer · RHI · GPU 파이프라인

> 목표: “DX11과 DX12를 지원합니다”라는 넓은 말에서 멈추지 않고,
> CPU가 만든 장면 데이터가 어떤 단계를 거쳐 GPU 명령이 되는지, Winters의 기본 경로와 이관 경로가 각각 어디까지 구현됐는지,
> 무엇을 수치로 증명했고 무엇은 아직 주장하면 안 되는지를 쉬운 말로 설명한다.
>
> 상태: `LEARNING` — 현재 코드·기존 빌드 보고서·Release 프로파일 수치 감사 및 면접 답변 작성 완료, 본인 말하기 확인 전
>
> 기준일: 2026-07-19

---

## 0. 가장 쉬운 결론부터

Winters의 현재 렌더링 상태를 한 문장으로 말하면 다음과 같다.

> LoL의 실제 기본 화면은 DX11 포워드 렌더러가 담당하고, 그 옆에 백엔드 중립 RHI와 DX12 디바이스, 정적 메시용 공용 SceneRenderer를 구현해 점진적으로 옮기는 중이다. 다만 스킨드 캐릭터·FX/debug snapshot 소비·범용 compute/transition·DX11/DX12 시각 동등성은 아직 완성되지 않았다.

먼저 용어 다섯 개만 구분한다.

| 용어 | 쉬운 비유 | Winters에서 하는 일 |
|---|---|---|
| Renderer | 영화 감독 | 무엇을 어떤 순서와 셰이더로 그릴지 결정한다. |
| RHI | 공용 번역기 | “버퍼 생성”, “파이프라인 설정”, “그리기”를 DX11/DX12 공통 명령으로 표현한다. |
| Backend | 실제 통역사 | 공용 RHI 명령을 DX11 또는 DX12 API 호출로 바꾼다. |
| Shader | GPU 작업 설명서 | 정점을 어디에 놓고 픽셀 색을 어떻게 계산할지 GPU에서 실행한다. |
| Render snapshot | 그릴 것 목록 | 월드 행렬, 메시 핸들, 텍스처 핸들처럼 한 프레임에 필요한 렌더 데이터만 모은다. |

중요한 구분은 다음과 같다.

```text
DX12Device가 존재한다
    != LoL 전체 렌더링이 DX12에서 완성됐다
    != DX11과 화면이 똑같다는 것이 검증됐다
    != DX12가 DX11보다 빠르다는 것이 측정됐다
```

---

## 1. CPU가 만든 세계가 화면이 되는 과정

### 1.1 서버가 GPU에 바로 명령하는 것이 아니다

Winters의 전체 흐름은 다음과 같다.

```text
사용자 입력
  -> Client가 GameCommand 전송
  -> Server GameSim이 30Hz 권위 판정
  -> Snapshot/Event 수신
  -> Client가 visual state로 적용
  -> Renderer가 그릴 목록과 GPU 명령을 구성
  -> RHI/그래픽 드라이버
  -> GPU가 shader와 draw/dispatch 실행
  -> Present로 모니터에 표시
```

Server의 JobSystem과 GPU 렌더링도 서로 다른 문제다.

- Server worker는 AI, 이동, 판정, 직렬화 같은 **CPU 계산**을 나눠 처리할 후보이다.
- Client worker도 ECS 계산이나 렌더 목록 준비 같은 **CPU 일**을 도울 수 있다.
- GPU는 Client가 RHI를 통해 제출한 draw/dispatch 명령을 실행한다.
- CPU job 하나를 worker에 넣었다고 그 job이 자동으로 GPU 작업이 되지는 않는다.

### 1.2 한 프레임에서 CPU와 GPU의 역할

아주 단순화하면 다음과 같다.

```text
CPU: 무엇을 그릴지 판단
  1. 최신 visual state 읽기
  2. 카메라 밖 물체 제거
  3. world/view/projection 행렬 계산
  4. 사용할 mesh/texture/pipeline 결정
  5. draw/dispatch 명령 기록 또는 호출

GPU: 받은 명령을 대량 병렬 계산
  1. vertex shader로 정점 변환
  2. 삼각형 조립과 rasterization
  3. pixel shader로 픽셀 색 계산
  4. depth/blend 적용
  5. back buffer 완성

Present: 완성된 back buffer를 화면에 표시
```

GPU가 빠른 이유는 “어떤 함수든 대신 실행해서”가 아니라, 똑같은 정점·픽셀 계산을 수천 개 실행 유닛으로 동시에 처리하기 때문이다.

---

## 2. 현재 구현 상태 지도

| 영역 | 현재 상태 | 완료라고 말할 수 있는 것 | 아직 말하면 안 되는 것 |
|---|---|---|---|
| LoL 기본 backend | DX11 | 인자 없이 실행하면 DX11 선택 | DX12가 기본값 |
| DX11 production renderer | 실제 사용 중 | 맵·스킨드 캐릭터·유닛·FoW·FX·후처리·HUD 경로 | 전부 RHI snapshot 기반 |
| RHI 계약 | 구현 | device/resource/pipeline/bind group/command list/강타입 handle 계약 | 모든 API가 실동작 |
| DX11 RHI backend | draw 경로 구현 | buffer/texture/shader/pipeline/bind/draw와 GPU 계측 | generic `Dispatch`, render pass, transition 구현 |
| DX12 backend | 이관용 구현 | device/swapchain, 2-frame allocator/fence, descriptor heap, draw | LoL visual parity·범용 compute·resource transition 완성 |
| `CRHISceneRenderer` | 정적 메시 공용 경로 | DX11/DX12 공통 static mesh draw | production stylized renderer 전체 대체 |
| `RenderWorldSnapshot` | 계약 및 일부 연결 | view + static mesh data는 concrete DX 타입 없이 전달 | 스킨드·FX·debug까지 완전 소비, render-thread 분리 |
| DX12 검증 | 과거 build/process-alive smoke | 빌드와 일부 프로세스 생존 보고 존재 | 현재 harness만으로 strict DX12 실행·화면 동등성 입증 |
| Vulkan/Metal/Xbox/PS5 | enum/capability profile | 미래 계약 이름 존재 | backend 구현 또는 실행 지원 |
| Null backend | CLI 이름만 존재 | `--rhi=null` 파싱 | 실제 headless Null device 사용 |

### 2.1 의외지만 중요한 `--rhi=null`의 실제 동작

Client는 `--rhi=null`을 `eEngineRHIBackend::Null`로 파싱한다. 하지만 `CEngineApp`이 실제로 생성할 수 있는 device는 DX11과 DX12뿐이다. `allowRHIFallback=true`이므로 Null 요청은 “미구현” 로그 후 DX11로 폴백한다.

따라서 현재는 다음 표현이 정확하다.

> Null backend enum과 CLI 입력은 있지만 실제 Null renderer는 구현되지 않았고, LoL Client에서는 DX11로 폴백한다.

---

## 3. 실제 LoL DX11 렌더 프레임

기본 실행에서는 `--rhi-scene-only`가 꺼져 있다. `Scene_InGame::OnRender`가 대략 다음 순서로 화면을 만든다.

```text
BeginFrame
  -> Depth + Normal prepass
  -> GTAO 계산
  -> Map
  -> Champions
  -> Units
  -> Contact Shadows
  -> Transparent objects
  -> Fog of War
  -> Debug / Attack Range
  -> FX
  -> PostFx
  -> HUD / Minimap / Overlay
EndFrame
  -> Present
```

실제 GPU pass 이름은 11개다.

```text
GPU::NormalPass   GPU::SSAO       GPU::Map
GPU::Champions    GPU::Units      GPU::Shadows
GPU::Transparent  GPU::FoW        GPU::FX
GPU::PostFx       GPU::HUD
```

### 3.1 왜 forward renderer인데 NormalPass가 먼저 있는가

메인 화면은 forward 방식으로 그리지만 SSAO를 계산하려면 화면의 depth와 normal 정보가 먼저 필요하다.

```text
NormalPass
  -> 각 픽셀의 깊이와 법선 저장

SSAO compute
  -> 주변 깊이/법선을 보고 구석이 얼마나 가려졌는지 계산

Forward main pass
  -> AO 결과를 재질 조명에 곱해 접촉감 추가
```

그래서 정확한 표현은 **forward + depth/normal prepass 하이브리드**이다.

### 3.2 Winters GTAO를 숫자로 풀기

`GTAO_CS.hlsl`은 화면을 `8 x 8` thread group으로 나눈다. 한 픽셀마다 8방향, 방향마다 4단계를 확인한다.

```text
AO 표본 수 = 8 directions x 4 steps = 최대 32 depth samples/pixel
```

그 다음 `GTAO_Blur_CS.hlsl`은 `5 x 5`, 최대 25개 이웃을 보면서 depth 차이가 큰 픽셀의 가중치를 낮춘다. 경계 너머까지 마구 흐려지는 것을 줄이는 depth-aware blur다.

현재 중요한 구현 경계도 있다.

- 이 SSAO는 generic `IRHICommandList::Dispatch`를 쓰지 않는다.
- `GetNativeHandle`로 DX11 context를 받아 `ID3D11DeviceContext::Dispatch`를 직접 호출한다.
- 따라서 “RHI compute가 완성됐다”는 증거가 아니라 **DX11 production compute pass가 구현됐다**는 증거다.

---

## 4. RHI는 왜 필요한가

RHI가 없으면 렌더러 상위 코드가 다음 타입을 직접 들고 다니게 된다.

```text
ID3D11Buffer*
ID3D11ShaderResourceView*
ID3D11DeviceContext*
```

그러면 DX12로 옮길 때 상위 렌더러와 Client 코드까지 전부 다시 작성해야 한다. Winters는 이를 다음 계약으로 막으려 했다.

```text
상위 Renderer
  -> RHIBufferHandle / RHITextureHandle
  -> IRHIDevice
  -> IRHICommandList
  -> DX11 또는 DX12 backend
```

### 4.1 64-bit generational handle

RHI handle은 `u64` 하나를 두 부분으로 나눈다.

```text
상위 32-bit: generation
하위 32-bit: resource table index
```

예를 들어 7번 슬롯의 텍스처를 지우고 새 텍스처가 같은 7번 슬롯을 재사용하더라도 generation이 증가한다.

```text
옛 handle = index 7, generation 3
새 handle = index 7, generation 4

옛 handle Lookup
-> index는 같지만 generation 불일치
-> nullptr
```

이 구조의 이점은 세 가지다.

1. DX11/DX12 native pointer를 상위 계층에서 숨긴다.
2. 삭제된 리소스의 옛 handle을 재사용하는 stale access를 찾는다.
3. `RHITextureHandle`과 `RHIBufferHandle`이 서로 다른 tag type이라 잘못 섞으면 컴파일 오류가 난다.

### 4.2 왜 resource table에 mutex가 없는가

`CRHIResourceTable`은 생성 시 owner thread id를 저장하고 Debug에서 모든 접근이 그 thread인지 assert한다. 현재 구조는 별도 render thread가 있는 것이 아니라, 기본적으로 main thread가 update 뒤 render까지 수행하는 single render-owner 구조다.

즉 현재 선택은 다음과 같다.

```text
여러 thread가 resource table을 동시에 수정 + mutex
```

가 아니라

```text
CPU worker는 계산/준비
RHI resource 생성·삭제·draw 제출은 한 owner thread
Debug assert로 위반 탐지
```

이다. 이 때문에 현재 snapshot은 “thread 분리 준비용 데이터 계약”이지, 이미 별도 render thread에 넘기는 double-buffered packet은 아니다.

### 4.3 그래픽 타입 누출은 어디까지 정리됐나

현재 public boundary를 `ID3D11`, `ID3D12`, `DX11Shader`, `DX11Pipeline`, D3D header 이름으로 감사하면 다음과 같다.

| 경계 | concrete graphics match |
|---|---:|
| `Client/Public` | `0 files` |
| `Shared` | `0 files` |
| `Engine/Public` | `5 files` |
| `Engine/Include` | `1 file` |

남아 있는 Engine public/header 경계는 `CEngineApp`, `FxStaticMeshRenderer`, `NormalPass`, `PlaneRenderer`, `ModelRenderer`, `GameInstance`이다. 즉 제품 계층인 Client와 gameplay truth 계층인 Shared로의 누출은 막았지만, Engine 자체의 public surface는 아직 완전히 backend-neutral하지 않다.

따라서 “RHI 경계 정리가 완료됐다”보다 다음 표현이 정확하다.

> Client/Public과 Shared의 concrete graphics 누출을 0으로 줄였고, Engine public legacy renderer 6개 지점을 후속 이관 대상으로 남겼습니다.

---

## 5. DX11과 DX12 backend가 실제로 다른 점

### 5.1 DX11: 즉시 context 모델

DX11 backend는 `SetPipeline`, `SetBindGroup`, `Draw`를 immediate context 호출로 바꾼다. 상태 전환 대부분은 driver가 관리한다.

RHI 계약에 존재하지만 현재 DX11 command list에서 no-op인 주요 항목은 다음과 같다.

- `Begin` / `End`
- `BeginRenderPass` / `EndRenderPass`
- `Dispatch`
- `TransitionResource`

### 5.2 DX12: 명시적 프레임 수명 모델

DX12 backend가 실제로 구현한 핵심은 다음과 같다.

- `kFrameCount = 2`
- 프레임마다 command allocator와 fence value 보유
- `BeginFrame`에서 해당 프레임 fence를 기다리고 allocator/list reset
- back buffer를 `PRESENT -> RENDER_TARGET`로 전환
- draw 명령 기록
- `EndFrame`에서 `RENDER_TARGET -> PRESENT`로 전환
- command list close/execute, fence signal, Present, 다음 frame index로 이동
- shader-visible SRV heap `1,024`, sampler heap `256`
- 두 프레임으로 나눈 frame ring 용량은 프레임당 SRV `512`, sampler `128`

하지만 다음 메서드는 DX12에서도 현재 no-op이다.

- `BeginRenderPass` / `EndRenderPass`
- generic `Dispatch`
- buffer/texture `TransitionResource`

즉 back buffer의 상태 전환은 device 내부에 직접 구현돼 있지만, 임의의 RHI resource를 command list 계약으로 전환하는 일반화는 아직 없다.

### 5.3 capability 표를 실측 지원표로 읽으면 안 된다

`RHI_MakeDefaultCapabilities(DX12)`는 async compute, bindless, explicit resource state, `maxFramesInFlight=3` 등을 기본값으로 적는다. 하지만 현재 DX12 device는 실제로 2-frame이고, generic dispatch/transition도 no-op이다. 이 capability를 읽어 기능을 선택하는 production 호출부도 확인되지 않았다.

따라서 capability 표는 현재 **설계 목표/profile metadata**에 가깝다. 실제 구현·hardware probe·conformance test를 통과한 지원표로 이력서에 쓰면 안 된다.

---

## 6. RenderWorldSnapshot은 어디까지 되었나

### 6.1 좋은 점: concrete graphics type이 없는 데이터 계약

`RenderWorldSnapshot`에는 다음 데이터가 들어간다.

- view/projection/view-projection과 camera 위치
- static mesh의 vertex/index buffer handle
- texture/sampler handle
- world matrix, tint, depth write 여부
- 미래용 FX/debug item vector

`ID3D11*`나 `ID3D12*`는 없다. 그래서 LoL과 Elden이 같은 `CRHISceneRenderer`에 서로 다른 장면 목록을 공급할 수 있는 토대가 된다.

### 6.2 현재 소비되는 것은 `meshes`뿐이다

구조체에는 `meshes`, `fx`, `debug`가 있지만 `CRHISceneRenderer::Render`는 현재 `snapshot.meshes`만 순회한다. FX와 debug vector는 아직 공용 scene renderer에서 소비되지 않는다.

또 LoL은 한 번에 통합 snapshot을 만들어 별도 render thread로 넘기지 않는다. 같은 `OnRender` 안에서 다음처럼 여러 지역 snapshot을 만들고 즉시 소비한다.

```text
Map snapshot 생성 -> 바로 Render
Champion snapshot 생성 -> 바로 Render
SceneObjects snapshot 생성 -> 바로 Render
```

따라서 현재 사실은 다음과 같다.

> snapshot 데이터 계약과 일부 static mesh bridge는 구현됐지만, 게임/렌더 thread 분리와 완전한 render-world snapshot은 아직 구현되지 않았다.

### 6.3 스킨드 모델이 제외되는 이유

`ModelRenderer::AppendRenderSnapshotMeshes`는 모델에 skeleton이 있으면 `0`을 반환한다. 현재 snapshot mesh item에는 다음 정보가 없기 때문이다.

- skinned vertex layout
- bone palette handle
- animator pose/version
- skinned pipeline/material variant

그래서 `--rhi-scene-only`에서는 정적 맵과 일부 정적 오브젝트를 RHI 경로로 볼 수 있지만, 일반적인 스킨드 챔피언·미니언은 snapshot에 들어가지 않는다. 이것은 production parity가 아직 아니라는 가장 직접적인 코드 증거다.

### 6.4 공용 SceneRenderer의 화면도 production 룩과 다르다

`CRHISceneRenderer`의 조명은 다음 한 줄 수준의 단순 반구형 근사다.

```hlsl
saturate(normal.y * 0.35 + 0.75)
```

production LoL 경로의 stylized shader, skinned shader, AO/material/FX 조합을 모두 재현한 렌더러가 아니다. 그래서 정확한 이름은 **backend-portable static scene prototype/bridge**이다.

---

## 7. 1,024본 StructuredBuffer는 무엇을 해결했나

기존 상수 버퍼 방식은 크기와 레이아웃 제약이 강하다. Winters의 DX11 production skinned path는 본 행렬을 `StructuredBuffer` SRV `t8`로 옮겼다.

현재 코드의 정확한 수치는 다음과 같다.

```text
최대 본 수             = 1,024
본 행렬 하나           = float4x4 = 64 bytes
전체 structured buffer = 1,024 x 64 = 65,536 bytes
업로드                  = D3D11_MAP_WRITE_DISCARD
초과 행렬               = 1,024에서 clamp
```

이것의 의미는 “본 수가 무제한”이 아니다.

> 한 skinned draw가 참조할 수 있는 공용 bone palette를 1,024개로 명시하고, 모델을 작은 bone palette 조각으로 쪼개지 않고도 큰 rig를 처리할 수 있게 한 것이다. 실제 캐릭터가 여러 submesh라면 draw call 자체는 submesh별로 발생할 수 있다.

따라서 이력서에는 “1,024본 1드로우 캐릭터”보다 다음 표현이 정확하다.

> DX11 skinned shader의 bone palette를 `StructuredBuffer` SRV로 이전해 한 draw가 최대 1,024개 본 행렬을 참조하도록 구현했습니다.

---

## 8. 실제 수치를 어떻게 읽어야 하나

### 8.1 Release DX11 기준선

2026-07-17 WRPL replay, uncapped, no-vsync, 1280x720, 6,000 frame 측정의 한 기준선은 다음과 같다.

| 항목 | 값 |
|---|---:|
| CPU Frame median | `1.686ms` |
| CPU Frame p95 | `2.382ms` |
| CPU Frame p99 | `2.999ms` |
| 유효 FPS | `563.7` |
| GPU median | `0.781ms` |
| `Draw::Total` | `488` |
| 프로파일러 overhead p95 | `0.020ms` |
| dropped events | `0` |

환경은 i5-13500HX, RTX 4060 Laptop, Windows 11이다. 이 캡처에서는 CPU p95 `2.382ms`가 GPU median `0.781ms`보다 커 CPU 쪽 병목 후보를 먼저 보는 것이 합리적이었다.
`Draw::Total 488`은 Engine의 통합 draw funnel과 raw draw counter를 합친 값이며 ImGui backend draw는 제외한다.

단, 이 수치는 다음을 증명하지 않는다.

- DX12가 DX11보다 빠르다.
- RHI 도입으로 frame time이 줄었다.
- 모든 정상 F5 게임플레이 장면의 대표값이다.

이것은 **동일 replay 조건에서 병목을 분리하기 위한 B등급 DX11 진단 기준선**이다.

### 8.2 CPU/GPU 분리를 증명한 사례

Animator를 lazy pose evaluation으로 바꾼 뒤 CPU `Update` scope는 다음처럼 줄었다.

```text
Update median: 0.723ms -> 0.177/0.172ms
감소율: 약 75.6%
GPU median: 0.781ms -> 0.903/0.782ms
Draw::Total: 488 -> 488/485
```

핵심 해석은 “렌더러가 빨라졌다”가 아니다.

> 컬링될 인스턴스의 bone pose를 Update에서 미리 만들지 않고 실제 bone upload/질의 시점에 한 번만 평가해 CPU 비용을 줄였고, GPU 시간과 draw 수가 거의 그대로여서 변화가 CPU animation 계산에서 왔음을 분리했다.

전체 frame median은 `1.686ms -> 1.316/1.076ms`였지만 동일 코드 두 실행도 약 `±18%` 변동했다. 그러므로 이력서의 가장 강한 수치는 재현된 scope 수준 `Update -76%`이고, 전체 frame은 범위와 변동성을 같이 말해야 한다.

### 8.3 GPU profiler 구조

DX11 device는 다음 계측을 갖는다.

- GPU timing ring `4 slots`
- 한 frame 최대 GPU pass `16개`
- 실제 LoL pass 이름 `11개`
- disjoint + frame begin/end timestamp
- pass별 begin/end timestamp
- pipeline statistics query
- `D3D11_ASYNC_GETDATA_DONOTFLUSH` 비차단 회수
- `GPU::FrameUs`, pass gauge, IA/VS/PS/CS 통계, draw/index/bind counter 방출

이 구조의 본질은 CPU timer로 GPU를 추측하지 않고, GPU query 결과를 몇 프레임 늦게 비차단으로 회수한다는 것이다.

---

## 9. 검증 보고서를 어디까지 믿어야 하나

과거 S17/S18 보고서에는 Debug build, CMake/MSBuild, 여러 실행 파일의 일정 시간 생존 smoke가 PASS로 남아 있다. 이것은 다음에는 유효하다.

- 컴파일·링크 가능
- DLL/리소스 경로가 최소 실행을 막지 않음
- 프로세스가 즉시 crash하지 않음

하지만 다음에는 부족하다.

- 화면이 올바른가
- DX11과 DX12 픽셀이 같은가
- skinned/FX/FoW/HUD가 빠짐없이 보이는가
- GPU validation error가 0인가
- DX12가 실제로 선택됐는가

현재 `Run-S17RhiValidation.ps1`의 `WintersElden_probe_dx12` 항목은 이름과 달리 `--rhi=dx12`를 전달하지 않고 `--scene=probe`만 전달한다. 프로세스 생존 후 kill하는 방식이며 selected backend도 strict하게 확인하지 않는다.

따라서 가장 정직한 결론은 다음과 같다.

> RHI/DX12 경로는 build와 제한된 smoke 이력이 있지만, 현재 harness만으로 strict backend identity와 visual parity가 입증된 상태는 아니다.

이번 학습 세션에서는 사용자 요청에 따라 새 build·runtime·pixel diff를 실행하지 않았다.

---

## 10. “완료”까지 남은 실질적인 단계

이 절은 구현 지시서가 아니라 현재 부채를 이해하기 위한 방향표다.

### 단계 1. 검증이 거짓 양성을 내지 않게 만들기

- DX12 smoke에 실제 `--rhi=dx12` 전달
- requested backend와 selected backend 불일치 시 실패
- fallback 허용 smoke와 strict smoke 분리
- Debug layer/validation error `0`을 gate로 기록

### 단계 2. RHI command 계약 닫기

- DX11/DX12 generic compute `Dispatch` 구현 또는 capability에서 미지원 처리
- buffer/texture별 tracked state와 `TransitionResource` 구현
- render pass begin/end의 load/store/attachment 계약 구현
- 정적 default capability 대신 device probe와 conformance 결과 사용

### 단계 3. snapshot 기능 동등성 닫기

- skinned vertex layout + bone palette handle 추가
- material/stylized lighting/AO 계약 추가
- FX/debug item 실제 소비
- map/champion/objects의 지역 snapshot을 하나의 frame packet으로 통합

### 단계 4. thread 분리는 마지막에

- 먼저 immutable frame packet과 RHI resource ownership을 확정
- double/triple-buffer snapshot과 frame lifetime 명시
- main/game thread와 render thread 사이 queue의 back-pressure 규칙 수립
- 그 뒤 계측해서 이득이 있을 때만 별도 render thread 채택

JobSystem 때와 같은 원칙이 적용된다. thread를 만드는 것 자체가 목표가 아니라 main thread의 실제 병목을 숨길 만큼 큰 render preparation workload가 있을 때만 분리한다.

### 단계 5. 시각·성능 parity gate

- 같은 camera/tick/seed의 DX11·DX12 screenshot capture
- HUD 포함/제외 두 종류의 pixel diff
- skinned, static, alpha, FoW, FX, post, UI 체크포인트
- GPU frame/pass median·p95와 draw/index 수 비교
- Debug/Release 모두 build 및 runtime gate

---

## 11. 이력서 문장으로 환전하기

### 11.1 현재 당장 쓸 수 있는 안전한 버전

> C++20 기반 `IRHIDevice`/command list와 64-bit index+generation 강타입 리소스 핸들을 설계하고, DX11 production 렌더러를 유지한 채 2-frame allocator/fence 및 1,024 SRV·256 sampler descriptor heap을 갖는 DX12 backend와 정적 메시 공용 SceneRenderer를 구축했습니다. 6,000-frame Release replay에서 CPU frame median `1.686ms`, GPU median `0.781ms`, `488 draws`를 분리 계측했으며, 스킨드·FX·visual parity가 남은 점진 이관 경계를 명확히 관리했습니다.

### 11.2 GPU 계측 중심 버전

> DX11 disjoint/timestamp 4-slot ring과 frame당 최대 16개 pass query, pipeline statistics, draw/index/bind counter를 자체 프로파일러에 통합해 LoL 렌더 frame의 11개 GPU pass를 비차단 계측했습니다. 6,000-frame Release replay에서 CPU median `1.686ms`, GPU median `0.781ms`, `488 draws`, profiler overhead p95 `0.020ms`, dropped event `0`을 기록해 CPU/GPU 병목을 분리했습니다.

### 11.3 스키닝·최적화 중심 버전

> DX11 skinned shader의 bone palette를 `StructuredBuffer` SRV로 이전해 한 draw가 최대 `1,024`개 본 행렬을 참조하도록 구현하고, 포즈 계산을 실제 bone upload/질의 시점의 lazy evaluation으로 전환했습니다. 동일 Release replay에서 `Update 0.723ms -> 0.177ms(-75.6%)`를 재현했으며 GPU median과 draw 수가 거의 유지돼 CPU animation 비용 제거임을 분리 검증했습니다.

### 11.4 아직 쓰면 안 되는 문장

- “DX11/DX12 완전 동등 멀티백엔드 렌더러 완성”
- “RHI 도입으로 FPS N% 향상”
- “Vulkan/Metal/Console 지원”
- “async compute와 bindless rendering 구현”
- “완전한 render thread와 double-buffered snapshot 구현”
- “LoL 전체가 RHI SceneRenderer로 렌더링”
- “1,024본 캐릭터 전체를 무조건 1 draw로 렌더링”

---

## 12. 면접에서 30초·2분으로 답하기

### 12.1 30초 답변

> Winters의 실제 LoL 렌더링은 현재 DX11 포워드 경로가 production이고, 이를 멈추지 않은 채 `IRHIDevice`, command list, generational handle, `RenderWorldSnapshot`을 추가해 DX12로 점진 이관했습니다. DX12에는 2-frame fence/allocator와 descriptor heap, 공용 정적 SceneRenderer까지 구현했지만 스킨드·FX·generic compute/transition·visual parity는 아직 남아 있습니다. 성능은 6,000-frame Release replay에서 CPU 1.686ms, GPU 0.781ms, 488 draws로 분리 계측했고, RHI 자체의 speedup은 주장하지 않습니다.

### 12.2 2분 답변

> 렌더러와 RHI를 먼저 구분했습니다. Renderer는 어떤 장면을 어떤 pass와 shader로 그릴지 결정하고, RHI는 buffer·texture·pipeline·draw를 DX11/DX12 공통 계약으로 표현합니다. 리소스는 raw D3D pointer 대신 하위 32-bit index, 상위 32-bit generation인 64-bit 강타입 handle로 관리해 backend 누수와 stale handle을 막았습니다.
>
> LoL 기본 경로는 DX11입니다. Depth/Normal prepass 뒤에 8방향 x 4단계 GTAO와 5x5 depth-aware blur를 compute로 처리하고, map·champion·unit·FoW·FX·post·HUD 순으로 forward rendering합니다. GPU timing은 4-slot query ring과 11개 pass marker를 `DONOTFLUSH`로 지연 회수해 CPU stall 없이 기록합니다.
>
> DX12 backend에는 2개 frame allocator/fence, back-buffer state transition, 1,024 SRV와 256 sampler heap, pipeline/bind group/draw까지 있습니다. 다만 generic Dispatch와 resource transition은 아직 no-op이고, 공용 snapshot renderer도 static mesh만 소비합니다. 스킨드 모델은 snapshot 계약에 bone palette가 없어 legacy DX11에 남아 있고, 현재 smoke harness도 backend identity와 pixel parity를 엄격하게 증명하지 못합니다. 그래서 이력서에서는 “완성된 DX12 port”가 아니라 “DX11 production을 유지한 점진 RHI 이관과 미완성 경계 관리”로 설명합니다.

---

## 13. 스스로 답해야 하는 확인 문제

다음 질문에 코드를 보지 않고 답할 수 있으면 이 도메인의 1차 이해가 끝난다.

1. Renderer, RHI, backend, shader의 역할을 식당 비유 없이 기술 용어로 각각 한 문장씩 설명할 수 있는가?
2. Server JobSystem의 worker가 job을 실행한 뒤 GPU가 자동으로 그리지 않는 이유는 무엇인가?
3. 왜 Winters의 렌더러를 forward + prepass 하이브리드라고 부르는가?
4. GTAO 한 픽셀이 최대 몇 개 depth sample을 보고, blur는 몇 개 이웃을 보는가?
5. 64-bit RHI handle의 index와 generation은 각각 무엇을 해결하는가?
6. 왜 resource table에 mutex 대신 owner-thread assert가 있는가?
7. DX12 backend에서 실제로 명시적인 부분과 아직 no-op인 부분을 각각 두 개 이상 말할 수 있는가?
8. `RenderWorldSnapshot`이 있는데도 render thread 분리가 완성됐다고 말할 수 없는 이유는 무엇인가?
9. `--rhi-scene-only`에서 스킨드 챔피언이 빠질 수 있는 코드상 이유는 무엇인가?
10. `1,024본` 수치가 “캐릭터 전체 1 draw”와 같은 말이 아닌 이유는 무엇인가?
11. CPU `1.686ms`, GPU `0.781ms`, `488 draws`는 무엇을 증명하고 무엇을 증명하지 않는가?
12. 왜 현재 S17 process-alive smoke만으로 DX12 visual parity를 주장할 수 없는가?

---

## 14. 코드·수치 근거 지도

| 주제 | 근거 |
|---|---|
| LoL CLI backend 기본값/Null 폴백 | `Client/Private/main.cpp`, `Engine/Private/Framework/CEngineApp.cpp` |
| frame/render 흐름 | `Engine/Private/Framework/CEngineApp.cpp`, `Client/Private/Scene/Scene_InGameRender.cpp` |
| RHI 계약 | `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h` |
| generational handle/table | `Engine/Public/RHI/RHIHandles.h`, `Engine/Public/RHI/CRHIResourceTable.h` |
| DX11 backend/GPU query | `Engine/Private/RHI/DX11/CDX11Device.cpp`, `.h` |
| DX12 frame/fence/heap/stub | `Engine/Private/RHI/DX12/DX12Device.cpp`, `.h` |
| capability 기본 profile | `Engine/Public/RHI/RHICapabilities.h` |
| snapshot 계약/공용 renderer | `Engine/Public/Renderer/RenderWorldSnapshot.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp` |
| 스킨드 snapshot 제외/1,024본 SRV | `Engine/Private/Renderer/ModelRenderer.cpp`, `Shaders/Skinned3D.hlsl` |
| GTAO/blur | `Engine/Private/Renderer/SSAOPass.cpp`, `Shaders/SSAO/GTAO_CS.hlsl`, `GTAO_Blur_CS.hlsl` |
| 프로파일 수치 | `.md/plan/performance/PROFILING_LEDGER.md`, `.md/build/profiling/2026-07-17_lazy-pose-eval/NOTION_PAYLOAD.md` |
| 기존 RHI smoke | `.md/build/2026-06-24_S18_RHI_SCENE_ONLY_PARITY_REPORT.md`, `Tools/Harness/Run-S17RhiValidation.ps1` |
| 장기 멀티백엔드 방향/감사 | `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `.md/architecture/WINTERS_UNREAL_STYLE_MULTI_BACKEND_RHI_ARCHITECTURE.md` |
