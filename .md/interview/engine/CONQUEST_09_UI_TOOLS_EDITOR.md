# CONQUEST 09 — UI · Tools · Editor

> 목표: 화면에 글자와 버튼을 그리는 기능, 개발 중 상태를 관찰·조정하는 도구,
> 게임 데이터를 만드는 독립 에디터를 서로 구분하고,
> Winters에 실제로 구현된 범위와 아직 설계에 머문 범위를 코드·파일·프로파일 수치로 설명한다.
>
> 상태: `LEARNING` — 현재 코드·리소스·과거 프로파일 읽기 감사와 면접 답변 작성 완료, 본인 말하기 확인 전
>
> 기준일: 2026-07-19
>
> 이번 감사 범위: 읽기 전용 코드·문서·리소스·프로파일 확인. 빌드, 실행, 저장 동작, 화면 캡처는 수행하지 않았다.

---

## 0. 가장 쉬운 결론부터

Winters의 UI·도구·에디터 상태를 한 문장으로 말하면 다음과 같다.

> LoL 런타임 UI는 Client가 만든 view state를 Engine에 전달하고, Engine이 `IRHIDevice*`를 받지만 현재 DX11만 허용하는 quad renderer·ImGui draw list·Lua 화면을 함께 그리는 전환기 구조다. ImGui 자체는 DX11/DX12 backend를 모두 지원하지만, quad/UI texture와 Lua 일부는 아직 DX11 native handle에 묶여 있다. 개발 도구는 기능은 많지만 F1~F12·숫자키·M에 흩어져 있고, 별도 실행형 LoL/Elden 에디터 2개가 존재하나 LoL은 편집 기능은 있으면서 undo·원자 저장이 없고, Elden은 transaction과 검증 패널은 있으면서 실제 viewport preview·gizmo·ray-pick이 아직 비어 있다.

이 문장을 이해하려면 먼저 세 가지를 분리해야 한다.

| 구분 | 쉬운 뜻 | Winters의 예 |
|---|---|---|
| Runtime UI | 플레이어가 게임 중 보는 화면 | 체력바, HUD, 상태창, 상점, 커서, 미니맵 |
| Tool | 개발자가 실행 중인 게임을 관찰·조정하는 화면 | Profiler, AI Debug, Balance Tuner, WFX Tool |
| Editor | 게임 밖에서 데이터를 만들고 저장하는 프로그램 | `WintersLoLEditor`, `WintersEldenRingEditor` |

세 가지가 모두 ImGui를 사용할 수는 있지만 목적과 책임은 다르다.

```text
Runtime UI = 플레이어에게 결과를 보여 준다.
Tool       = 개발자에게 상태를 보여 주거나 제한된 명령을 보낸다.
Editor     = 영속 데이터 파일을 만들고 고친다.
```

---

## 1. UI의 본질은 무엇인가

UI는 게임의 진실을 새로 계산하는 곳이 아니다.

예를 들어 체력바를 그릴 때 UI가 해야 할 일은 다음과 같다.

```text
서버가 계산한 체력
  → snapshot으로 Client에 복제
  → Client ECS의 체력 상태
  → 화면에 필요한 위치·현재 HP·최대 HP만 view state로 포장
  → Engine UI에 전달
  → 체력바 사각형과 글자를 그림
```

UI가 직접 “이 챔피언이 공격받았으니 HP를 100 줄이자”라고 판단하면 안 된다.
그 순간 Server/GameSim과 UI에 체력 진실이 두 개 생기기 때문이다.

### 1.1 Winters가 이 경계를 지키는 실제 예

`CScene_InGame::SyncWorldHealthBarsToEngineUI`는 Client ECS에서 다음 대상을 순회한다.

- Champion
- Minion
- Turret
- Nexus/Inhibitor 계열 Structure
- Jungle monster

그 뒤 각 대상을 `UIWorldHealthBarDesc`로 바꿔 `UI_Set_WorldHealthBars`에 전달한다.
Engine UI는 이 설명 배열을 받아 화면에 그린다.

핵심은 다음과 같다.

```text
Client bridge가 gameplay 구조를 안다.
Engine UI는 그리기용 설명을 안다.
```

상태창도 같은 방향이다. Client가 scoreboard row를 만들고 team·entity 기준으로 정렬한 뒤
`UI_Set_StatusPanelState`로 넘긴다.

### 1.2 완전히 깨끗한 경계는 아직 아니다

`CUI_Manager`는 `CWorld*`를 받아 보관하지만 현재 코드에서 component를 직접 조회하지는 않는다.
실제로는 새 world 여부를 판단해 HUD 통계를 초기화하고, `Render_Overlay` 실행 가능 여부를 막는 lifecycle gate로만 쓴다.

따라서 현재 판단은 다음과 같다.

| 질문 | 답 |
|---|---|
| Engine UI가 현재 ECS component를 직접 읽는가? | 확인한 코드에서는 아니다. |
| Client가 view state를 만드는가? | 그렇다. |
| Engine UI가 product-neutral한가? | 아니다. Actor HUD·Shop·Status·Ping 같은 LoL 의미가 `CUI_Manager`에 많이 들어 있다. |
| `CWorld*` 의존이 꼭 필요한가? | 현재 사용 방식만 보면 줄일 수 있는 lifecycle 부채다. |

즉 “view-data 경계는 대체로 지켰지만, generic Engine UI core로 완전히 분리된 것은 아니다”가 정확하다.

---

## 2. 현재 Runtime UI는 어떻게 그려지는가

현재 한 프레임의 UI 흐름은 다음과 같다.

```text
[Server/GameSim truth]
        |
        v
[Snapshot/Event]
        |
        v
[Client ECS + Client presentation state]
        |
        | ActorHUDState / StatusPanelState / UIWorldHealthBarDesc / MinimapFrameState
        v
[Engine CUI_Manager 또는 Client MinimapPanel]
        |
        +---- IRHIDevice-facing DX11 quad renderer
        +---- ImGui background/foreground draw list
        +---- Lua UI host
        `---- Client-specific minimap renderer
