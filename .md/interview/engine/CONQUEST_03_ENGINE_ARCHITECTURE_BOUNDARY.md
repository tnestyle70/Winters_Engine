# Winters Engine 정복 03 — Engine 구조와 계층 경계

Session - Winters를 기능 목록이 아니라 소유권과 의존 방향으로 설명하고, 구현된 경계와 남은 결합을 구분한다.

작성일: 2026-07-19  
상태: `LEARNING` — 현재 코드·프로젝트 그래프·경계 lint 근거 확인 및 면접 환전 완료  
선행: `CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `CONQUEST_02_PERFORMANCE_NUMBERS.md`

---

# 0. 이번 도메인의 한 문장

Winters의 계층을 나누는 기준은 "어떤 기능인가?"보다 **"누가 그 데이터의 최종 결정을 소유하는가?"**다.

판정 질문은 두 개면 된다.

```text
이 코드가 gameplay truth를 만드는가?
아니면 이미 결정된 결과를 presentation하는가?
```

---

# 1. 다섯 계층을 가장 쉽게 이해하기

영화를 만든다고 생각하자.

## 1.1 Shared / GameSim = 규칙책

규칙책에는 다음이 적혀 있다.

- 이동 명령의 형태
- 공격과 스킬 규칙
- 체력과 쿨타임 데이터 구조
- 같은 입력을 같은 방식으로 계산하는 규칙
- Snapshot/Event 계약

규칙책은 화면을 그리지 않는다. DX11, ImGui, Client UI, Window를 몰라야 한다.

## 1.2 Server = 심판

Server는 규칙책을 실제로 집행하는 심판이다.

- Client 명령이 유효한지 검사
- 위치, HP, 피해량, 쿨타임 결정
- Bot이 만든 GameCommand도 같은 입구로 처리
- 결과를 Snapshot/Event로 전달

규칙만 있다고 경기가 저절로 진행되지는 않는다. Server가 30Hz Tick에서 규칙을 권위 있게 실행해야 실제 truth가 된다.

## 1.3 Engine = 촬영 장비와 공용 무대

Engine은 특정 게임의 승패 규칙이 아니라 여러 제품이 재사용할 실행 능력을 제공한다.

- Window와 Frame Loop
- Input primitive
- ECS primitive
- JobSystem
- RHI와 Renderer
- Resource와 Asset runtime
- UI rendering
- Profiler

카메라는 영화 줄거리를 모르고도 촬영할 수 있다. 같은 식으로 Engine은 "이 Champion의 Q가 몇 피해인가"를 몰라도 화면과 리소스를 처리할 수 있어야 한다.

## 1.4 Client = 제품별 연출자

LoL Client는 다음을 안다.

- LoL Scene과 Camera
- 사용자 입력을 GameCommand로 바꾸는 방법
- Snapshot을 Client visual state로 적용하는 방법
- interpolation과 제한적인 prediction
- Champion animation과 FX
- HUD와 제품별 UI

Client는 보여주는 방법을 소유하지만 최종 피해량과 위치 truth를 새로 만들면 안 된다.

## 1.5 Tools / Editor = 제작 공장

Tool은 런타임이 빠르고 안전하게 읽을 수 있는 결과물을 만든다.

- FBX/GLB import
- `.wmesh`, `.wskel`, `.wanim`, `.wmat`, `.wfx` cook
- Validator
- Map/Effect/Sequencer Editor

Tool에서 편집한 임시 상태가 곧 게임의 authoritative truth는 아니다. 검증과 cook을 거친 runtime contract가 제품에 들어간다.

---

# 2. 전체 흐름

```mermaid
flowchart LR
    U["사용자 입력"] --> C1["Client<br/>GameCommand 생성"]
    C1 --> S["Server<br/>30Hz 권위 실행"]
    GS["Shared / GameSim<br/>규칙·데이터 계약"] --> S
    S --> N["Snapshot / Event"]
    N --> C2["Client<br/>보간·애니·FX·UI"]
    C2 --> E["Engine<br/>Frame Loop·RHI·Renderer"]
    E --> G["GPU<br/>최종 화면"]
    T["Tools / Editor<br/>cook·validate"] --> E
    T --> GS