```

### 2.1 왜 RHI와 ImGui를 함께 쓰는가

현재 `CUI_Manager::Render_Overlay`는 `CUIRenderer`가 준비됐으면 먼저 quad를 그린다. 이름과 생성 인자는 RHI-facing이지만 `Initialize`는 DX11 backend만 허용하고 내부 리소스도 `ID3D11*`이므로 backend-neutral 구현은 아니다.

- world health bars
- actor HUD base elements
- Lua UI의 RHI image commands

그 뒤 ImGui draw list로 다음 계층을 더 그린다.

- damage floater
- match context HUD
- kill feed
- map ping
- HUD text overlay
- status panel
- ping wheel

따라서 현재 구조를 “전부 ImGui UI” 또는 “전부 RHI UI”라고 말하면 둘 다 틀린다.

> 현재 정답은 **DX11 quad base와 ImGui overlay가 공존하고 일부 API만 RHI-facing인 hybrid UI**다.

### 2.2 Lua는 무엇을 하는가

`CLuaUIHost`는 Lua script가 만든 UI command를 RHI 또는 ImGui overlay로 그리는 경로다.
그러나 texture를 만들 때 `DX11Device` native handle과 `ID3D11ShaderResourceView`를 직접 사용한다.

따라서 Lua를 쓴다는 사실과 RHI 중립이라는 사실은 별개다.

```text
Lua로 레이아웃/행동을 기술한다
    != texture/resource 경로까지 DX11/DX12 중립이다
```

### 2.3 현재 UI 규모가 왜 유지보수 신호인가

현재 Engine UI 구현 파일은 다음과 같다.

| 파일 | 현재 줄 수 | 의미 |
|---|---:|---|
| `UI_Manager.cpp` | 5,095 | 여러 HUD·상점·상태창·커서·ping을 한 manager가 담당 |
| `ActorHUDPanel.cpp` | 1,577 | actor HUD layout·RHI·text overlay |
| `LuaUIHost.cpp` | 751 | Lua command와 texture/UI bridge |
| `UIAtlasManifest.cpp` | 410 | atlas JSON parser와 UV 변환 |
| `Font_Manager.cpp` | 101 | font 관리 |

합계는 5개 `.cpp`, 7,934줄이다.

이 숫자는 “코드를 많이 썼다”는 자랑용 수치가 아니다.
오히려 `UI_Manager.cpp` 하나가 5천 줄을 넘는다는 사실은 다음 분리 필요성을 보여 준다.

- product-neutral UI core
- LoL HUD composition
- resource/atlas loading
- input/pointer interaction
- debug tuner
- Lua bridge

### 2.4 설계 문서와 현재 코드의 차이

`WINTERS_UI_PIPELINE_ARCHITECTURE.md`는 다음 retained-mode 계층을 목표로 한다.

```text
CUIRoot
  → CUIObject
    → Widget
      → UIRenderContext
        → UIRenderer
```

그러나 현재 repository에는 `Engine/Public/UI`와 `Engine/Private/UI`가 없고,
위 계층의 핵심 class도 구현돼 있지 않다.

| 항목 | 설계 문서 | 현재 코드 |
|---|---|---|
| generic retained widget tree | 목표 | 미구현 |
| `CUIRoot/CUIObject` | 목표 | 미구현 |
| runtime HUD | retained-mode로 이관 | `Manager/UI`의 hybrid 구조 |
| ImGui | 개발 도구 전용 | runtime overlay에도 사용 중 |
| backend-neutral UI texture | 목표 | DX11 native 경로 잔존 |

면접에서는 반드시 “목표 구조”와 “현재 구현”을 나눠 말해야 한다.

---

## 3. ImGui가 DX11과 DX12에서 어떻게 동작하는가

`CImGuiLayer`는 `IRHIDevice::GetNativeHandle`로 필요한 native object만 꺼낸다.

| backend | 필요한 native object | backend 호출 |
|---|---|---|
| DX11 | Device, DeviceContext | `ImGui_ImplDX11_*` |
| DX12 | Device, CommandQueue, CommandList | `ImGui_ImplDX12_*` |

DX12에서는 ImGui texture용 SRV descriptor heap allocator를 별도로 만들며 현재 capacity는 `64`다.
또 `NumFramesInFlight`는 `2`다.

### 3.1 이것은 RHI 추상화 위반인가

완전한 위반이라고 보기보다 제한된 escape hatch다.

ImGui 공식 backend 자체가 DX11/DX12 native object를 요구한다.
그래서 third-party integration layer 한 곳에서만 native handle을 꺼내는 것은 현실적인 선택이다.

문제는 native handle을 쓰는 범위가 넓어질 때 생긴다.

```text
허용하기 쉬운 곳
  CImGuiLayer 같은 third-party backend adapter

줄여야 하는 곳
  일반 HUD, Lua texture loader, gameplay presentation 곳곳
```

따라서 면접 답변은 다음이 안전하다.

> ImGui backend는 RHI의 제한된 native handle escape hatch로 DX11/DX12를 연결했다. 다만 runtime UI resource 생성까지 완전히 RHI화한 것은 아니며, Lua와 일부 UI texture 로딩에 DX11 의존이 남아 있다.

---

## 4. UI Atlas 수치를 어떻게 읽어야 하는가

현재 runtime resource 두 개를 읽기 전용으로 집계했다.

| manifest | texture 정의 | sprite 정의 | 세부 |
|---|---:|---:|---|
| `hud_atlas_manifest.json` | 4 | 26 | HUD bar·panel·stat icon 등 |
| `itemshop_atlas_manifest.json` | 2 | 250 | item icon 232 + shop chrome 18 |
| 합계 | **6** | **276** | item icon은 합계에 포함 |

추가로 다음 계약을 현재 파일에 대해 검사했다.

- sprite가 존재하는 texture ID를 참조하는가
- width/height가 0보다 큰가
- x/y/w/h가 atlas 경계를 벗어나지 않는가

결과는 두 manifest 모두 오류 `0건`이었다.

하지만 이 수치의 정확한 의미는 다음과 같다.

> 현재 두 JSON 파일의 참조·좌표 계약이 맞는다는 읽기 전용 inventory 결과다.

다음을 증명하지는 않는다.

- runtime에서 texture 6개가 모두 성공적으로 로드됐는가
- 모든 sprite가 실제 화면에서 올바른 위치에 보이는가
- stale resource가 없는가
- parser가 Unicode path와 모든 JSON escape를 올바르게 처리하는가

실제로 현재 parser는 범용 JSON library가 아니라 작은 수제 cursor이며,
sprite bounds·texture reference를 load 시점에 강제하지 않고 UTF-8 path도 byte 단위로 wide char에 옮긴다.
현재 ASCII 경로에는 맞지만 일반화된 asset validator라고 말할 수는 없다.

---

## 5. UI 성능 수치는 무엇까지 말할 수 있는가

과거 Release profiler analysis 두 개에서 다음 scope를 확인했다.

| capture | frames | `UI::RHIOverlay` median / p95 | `UIOverlay::Render` median / p95 | `Minimap::Render` median / p95 |
|---|---:|---:|---:|---:|
| `210708_539` | 6,000 | 0.0267 / 0.0435ms | 0.0586 / 0.0961ms | 0.04145 / 0.0701ms |
| `210812_050` | 6,000 | 0.0249 / 0.0428ms | 0.0549 / 0.0934ms | 0.0371 / 0.0692ms |

`ImGui::BeginFrame`은 각각 다음과 같다.

- median `0.0439ms`, p95 `0.09952ms`
- median `0.0423ms`, p95 `0.09482ms`

이 숫자만 보면 UI 구간이 작아 보인다. 그러나 두 capture는 모두 다음 이유로 공식 gate가 `false`다.

| 조건 | 실제 |
|---|---|
| 예상 해상도 | 1920×1080 |
| 실제 해상도 | 1280×720 |
| 최소 측정 시간 | 60초 |
| 실제 측정 시간 | 약 5.39초 / 5.14초 |
| `scenarioValid` | false |
| `gate.pass` | false |

따라서 이 수치는 이렇게 써야 한다.

> 내부 진단에서는 6,000프레임 동안 RHI UI overlay가 median 약 0.025~0.027ms, p95 약 0.043ms로 관측됐다. 다만 1280×720·약 5초 capture라 정식 1920×1080·60초 gate를 통과하지 못해 이력서 성능 성과로 채택하지 않았다.

그리고 scope는 중첩될 수 있으므로 `RHIOverlay + UIOverlay + Minimap`을 단순히 더하면 안 된다.

---

## 6. Tool의 본질은 무엇인가

도구는 단순히 “ImGui 창을 많이 만들었다”가 아니다.
좋은 도구는 다음 네 질문에 답해야 한다.

1. 무엇을 관찰하거나 바꾸는가?
2. 진실의 owner는 Client인가, Server인가, Engine인가?
3. 변경은 현재 세션만 유지되는가, 파일에 저장되는가?
4. 성공·실패를 어떤 값으로 확인하는가?

### 6.1 Winters 도구를 권한 기준으로 나누기

| 종류 | 쉬운 뜻 | 예 |
|---|---|---|
| Observer | 보기만 한다 | Profiler, Network Event Trace, 일부 Render Debug |
| Local session tuner | Client 화면만 임시 변경한다 | HUD layout, render option, model preview |
| Server command tool | Server authority에 typed command를 보낸다 | AI runtime tuning, balance hot-load 계열 |
| File authoring tool | JSON/WFX/Stage 같은 파일을 저장한다 | WFX tool, Stage editor |

이 구분이 없으면 `Save`, `Apply`, `Reload`라는 말이 위험해진다.

```text
Save Draft      = 파일만 저장
Apply Session   = 현재 세션만 변경
Save & Hot Load = 파일 저장 + Server reload + ack 확인
Reload Draft    = 파일을 다시 읽고 미저장 편집을 버림
```

### 6.2 현재 Client 도구의 규모와 문제

`Client/Private/UI`에는 현재 `.cpp` 16개, 총 11,390줄이 있다.

주요 도구는 다음과 같다.

- AI Debug / AI trace export
- Attack Speed Lab
- Champion Balance Tuner
- Combat Debug
- Debug Draw
- Effect Tuner / WFX Effect Tool / WFX asset catalog
- Map Tuner
- Minimap
- Model/Animation panel
- Render Debug
- Skill Timing
- Structure Tuner

기능 부족보다 더 큰 현재 문제는 진입과 책임이 흩어졌다는 점이다.

현재 입력 surface는 `F1~F12`, 숫자 `7/8/9`, `M`까지 총 16개 key route에 걸쳐 있다.
그중 일부는 Client scene, 일부는 Engine global loop, 일부는 camera가 직접 소유한다.

또 다음 문제가 있다.

- 숫자 7/8/9만 `WantCaptureKeyboard`를 확인하고 F-key와 M은 일관되지 않다.
- F1과 legacy bundle을 함께 열면 Render Debug가 한 프레임에 중복 호출될 수 있다.
- F3/F11/F12는 Engine global이므로 LoL에서 임의로 없애면 다른 제품과 에디터도 영향을 받는다.
- F10/9 legacy route는 여러 도구 창을 한꺼번에 호출한다.
- 구현은 있지만 현재 진입이 끊긴 panel도 있다.

따라서 도구 통합의 본질은 창 모양을 예쁘게 바꾸는 일이 아니다.

> visibility owner, authority, persistence, side effect를 한 곳에서 명확히 만드는 작업이다.

### 6.3 현재 수치가 바뀌는 중이라는 증거

WFX authoring root의 현재 working tree inventory는 다음과 같다.

| 항목 | 현재 읽기 결과 |
|---|---:|
| `.wfx` 파일 | 143 |
| emitter block | 508 |
| champion directory | 15 |
| JSON parse error | 0 |
| Git tracked WFX | 141 |
| 다른 working-tree WFX | 2 |

과거 문서의 `13 champions / 112 WFX / 452 emitters`는 당시 production audit 수치다.
현재 inventory와 분모가 다르므로 자동으로 최신 production 수치가 되지 않는다.

특히 현재 다른 작업에서 생긴 untracked WFX 2개가 있으므로,
Codex 세션 충돌을 피하려면 이 파일들을 수정하거나 “완료된 release denominator”로 흡수하면 안 된다.

안전한 설명은 다음과 같다.

> 2026-07-12 production audit에서는 13개 champion, 112 WFX, 452 emitter였다. 2026-07-19 working tree에는 143 WFX와 508 emitter가 보이지만 일부가 다른 세션의 미추적 산출물이므로 release 수치로 확정하지 않았다.

---

## 7. Editor의 본질은 무엇인가

에디터는 데이터를 화면에 보여 주는 프로그램이 아니라 다음 계약을 가진 프로그램이다.

```text
문서 열기
  → 선택
  → 편집
  → Undo/Redo
  → 검증
  → 안전한 저장
  → runtime이 같은 계약으로 읽음