```

한 줄로 읽으면:

```text
Client Input
→ GameCommand
→ Server GameSim
→ Snapshot/Event
→ Client Visual
→ Engine Renderer
→ GPU
```

---

# 3. Truth와 Presentation

## 3.1 Gameplay Truth

게임의 정답이다.

- 실제 위치
- 실제 HP와 Mana
- 공격 적중 여부
- 피해량
- 스킬 쿨타임
- 투사체 충돌
- 사망과 부활
- 승패

권위 있는 생성 위치는 Shared 규칙을 실행하는 Server다.

## 3.2 Presentation

정답을 사용자에게 보여주는 방법이다.

- 모델 위치 보간
- Animation playback
- Hit FX
- Sound
- UI 숫자
- Camera shake
- Debug overlay

Client와 Engine이 담당한다.

## 3.3 같은 "위치"도 두 종류가 있다

```text
Server Transform = 충돌·공격 판정에 쓰는 정답 위치
Client Transform = Snapshot 사이를 부드럽게 보여주는 표시 위치
```

Client 표시 위치가 잠깐 앞서거나 부드럽게 움직일 수는 있다. 하지만 다음 Server Snapshot이 오면 최종 truth에 수렴해야 한다.

---

# 4. 실제 빌드 결과물

현재 Visual Studio 프로젝트 그래프에서 확인한 결과다.

## 4.1 Engine

`Engine/Include/Engine.vcxproj`

```text
ConfigurationType = DynamicLibrary
TargetName = WintersEngine
결과 = WintersEngine.dll + import library
```

## 4.2 GameSim

`Shared/GameSim/Include/GameSim.vcxproj`

```text
ConfigurationType = StaticLibrary
TargetName = WintersGameSim
결과 = WintersGameSim.lib
```

GameSim은 독립 실행 프로그램이 아니다. Client/Server/SimLab 같은 실행 주체가 링크해 사용하는 규칙 라이브러리다.

## 4.3 Client

`Client/Include/Client.vcxproj`

```text
ConfigurationType = Application
TargetName = WintersGame
EngineSDK/lib의 WintersEngine.lib 링크
GameSim ProjectReference
Engine ProjectReference는 없음
```

Client는 Engine 소스 프로젝트가 아니라 배포된 `EngineSDK/inc·lib·bin`을 소비하는 제품이라는 의도를 담았다.

장점:

- 공개된 SDK 표면만 보게 만들 수 있음
- Engine 내부 구현과 Client 제품 코드의 결합 감소
- 별도 제품에 Engine을 배포하는 방향과 맞음

비용:

- Client 프로젝트만 단독 빌드하면 오래된 EngineSDK lib를 링크할 수 있음
- Solution 경유 빌드와 SDK sync 규칙이 필요

## 4.4 Server

`Server/Include/Server.vcxproj`

```text
ConfigurationType = Application
TargetName = WintersServer
Engine ProjectReference
GameSim ProjectReference
```

Server는 현재 Engine의 JobSystem과 ECS backend 같은 infrastructure를 직접 조합하므로 두 프로젝트를 모두 참조한다.

## 4.5 실행 구조

```mermaid
flowchart TB
    E["WintersEngine.dll"]
    G["WintersGameSim.lib"]
    C["WintersGame.exe"]
    S["WintersServer.exe"]
    EL["WintersElden.exe 계열"]

    E --> C
    G --> C
    E --> S
    G --> S
    E --> EL