```

여기서 가장 중요한 것은 “화면이 뜬다”가 아니다.

- 잘못된 데이터를 막는가
- 저장 도중 실패해도 원본을 잃지 않는가
- runtime과 같은 schema를 쓰는가
- 편집을 취소할 수 있는가
- dirty 상태를 알고 닫기 전에 경고하는가

---

## 8. WintersLoLEditor는 현재 어디까지 됐는가

`WintersLoLEditor`는 Client 내부 scene가 아니라 별도 CMake executable이다.
기본 backend는 DX11이며 `--rhi=dx12`, `--rhi=null` 선택도 받는다.

### 8.1 현재 구현된 기능

화면 구성은 menu bar와 3개 주요 panel이다.

| panel | 역할 |
|---|---|
| Palette | 무엇을 배치·편집할지 선택 |
| Hierarchy | 현재 Stage 항목 목록과 선택 |
| Inspector | 선택한 항목의 상세 값 수정·삭제 |

Palette의 authoring mode는 5개다.

1. Structure
2. Jungle
3. Minion Waypoint
4. NavGrid
5. Bush

추가로 다음이 구현돼 있다.

- 동일 LoL map mesh 렌더
- camera 이동
- ground plane mouse pick
- marker와 waypoint polyline overlay
- NavGrid 좌/우 drag painting
- `Ctrl+S` Stage + NavGrid 저장
- Stage + NavGrid load
- byte-level `Verify Roundtrip`
- dirty 표시

### 8.2 Stage binary 수치

Stage format은 다음 version 계약을 가진다.

| 항목 | 값 |
|---|---:|
| magic | `WSTG` |
| current version | 5 |
| minimum compatible version | 3 |
| v3 block | Structure, Jungle |
| v4 추가 | Minion Waypoint |
| v5 추가 | Bush |

Editor와 runtime은 `Shared/GameSim/Definitions/StageData.h`의 같은 loader/writer를 사용한다.
이것은 “에디터에서는 열리는데 게임에서는 깨지는” 별도 parser 위험을 줄인다.

### 8.3 NavGrid 수치

| 항목 | 값 |
|---|---:|
| cell | 512 × 512 = **262,144** |
| cell size | 0.5 world unit |
| 전체 영역 | 256 × 256 world unit |
| 저장 밀도 | cell당 1bit |
| bit payload | **32,768B = 32KiB** |
| file header | 20B |
| 예상 전체 file size | **32,788B** |
| version | 1 |

1byte를 cell 하나에 쓰면 payload만 256KiB가 필요하다.
1bit packing을 써서 32KiB로 줄였으므로 정확히 8분의 1이다.

### 8.4 `Verify Roundtrip`의 정확한 의미

현재 구현은 다음 순서다.

```text
원본 Stage file byte 읽기
  → 현재 memory document를 임시 file로 저장
  → 임시 file byte 읽기
  → size와 전체 byte를 memcmp
  → 임시 file 삭제
```

장점은 loader가 읽은 기존 version/header를 writer가 그대로 보존하는지 엄격하게 확인할 수 있다는 것이다.

하지만 이름 그대로의 완전한 semantic roundtrip은 아니다.

- 임시 file을 다시 loader로 열어 object 의미를 비교하지 않는다.
- 편집 후 실행하면 원본과 달라지는 것이 정상인데 mismatch가 난다.
- Stage만 확인하고 NavGrid는 확인하지 않는다.

따라서 “load-save byte identity verifier”라고 설명하는 편이 더 정확하다.

### 8.5 아직 완성되지 않은 부분

| 부채 | 현재 상태 | 위험 |
|---|---|---|
| Undo/Redo | 없음 | 잘못 편집하면 수동 복구 필요 |
| Stage+NavGrid 원자 저장 | 없음 | Stage 성공 후 NavGrid 실패 시 반쪽 저장 |
| semantic reload verify | 없음 | byte equality 외 의미 보존 검증 부족 |
| NavGrid dirty 분리 | 없음 | Stage dirty와 navigation 변경 의미가 섞임 |
| 실제 지형 ray-pick | ground plane 기준 | 높이 있는 지형 배치 정확도 제한 |
| Visual Studio solution target | 없음, CMake target만 존재 | 주 workflow와 발견성 차이 |

특히 `SaveAll`은 Stage를 먼저 직접 저장하고 그 다음 NavGrid를 저장한다.
NavGrid 저장이 실패하면 이미 Stage는 바뀌었고 document dirty도 false가 될 수 있다.

따라서 “두 파일을 저장한다”와 “두 파일을 transaction처럼 원자 저장한다”는 다르다.

---

## 9. WintersEldenRingEditor는 현재 어디까지 됐는가

`WintersEldenRingEditor`도 별도 CMake executable이다.
기본 backend는 DX12이며 DX11/null 선택을 받을 수 있다.

### 9.1 현재 panel 수와 역할

현재 `OnImGui`가 여는 panel은 11개다.

1. Viewport
2. Content Browser
3. World Cell
4. World Outliner
5. Details
6. Transaction Stack
7. FX Graph
8. Sequencer
9. World Partition
10. Boss Testing
11. Log

이 숫자만 보고 “11개 editor 기능이 완성됐다”고 말하면 안 된다.

- World Cell/Outliner/Details/Transaction은 실제 document 편집 기능이 있다.
- FX Graph/Sequencer/World Partition/Boss Testing은 validator 또는 probe다.
- Viewport와 Content Browser는 현재 placeholder다.

### 9.2 Transaction은 무엇을 보장하는가

현재 command type은 3개다.

| command | Do | Undo |
|---|---|---|
| Add Placement | 지정 index에 배치 | 다시 제거 |
| Delete Placement | 제거 | 원래 index에 복원 |
| Transform Placement | 새 transform 적용 | 이전 transform 복원 |

단순히 값만 되돌리지 않는다.

- 선택된 placement ID를 복구한다.
- delete undo 시 원래 배열 index에 넣는다.
- 새 command를 push하면 redo stack을 비운다.
- Details drag는 edit 종료 시 하나의 transform command로 commit한다.

이것이 editor transaction의 핵심이다.

> 사용자가 보는 문서 순서와 선택 상태까지 되돌려야 “되돌리기”가 된다.

### 9.3 Validator와 Probe는 무엇을 하는가

| panel | 실제 동작 |
|---|---|
| FX Graph | JSON load → emitter별 validation → compile 가능한 수 집계 |
| Sequencer | track/key/duration load → asset validation error 표시 |
| World Partition | streaming/partition system 생성 → source 1개 설정 → update 3회 → cell/visible instance/debug row 집계 |
| Boss Testing | AABB/OBB/Sphere overlap과 active/dodge frame window 계산 |

이들은 완성된 visual editor는 아니지만 Engine subsystem contract를 독립 실행 shell에서 확인하는 수단이다.

### 9.4 아직 완성되지 않은 부분

코드가 스스로 다음을 출력한다.

```text
Preview/gizmo/ray-pick are deferred.
```

실제로 `OnRender()`는 비어 있고 Viewport에는 `Preview pending`, Content Browser에는 `Asset catalog pending`이 표시된다.

| 부채 | 현재 상태 | 위험 |
|---|---|---|
| model viewport preview | 미구현 | 배치 결과를 실제 장면으로 확인 불가 |
| ray-pick/gizmo | 미구현 | 화면 직접 배치·변형 불가 |
| content browser scan/drag-drop | 미구현 | asset 발견·배치 workflow 미완성 |
| dirty state/close guard | 없음 | 저장 전 종료 위험 |
| atomic save | 없음 | `ofstream(trunc)` 직접 저장 중 실패 시 원본 위험 |
| transaction history limit | 없음 | 장시간 편집 시 command/history가 계속 증가 |
| full visual QA | 현재 세션 미수행 | 창이 뜨는 것과 사용 가능성은 별개 |

따라서 현재 상태의 정확한 이름은 다음과 같다.

> **document/transaction/validator가 있는 editor contract shell**이며, visual world editor는 아직 아니다.

---

## 10. 두 에디터를 한눈에 비교하기

| 항목 | LoL Editor | Elden Editor |
|---|---|---|
| executable | `WintersLoLEditor` | `WintersEldenRingEditor` |
| 기본 backend | DX11 | DX12 |
| 주 document | Stage + NavGrid | World Cell JSON |
| 실제 map/world render | LoL map과 marker/NavGrid render | `OnRender` 비어 있음 |
| 화면 배치 | ground plane pick | ray-pick deferred |
| Undo/Redo | 없음 | Add/Delete/Transform 3종 |
| 검증 | Stage byte identity | FX/Sequence/Partition/Hitbox probe |
| dirty guard | Stage dirty 표시 | 없음 |
| atomic save | 없음 | 없음 |
| 현재 강점 | runtime과 같은 Stage contract, 실제 배치/paint | command transaction과 subsystem probe |
| 현재 핵심 부채 | undo·원자 pair save | viewport·gizmo·asset browser·안전 저장 |

두 에디터의 강점을 합치면 목표 editor core가 보인다.

```text
LoL Editor의 실제 viewport/placement
  + Elden Editor의 command transaction
  + 공통 atomic document save
  + runtime과 같은 schema/validator
  = 재사용 가능한 Winters editor foundation