```

---

# 5. Engine이 Client 구현을 모르면서 실행하는 방법

핵심은 `IWintersApp` 인터페이스와 dependency inversion이다.

## 5.1 Client가 Engine 인터페이스를 구현

`Client/Public/GameApp.h:4-13`

```cpp
class CGameApp final : public IWintersApp
```

Client는 `OnInit`, `OnShutdown` 같은 제품별 행동을 구현한다.

## 5.2 Client가 Engine 진입점을 호출

`Client/Private/main.cpp:145-160`

```text
CGameApp 생성
→ EngineConfig 작성
→ WintersRun(&gameApp, config)
```

## 5.3 Engine은 인터페이스만 호출

`Engine/Private/WintersEngine.cpp:33-52`

```text
CGameInstance 초기화
→ CEngineApp 초기화
→ app->OnInit()
→ Engine Frame Loop
→ app의 필요한 hook 호출
```

Engine은 `CGameApp`, Champion, LoL Scene의 구체 구현을 알지 않는다. `IWintersApp*`만 안다.

현재 코드에는 다음 네 제품/도구 App 구현이 확인된다.

- LoL `CGameApp`
- Elden `CEldenRingApp`
- LoL `CLoLEditorApp`
- Elden `CEldenRingEditorApp`

이것은 Engine API가 한 제품 클래스에만 묶이지 않았다는 코드 근거다. 모든 제품 경로가 같은 완성도와 runtime 검증을 가졌다는 뜻은 아니다.

---

# 6. 의존 방향을 왜 지켜야 하는가

## 6.1 재사용

Engine이 Champion, Baron, LoL Packet을 include하면 Elden Client도 LoL 개념을 끌어안게 된다.

```text
나쁜 방향: Engine → LoL Client
좋은 방향: LoL Client → Engine의 공용 인터페이스
```

## 6.2 Server 권위

Client FX 코드가 피해량을 결정하면 화면 연출과 게임 규칙이 섞인다. Client 변조와 이중 실행, Replay 불일치 위험이 생긴다.

## 6.3 Headless 검증

GameSim이 Renderer/DX11을 include하면 Server soak와 SimLab도 GPU와 Window를 필요로 하게 된다. 결정론 테스트가 무거워지고 실패 원인이 섞인다.

## 6.4 빌드 영향 범위

공용 하위 계층이 제품 상위 계층을 include하면 작은 UI 변경이 Engine과 Server까지 재컴파일시킬 수 있다.

## 6.5 디버깅

소유자가 하나면 "누가 이 값을 마지막으로 썼는가"를 추적하기 쉽다. Truth와 presentation이 여러 곳에서 같은 값을 고치면 증상을 재현하기 어려워진다.

---

# 7. 현재 경계를 어떻게 강제하는가

## 7.1 Engine → 제품 include 감사

2026-07-19 현재 `Engine/Public`, `Engine/Private`, `Engine/Include`의 소유 h/hpp/cpp/inl 283개를 대상으로 제품 경로 include를 검색했다.

```text
Client/ Server/ Shared/ GameSim/ 직접 include = 0건
```

이 숫자는 semantic product vocabulary까지 0이라는 뜻은 아니다. §8의 Dragon/Baron 부채가 남아 있다.

## 7.2 Client/Public의 DX11 노출 감사

현재 Client/Public h/hpp/inl 173개 검색:

```text
ID3D11 또는 D3D11_ 노출 = 0건
```

제품 Public API가 DX11 concrete handle에 직접 묶이는 것을 막고 RHI 경계 안으로 가두기 위한 결과다.

## 7.3 Shared boundary PreBuild lint

`Tools/Harness/Check-SharedBoundary.ps1`은 Shared의 h/cpp/hpp/inl을 검사한다.

금지 대상:

- `ECS/` 직접 include
- `Engine_Defines.h`
- `Client/`, `Server/`
- `d3d11`, `dxgi`, `imgui`

허용 대상:

- `Shared/GameSim/Core/Ecs/*`
- `Shared/GameSim/Core/World/World.h`

이 두 경로는 Phase 7F 임시 adapter다.

스크립트는 GameSim.vcxproj Debug/Release PreBuild에 연결되어 위반 시 exit 1로 빌드를 막는다.

이번 read-only 실행 결과:

```text
[SharedBoundary] PASS
```

## 7.4 SDK에서 내부 Manager header 삭제

`UpdateLib.bat:38-39`는 Engine header를 SDK로 복사한 뒤 `*_Manager.h`를 제거한다.

Client가 내부 Manager를 직접 include하려 해도 SDK에 파일이 없으므로 컴파일 단계에서 실패하게 만든다. 규칙을 문서가 아니라 파일 부재로 강제한 방식이다.

---

# 8. 아직 완전 분리는 아니다

## 8.1 Shared World는 Engine CWorld alias

`Shared/GameSim/Core/World/World.h:11`

```cpp
using World = ::CWorld;
```

Shared/GameSim 대부분의 파일은 Engine ECS를 직접 include하지 않고 현재 10개의 `Core/Ecs` adapter를 통한다.

그러나 adapter 뒤 실제 backend는 여전히 Engine의 `CWorld`다.

```text
직접 include 위반 0
≠ Engine 의존 0
```

정확한 현재 상태:

> 전이 include 오염과 직접 결합은 adapter와 lint로 차단했지만, Shared 소유 결정론 ECS backend로 교체하는 마지막 절단은 남아 있다.

## 8.2 Engine UI에 LoL 어휘가 남아 있음

현재 실제 코드:

- `Engine/Public/Manager/UI/StatusPanelState.h`: Dragons, Barons
- `Engine/Private/Manager/UI/UI_Manager.cpp`: Dragon, Baron, Champion, Minion, Structure

Engine이 Client/Server header를 include하지는 않지만 semantic vocabulary가 제품에 묶인 그레이존이다.

개선 방향:

- Engine UI renderer는 일반 view data만 처리
- LoL 명칭과 score 의미는 Client view-state builder가 소유

## 8.3 경계 강제 수준이 균일하지 않음

- Shared 직접 include: PreBuild마다 강제
- Client/Public DX11: 현재 audit/harness 중심
- Engine semantic vocabulary: 문서와 감사 중심

모든 경계가 동일한 강도로 기계 강제된 상태는 아니다.

---

# 9. Client가 GameSim을 링크하면 Client도 Truth인가

아니다. 코드를 볼 수 있다는 사실과 최종 권위를 갖는 것은 다르다.

Client가 shared type, schema, presentation에 필요한 query를 사용할 수는 있다. 하지만 다음이 중요하다.

- 실제 authoritative mutation은 Server GameRoom Tick에서 실행
- ServerPrivate gameplay 값은 Server에만 compile
- Client 결과는 Snapshot/Event에 수렴
- local prediction은 임시 체감 계층

다만 Client에 gameplay 결과를 독립 확정하는 두 번째 실행 경로를 만들면 경계 위반이다. 단순히 같은 static library를 링크했다는 이유만으로 안전하다고 말할 수도 없다. 호출 경로와 데이터 소유권을 함께 감사해야 한다.

---

# 10. Server가 Engine을 참조해도 되는 이유

Server는 제품 실행기이자 composition root다. 현재 다음 infrastructure를 조합할 수 있다.

- Engine ECS backend
- JobSystem
- 공용 수학/primitive

그러나 deterministic domain인 Shared/GameSim 안으로 다음을 밀어 넣으면 안 된다.

- Worker/Fiber handle
- IOCP/Socket type
- Renderer/RHI
- Window/UI
- thread scheduling 정책

쉽게 말하면:

```text
Server는 "이 계산을 어떤 실행 장치로 돌릴지" 결정할 수 있음
GameSim은 "같은 입력이면 어떤 결과가 나와야 하는지"만 설명
```

---

# 11. 구현 완료와 미완성 경계

## 완료 또는 현재 근거가 강한 것

- Engine DLL, GameSim static lib, Client/Server application 분리
- `IWintersApp` 기반 제품→Engine dependency inversion
- Engine 제품 계층 직접 include 0건
- Client/Public DX11 concrete type 노출 0건
- Shared 직접 Engine/DX/제품 include PreBuild lint PASS
- Client Input→Server truth→Client visual 소유 방향
- LoL/Elden/Editor App 구현이 같은 Engine entry contract 사용

## 부분 완료

- Shared 직접 ECS include는 adapter로 절단했지만 backend는 Engine `CWorld`
- Client는 SDK 소비 구조지만 stale EngineSDK 가능성 존재
- Engine은 제품 header를 include하지 않지만 UI에 LoL 어휘 잔존
- 계층별 기계 강제 강도가 서로 다름

## 주장하면 안 되는 것

- Shared/GameSim이 Engine과 링크 수준까지 완전 독립
- Engine이 모든 제품 의미에서 완전 product-agnostic
- 모든 LoL/Elden/Editor 제품 경로가 동일 수준으로 runtime 검증됨
- Client가 GameSim을 링크하므로 authoritative gameplay도 Client에서 안전하게 실행 가능

---

# 12. 이력서로 환전하기

## 아키텍처 문장

> C++20 기반 `WintersEngine.dll`, 결정론 `WintersGameSim.lib`, Client/Server 실행 파일을 소유권 기준으로 분리하고, `IWintersApp` 역전 인터페이스를 통해 LoL·Elden·Editor 제품이 동일 Engine Frame/RHI 계약을 소비하도록 구성했습니다.

## 경계 강제 수치 포함

> Engine 소유 코드 283개에서 Client/Server/Shared 직접 include `0건`, Client/Public 173개 파일에서 DX11 concrete type 노출 `0건`을 확인하고, Shared의 Engine/DX/제품 include를 PreBuild lint로 차단해 경계 위반 시 빌드를 실패시키도록 구성했습니다.

## 부채와 판단까지 포함

> Shared/GameSim의 기존 80-file 직접 ECS 결합을 현재 10개 `Core/Ecs` adapter와 PreBuild lint 경계로 재라우팅해 직접 위반 `0건`을 만들었습니다. 다만 `World`가 Engine `CWorld` alias인 링크 의존은 잔존 부채로 분리해, “직접 include 0”과 “완전 독립”을 구분하여 관리했습니다.

주의: 기존 80-file 수치는 2026-07-09 dependency audit의 과거 상태, 10 adapter와 lint PASS는 현재 상태다.

---

# 13. 면접 답변으로 환전하기

## 30초 답변

> Winters는 기능이 아니라 소유권으로 계층을 나눴습니다. Shared/GameSim은 결정론 규칙, Server는 30Hz gameplay truth, Engine은 Window·ECS·Job·RHI 같은 제품 무지의 실행 능력, Client는 입력·보간·Animation·FX·UI, Tools는 cook과 validation을 소유합니다. Client Input은 GameCommand로 Server에 들어가고 Snapshot/Event가 Client visual로 돌아옵니다. Engine 제품 include와 Client/Public DX11 노출은 현재 각각 0건이며 Shared 경계는 PreBuild lint로 강제합니다.

## 1분 답변

> 판정 기준은 이 코드가 gameplay truth를 만드는지 presentation을 만드는지입니다. 피해량, 위치, 쿨타임은 Shared 규칙을 Server GameRoom이 30Hz로 권위 실행하고, Client는 Snapshot/Event를 받아 보간과 애니메이션, FX, UI로 표현합니다. Engine은 `IWintersApp`만 알고 제품 구현은 모르기 때문에 LoL Client, Elden Client와 Editor가 같은 `WintersRun`과 Frame/RHI 계약을 사용할 수 있습니다. 빌드도 Engine DLL, GameSim static lib, Client/Server application으로 분리했습니다. 경계는 Engine 제품 include 0건, Client/Public DX11 0건, Shared boundary PreBuild lint PASS로 확인했습니다. 다만 GameSim의 `World`가 아직 Engine `CWorld` alias이고 Engine UI에 Dragon/Baron 어휘가 남아 있어 완전 분리라고 과장하지 않습니다.

## 3분 답변 순서

1. Truth와 presentation 판정 질문
2. 다섯 계층의 소유권
3. runtime 데이터 흐름
4. DLL/static lib/application 빌드 그래프
5. `IWintersApp` dependency inversion
6. 세 가지 경계 강제 수치
7. CWorld alias와 LoL UI vocabulary 부채

---

# 14. 예상 꼬리 질문

## Q1. Engine과 Client를 왜 굳이 분리했나요?

두 번째 제품인 Elden이 생길 때 LoL Scene과 Champion 개념을 끌고 가지 않고 Window, RHI, Renderer, Resource 같은 공용 능력만 재사용하기 위해서다. 빌드 영향 범위와 테스트 경계도 줄어든다.

## Q2. 문서 규칙만으로 경계가 유지되나요?

아니다. Shared는 PreBuild lint, Client는 SDK에 내부 Manager header가 없는 구조, 그래픽스는 RHI와 audit으로 강제한다. 다만 계층별 강도가 균일하지 않아 추가 자동화가 남아 있다.

## Q3. GameSim이 Engine CWorld를 쓰는데 분리라고 할 수 있나요?

직접 include 경계와 domain ownership은 분리했지만 backend/link 분리는 미완성이다. `Core/Ecs` adapter로 교체 지점을 한정하고 regression을 lint로 막았으며, Shared 소유 backend 교체가 마지막 단계다.

## Q4. Client가 GameSim을 링크하면 치트 방지가 무너지지 않나요?

Client binary에 어떤 type이나 query code가 있다는 것과 결과 권위는 다르다. 중요한 것은 ServerPrivate 값, authoritative mutation 경로, Snapshot reconciliation이다. 물론 Client에 민감한 gameplay 값을 compile하거나 독립 truth 경로를 만들면 실제 문제가 되므로 데이터·호출 경계도 같이 감사한다.

## Q5. 왜 Server는 Engine을 직접 참조하나요?

Server는 composition root로서 ECS backend와 JobSystem infrastructure를 조합한다. 대신 Shared/GameSim 규칙에는 Engine Job/Fiber, IOCP, Renderer 같은 실행 정책과 플랫폼 type을 노출하지 않는다.

## Q6. Engine에 Dragon과 Baron이 있는데 product-agnostic한가요?

완전하지 않다. 제품 header 직접 의존은 0이지만 Engine UI view-state에 LoL 어휘가 남은 semantic coupling이다. generic objective view data와 Client-owned label/policy로 이동해야 할 부채로 기록했다.

## Q7. Client에 Engine ProjectReference가 없는 이유는 무엇인가요?

Client를 Engine source peer가 아니라 SDK consumer로 만들기 위해서다. 공개 surface만 보게 하는 장점이 있지만 stale SDK lib 위험이 생겨 Solution 경유 빌드와 sync 규칙이 필요하다.

---

# 15. 코드·문서 근거 지도

| 주장 | 근거 |
|---|---|
| 계층 의도 | `.md/architecture/WINTERS_CODEBASE_COMPASS.md` |
| 현재 빌드/의존 지도 | `.md/architecture/WINTERS_DEPENDENCY_MAP.md` |
| Engine DLL | `Engine/Include/Engine.vcxproj:24-47` |
| GameSim static lib | `Shared/GameSim/Include/GameSim.vcxproj:24-45` |
| Client SDK link와 GameSim ref | `Client/Include/Client.vcxproj:57-69,469-471` |
| Server Engine/GameSim refs | `Server/Include/Server.vcxproj:180-190` |
| Engine entry | `Engine/Private/WintersEngine.cpp:33-57` |
| 제품 interface | `Engine/Include/IWintersApp.h:23-40` |
| LoL 제품 구현 | `Client/Public/GameApp.h:4-13` |
| Shared boundary lint | `Tools/Harness/Check-SharedBoundary.ps1` |
| GameSim PreBuild 연결 | `Shared/GameSim/Include/GameSim.vcxproj:56-83` |
| 잔존 World alias | `Shared/GameSim/Core/World/World.h:1-12` |
| Engine UI product vocabulary | `Engine/Public/Manager/UI/StatusPanelState.h:12-17`, `Engine/Private/Manager/UI/UI_Manager.cpp` |
| SDK Manager purge | `UpdateLib.bat:38-39` |

---

# 16. 졸업 확인

1. Engine과 Client의 차이를 "기능"이 아니라 "소유권"으로 설명해보라.
2. Truth와 presentation의 예를 각각 세 개 말해보라.
3. `IWintersApp`이 왜 dependency inversion인지 설명해보라.
4. Shared boundary가 완료된 부분과 미완성인 부분을 구분해보라.
5. Engine에 Dragon/Baron 어휘가 남은 것이 왜 문제인지 설명해보라.

자기 말로 설명할 수 있으면 다음 `ECS와 EntityHandle`로 넘어간다.