```

---

## 11. 이 도메인에서 얻은 설계 판단

### 판단 1 — UI와 Tool은 같은 ImGui를 써도 책임이 다르다

플레이어 HUD는 shipping presentation이고, profiler와 tuner는 개발 workflow다.
둘을 같은 manager와 input surface에 계속 쌓으면 Release 정책과 유지보수 경계가 흐려진다.

### 판단 2 — View state는 의존성 절단면이다

UI가 ECS와 Server schema를 직접 읽지 않고 Client bridge가 작은 view state로 바꾸면 다음 효과가 있다.

- Engine이 LoL gameplay type에 덜 묶인다.
- replay/local/snapshot source를 같은 UI가 그릴 수 있다.
- UI test data를 만들기 쉬워진다.
- authority truth를 UI가 중복 계산하지 않는다.

### 판단 3 — Native handle은 좁게 써야 한다

ImGui backend adapter에 native handle이 있는 것은 현실적이다.
일반 UI texture와 Lua loader까지 native DX11 object를 직접 쓰기 시작하면 DX12 전환 비용이 다시 퍼진다.

### 판단 4 — 도구의 핵심은 authority와 persistence다

슬라이더 수가 중요한 것이 아니다.
그 값이 Client local인지, Server session인지, canonical file인지와 성공 ack를 사용자가 알아야 한다.

### 판단 5 — Editor에서 Save는 기능이 아니라 transaction이다

Stage와 NavGrid를 둘 다 쓴다고 해서 안전한 저장은 아니다.
임시 파일, flush/close 확인, 검증, atomic replace, 실패 rollback까지 있어야 원본 보존 계약이 된다.

### 판단 6 — Process alive는 editor 완성 증거가 아니다

빌드 성공과 프로세스 생존은 첫 gate다.
viewport, 선택, drag, undo, dirty close, save/reload, runtime load까지 사람이 실제 workflow로 확인해야 한다.

---

## 12. 완성 방향 계획

이번 세션에서는 구현하지 않는다. 방향과 종료 조건만 정한다.

### 단계 A — 현재/목표 구조를 먼저 고정

- `Manager/UI` hybrid를 current로, retained widget architecture를 target으로 명시한다.
- UI panel이 gameplay truth를 계산하지 않는 view-state rule을 유지한다.
- `CUI_Manager`의 product semantics와 generic primitive 후보를 분류한다.

종료 조건:

- 모든 runtime UI surface가 owner·input view·render path·resource owner로 표에 들어간다.
- “현재 구현”과 “계획”이 문서에서 섞이지 않는다.

### 단계 B — RHI resource 경계 닫기

- Lua/UI texture loader의 DX11 SRV 직접 생성을 RHI texture/view handle로 이동한다.
- native handle은 ImGui backend adapter에만 남기는 방향으로 줄인다.
- DX11/DX12에서 같은 atlas·layout 계약을 사용한다.

종료 조건:

- 일반 runtime UI code에서 `ID3D11*` 검색 결과가 0이거나 승인된 adapter 목록에만 존재한다.
- DX11/DX12 Debug/Release에서 atlas load failure와 descriptor leak이 없다.

### 단계 C — Retained UI vertical slice

- `CUIRoot → CUIObject → Widget → UIRenderContext` 최소 core를 만든다.
- 기존 HUD 전체를 한 번에 옮기지 않고 작은 vertical slice 하나를 이전한다.
- 이전 slice의 old draw path를 삭제해 이중 renderer를 만들지 않는다.

좋은 첫 후보:

- 단순 progress bar가 있는 world health bar 한 종류
- 또는 상호작용이 적은 match context HUD

종료 조건:

- layout/update/render/input 책임이 분리된다.
- 기존과 신규 경로가 같은 화면을 중복해서 그리지 않는다.
- current profile scope와 같은 분모로 regression을 비교한다.

### 단계 D — Tool Hub와 권위 표준화

- 일반 진입을 F1 Hub로 모으고 WFX F7은 보호된 별도 workflow로 유지한다.
- Observer / Local Session / Server Authority / File Authoring badge를 표시한다.
- `Reload Draft`, `Save Draft`, `Apply Session`, `Save & Hot Load`를 실제 side effect에 맞춘다.
- Engine global F3/F11/F12는 product policy를 만든 뒤 LoL만 application-owned로 이동한다.

종료 조건:

- active surface마다 대체 page와 parity ledger가 있다.
- 한 panel이 한 프레임에 중복 Render되지 않는다.
- keyboard capture 정책이 일관된다.
- 다른 product/editor의 shortcut을 깨뜨리지 않는다.

### 단계 E — LoL Editor를 production-safe하게 만들기

- Add/Delete/Transform/NavPaint command transaction을 도입한다.
- Stage와 NavGrid를 임시 파일에 각각 쓰고 둘 다 검증한 뒤 교체한다.
- byte identity와 semantic reload 검증을 분리한다.
- Stage dirty와 NavGrid dirty를 구분한다.
- 실제 map surface ray-pick과 선택 UX를 검증한다.

종료 조건:

- 100회 add/delete/transform/nav paint undo-redo에서 document hash가 원상복구된다.
- Stage 또는 NavGrid 저장 실패를 주입해도 기존 두 파일이 보존된다.
- 저장 후 editor reload와 runtime load 결과가 같은 hash/entry count다.

### 단계 F — Elden Editor를 visual editor로 닫기

- content browser `.wmesh` catalog와 drag-drop을 구현한다.
- viewport preview, ray-pick, transform gizmo를 연결한다.
- dirty close guard, atomic JSON save, bounded transaction history를 넣는다.
- validator 결과에서 해당 object/panel로 이동할 수 있게 한다.

종료 조건:

- asset 발견 → drag 배치 → gizmo 변형 → undo/redo → atomic save → reload가 한 workflow로 닫힌다.
- DX12 default와 DX11 fallback에서 같은 document 결과를 만든다.

### 단계 G — 검증 matrix

| 제품 | Debug DX11 | Release DX11 | Debug DX12 | Release DX12 |
|---|---|---|---|---|
| LoL Client runtime UI | 필수 | 필수 | 목표/지원 범위 확인 | 목표/지원 범위 확인 |
| LoL Editor | 필수 | 필수 | fallback 확인 | fallback 확인 |
| Elden Editor | fallback 확인 | fallback 확인 | 필수 | 필수 |

각 칸은 다음을 따로 닫는다.

1. compile/link
2. process startup
3. atlas/resource load
4. input capture
5. visual screenshot
6. edit/undo/save/reload workflow
7. profiler capture
8. shutdown leak/descriptor warning

성능 채택 gate는 최소 1920×1080, 60초, 같은 scene·roster·UI 조건으로 다시 잡는다.

---

## 13. 이력서 문구

### 13.1 현재 코드로 가장 안전한 버전

> DX11/DX12 ImGui backend를 RHI native-handle adapter로 통합하고, Client가 생성한 HUD view state를 Engine의 현재 DX11 전용 quad·ImGui overlay·Lua UI 경로로 렌더링하는 hybrid UI pipeline을 구성했습니다. 현재 리소스 기준 6개 atlas texture와 276개 sprite 정의를 관리하고, LoL Stage/NavGrid와 Elden World Cell을 편집·검증하는 독립 실행형 editor 2종을 분리했습니다.

### 13.2 설계 판단과 한계를 함께 보이는 버전

> Runtime HUD의 gameplay 조회를 Client view-state bridge로 분리하고 DX11/DX12 ImGui layer, atlas 기반 HUD/상점, 독립 LoL·Elden editor를 구성했습니다. 코드 감사에서 runtime UI가 RHI·ImGui·Lua 혼합 구조이고 Lua texture path에 DX11 의존이 남아 있음을 확인해, native handle 격리·retained widget vertical slice·tool authority/persistence 표준화·atomic editor save를 후속 완료 기준으로 수립했습니다.

### 13.3 Editor 수치를 강조한 버전

> 별도 실행형 LoL/Elden editor 2종을 Engine CMake target으로 분리했습니다. LoL editor는 Structure·Jungle·Minion Waypoint·NavGrid·Bush 5개 authoring mode와 512×512 1-bit NavGrid(262,144 cells, 32KiB payload), Stage v3~v5 byte roundtrip을 지원하고, Elden editor는 Add/Delete/Transform 3종 command transaction과 11개 document·validation panel을 구성했습니다.

이 문장 뒤에는 반드시 한계를 덧붙일 준비를 한다.

> LoL editor는 undo와 Stage/NavGrid 원자 저장이 남았고, Elden editor는 transaction·validator shell까지이며 viewport preview/gizmo/ray-pick은 아직 deferred 상태입니다.

### 13.4 성능 수치를 넣고 싶다면

현재는 이력서 본문보다 면접 보조 근거로만 사용한다.

> 6,000-frame 내부 진단 2회에서 RHI UI overlay를 median 0.0249~0.0267ms, p95 0.0428~0.0435ms로 관측했습니다. 다만 1280×720·약 5초 capture로 정식 1920×1080·60초 gate를 충족하지 않아 성능 개선 성과로는 채택하지 않았습니다.

이것은 “숫자를 얻었다”보다 “쓸 수 없는 숫자를 걸러냈다”는 측정 판단 사례다.

---

## 14. 면접에서 하지 말아야 할 말

| 위험한 표현 | 왜 틀리는가 | 안전한 표현 |
|---|---|---|
| retained UI system을 완성했다 | 목표 class가 아직 없다 | retained-mode 목표와 hybrid current를 분리했다 |
| UI가 완전히 RHI 중립이다 | `CUIRenderer::Initialize`가 DX11만 허용하고 Lua/UI texture도 DX11 native 경로다 | ImGui backend만 DX11/DX12이고 quad/resource path는 이관 중이다 |
| UI를 0.02ms로 최적화했다 | valid A/B·공식 gate가 없다 | invalid diagnostic capture에서 그 규모가 관측됐다 |
| editor 2개를 완성했다 | 각자 큰 미완성 항목이 있다 | 독립 shell과 vertical 기능을 구현했다 |
| Elden world editor가 viewport 편집을 지원한다 | `OnRender`가 비었고 deferred 문구가 있다 | document/transaction/validator shell이다 |
| LoL editor는 안전하게 두 파일을 저장한다 | pair atomicity가 없다 | Stage와 NavGrid를 순차 저장하며 atomicity가 후속 과제다 |
| 현재 production WFX가 112개다 | 현재 working tree와 분모가 다르다 | 112는 7/12 audit, 현재 inventory는 별도다 |
| atlas 검증 0건이 runtime 성공을 증명한다 | 좌표·참조만 읽기 검사했다 | 현재 JSON reference/bounds 오류 0건이다 |

---

## 15. 30초 답변

> Winters의 UI는 Client가 서버 복제 상태를 HUD view state로 만들고 Engine이 현재 DX11 전용 quad, ImGui overlay, Lua 경로로 그리는 hybrid 구조입니다. ImGui는 DX11/DX12를 모두 지원하지만 quad renderer와 Lua texture의 DX11 의존, 5천 줄 규모의 UI manager가 남아 있어 retained widget과 RHI resource 경계를 다음 단계로 보고 있습니다. 도구는 authority와 저장 범위를 기준으로 Observer·Session Tuner·Server Command·File Authoring으로 분류했고, 별도 LoL/Elden editor 2종은 각각 실제 Stage/NavGrid 편집과 command transaction/validator를 갖지만 원자 저장과 visual viewport는 아직 완료 과제입니다.

---

## 16. 2분 답변

> 먼저 Runtime UI, Tool, Editor를 분리해서 봤습니다. Runtime UI는 gameplay truth를 만들면 안 되기 때문에 Server snapshot을 받은 Client가 ECS 상태를 `ActorHUDState`, `StatusPanelState`, `UIWorldHealthBarDesc` 같은 view state로 포장하고 Engine UI가 그리게 했습니다. 현재 렌더링은 순수 ImGui도 완전한 RHI도 아니고, 체력바와 HUD base는 `IRHIDevice*`를 받지만 현재 DX11 전용인 quad renderer로 그리고 글자·상태창·ping·damage floater는 ImGui draw list로 더하며 Lua UI도 함께 쓰는 hybrid 구조입니다.
>
> ImGui layer는 RHI native handle escape hatch를 한 adapter에 모아 DX11과 DX12 backend를 선택하고, DX12에는 64-slot SRV descriptor allocator를 둡니다. 다만 Lua와 일부 UI texture 생성이 아직 DX11 SRV를 직접 써서 runtime UI 전체가 RHI 중립이라고 말하지는 않습니다. 현재 atlas inventory는 6 textures, 276 sprite definitions이고 참조·bounds 오류는 0건이지만 이는 JSON 정적 검사이지 runtime visual 증명은 아닙니다.
>
> 개발 도구는 기능보다 authority와 persistence를 먼저 분류했습니다. Profiler 같은 observer, Client session tuner, Server typed-command tool, WFX/Stage file authoring은 같은 Apply라는 말로 묶으면 안 됩니다. 현재 16개 key route로 흩어진 진입을 F1 Hub로 모으되 WFX F7과 다른 제품의 Engine global key를 안전하게 보존하는 계획입니다.
>
> 에디터는 별도 executable 2개입니다. LoL editor는 5개 authoring mode와 512×512 1-bit NavGrid, Stage v3~v5 byte identity 검증이 있지만 undo와 Stage/NavGrid atomic save가 없습니다. Elden editor는 Add/Delete/Transform transaction과 11개 panel이 있지만 viewport preview, gizmo, ray-pick이 deferred입니다. 그래서 다음 완료 기준은 RHI texture 경계, retained UI vertical slice, tool authority 표준, 두 editor의 atomic save와 실제 visual workflow입니다.

---

## 17. 예상 꼬리 질문

### Q1. 왜 Client가 view state를 만들어야 하나요?

Server/GameSim schema와 ECS component를 generic UI가 직접 알지 않게 하기 위해서다.
Client는 presentation owner이므로 복제 상태를 화면용 구조로 바꾸고, UI는 그 값만 표현한다.

### Q2. RHI가 있는데 native handle을 쓰면 추상화 실패 아닌가요?

Third-party backend가 native object를 요구하는 지점에는 제한된 escape hatch가 필요하다.
실패 기준은 handle 존재 자체보다 일반 runtime code 전체로 퍼지는 것이다.
Winters는 ImGui adapter에는 합리적이지만 Lua texture path까지 퍼진 부분은 줄여야 한다.

### Q3. 왜 Runtime HUD에 ImGui를 쓰는 것이 문제인가요?

당장 틀린 것은 아니지만 shipping layout, input, animation, accessibility, batching을 tool framework에 의존하게 된다.
그래서 도구는 ImGui에 남기고 runtime HUD는 retained widget/RHI path로 옮기는 것이 장기 방향이다.

### Q4. 6,000프레임이면 충분하지 않나요?

표본 개수만 많아도 실제 시간은 약 5초였다. 해상도도 목표보다 낮고 scenario gate가 false였다.
frame 수, 시간, 해상도, scene, roster, build, capture overhead를 함께 맞춰야 비교 가능한 수치다.

### Q5. Atlas 276개는 무엇을 증명하나요?

현재 두 manifest에 276개 sprite 정의가 있고 참조·경계 계약이 맞다는 것을 증명한다.
실제 texture load, draw correctness, 사용 여부까지는 증명하지 않는다.

### Q6. LoL roundtrip이 왜 semantic 검증이 아닌가요?

원본 bytes와 현재 document를 다시 저장한 bytes를 비교할 뿐, 임시 file을 다시 load해 구조적 의미를 비교하지 않기 때문이다.

### Q7. Stage와 NavGrid 저장을 어떻게 원자화하나요?

둘 다 같은 세대의 temp 파일에 쓰고 각각 close·header·reload/hash를 검증한 뒤,
기존 파일 backup/replace 순서를 transaction처럼 관리한다. 하나라도 실패하면 기존 pair를 유지한다.

### Q8. Elden transaction의 좋은 점은 무엇인가요?

값뿐 아니라 selection과 insertion index를 복원한다. Editor undo는 데이터 값만이 아니라 사용자가 보던 문맥까지 돌려야 한다.

### Q9. transaction stack의 현재 문제는 무엇인가요?

개수와 memory budget이 없고 history label도 계속 증가한다. command merge와 bounded history, save checkpoint가 필요하다.

### Q10. Tool Hub를 만들 때 가장 위험한 것은 무엇인가요?

기존 창을 지우면서 숨은 side effect나 save/command 기능을 잃는 것이다.
그래서 control·owner·side effect·persistence·replacement page를 기록한 parity ledger가 먼저 필요하다.

---

## 18. 본인 확인 문제

아래 질문에 코드 없이 자기 말로 답할 수 있어야 이 도메인이 `UNDERSTOOD`가 된다.

1. Runtime UI, Tool, Editor의 차이를 각각 한 문장으로 말해 보라.
2. Server HP가 world health bar가 되기까지 데이터 흐름을 말해 보라.
3. 현재 UI가 hybrid라는 뜻을 말해 보라.
4. ImGui native handle이 허용 가능한 범위와 위험한 범위를 나눠 보라.
5. 6 textures / 276 sprites가 증명하는 것과 증명하지 않는 것을 말해 보라.
6. 6,000-frame UI 수치를 이력서 성과로 못 쓰는 이유를 말해 보라.
7. Observer, Session Tuner, Server Command, File Authoring tool을 하나씩 예로 들어라.
8. LoL NavGrid의 cell 수, payload 크기, 1bit packing 이득을 계산해 보라.
9. LoL `Verify Roundtrip`이 실제로 무엇을 비교하는지 말해 보라.
10. Stage+NavGrid 순차 저장이 왜 원자적이지 않은지 말해 보라.
11. Elden transaction command 3종과 selection/index 복원의 이유를 말해 보라.
12. Elden editor를 아직 visual world editor라고 부를 수 없는 근거를 말해 보라.
13. 두 editor의 강점을 합친 공통 foundation을 설계해 보라.
14. UI/Tool/Editor를 완성한다면 첫 vertical slice와 verification gate를 말해 보라.

---

## 19. 근거 파일

| 주제 | 경로 |
|---|---|
| UI 경계와 목표 방향 | `.md/architecture/WINTERS_CODEBASE_COMPASS.md` |
| retained UI 목표 설계 | `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md` |
| tool 제품 설계 기준 | `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md` |
| ImGui DX11/DX12 adapter | `Engine/Private/Editor/ImGuiLayer.cpp` |
| frame global shortcuts | `Engine/Private/Framework/CEngineApp.cpp` |
| UI facade | `Engine/Include/GameInstance.h`, `Engine/Private/GameInstance.cpp` |
| hybrid runtime UI | `Engine/Public/Manager/UI/UI_Manager.h`, `Engine/Private/Manager/UI/UI_Manager.cpp` |
| RHI UI renderer | `Engine/Private/Renderer/UIRenderer.cpp` |
| Actor HUD | `Engine/Private/Manager/UI/ActorHUDPanel.cpp` |
| Lua UI와 DX11 texture 경로 | `Engine/Private/Manager/UI/LuaUIHost.cpp` |
| atlas parser | `Engine/Private/Manager/UI/UIAtlasManifest.cpp` |
| health/status view-state bridge | `Client/Private/Scene/Scene_InGame.cpp` |
| minimap build/render | `Client/Private/Scene/Scene_InGameRender.cpp`, `Client/Private/UI/MinimapPanel.cpp` |
| 현재 tool routing | `Client/Private/Scene/Scene_InGameImGui.cpp` |
| tool suite 통합 계획 | `.md/plan/2026-07-19_IMGUI_TOOL_SUITE_DOMAIN_CONSOLIDATION_PLAN.md` |
| LoL editor scene | `LoLEditor/Private/LoLMapEditorScene.cpp` |
| LoL Stage document | `LoLEditor/Private/World/LoLStageDocument.cpp` |
| shared Stage contract | `Shared/GameSim/Definitions/MapDataFormats.h`, `Shared/GameSim/Definitions/StageData.h` |
| NavGrid contract | `Engine/Public/Manager/Navigation/NavGrid.h`, `Engine/Private/Manager/Navigation/NavGrid.cpp` |
| Elden editor scene | `EldenRingEditor/Private/EldenRingEditorScene.cpp` |
| Elden document | `EldenRingEditor/Private/World/WorldCellDocument.cpp` |
| Elden transaction | `EldenRingEditor/Public/World/EditorTransaction.h`, `EldenRingEditor/Private/World/EditorTransaction.cpp` |
| UI diagnostic profiles | `Profiles/profiler_20260717_210708_539_analysis.json`, `Profiles/profiler_20260717_210812_050_analysis.json` |

---

## 20. 이 챕터의 최종 한 줄

> Winters의 UI·도구·에디터 경험은 “ImGui 창을 많이 만들었다”가 아니라, Server truth를 Client view state로 절단해 hybrid HUD로 표현하고, 도구의 authority·persistence를 분류하며, 별도 editor 2종의 실제 구현과 미완성 계약을 수치로 감사해 retained UI·RHI resource·atomic authoring workflow의 완료 기준을 세운 경험이다.
