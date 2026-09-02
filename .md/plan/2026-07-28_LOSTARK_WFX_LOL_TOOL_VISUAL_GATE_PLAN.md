Session - Lost Ark 수동 WFX를 LoL 기존 CFxSystem 경로에서 실제 픽셀로 검증한다
좌표: 신규 좌표 후보 · 축: C7 권위와 정합성 · C8 검증이 병목
관련: 2026-07-28_LOSTARK_WFX_HUD_ELDEN_SHOWCASE_PLAN.md, 2026-07-28_LOSTARK_WFX_HUD_ELDEN_SHOWCASE_RESULT.md

## 1. 결정 기록

① 문제·제약: Elden 진단 경로는 WFX 3 emitter와 texture load까지 성공했지만 사용자 캡처의 실제 이펙트 픽셀은 0개였다. LoL에는 이미 F7 `WFX Effect Tool`과 `CFxSystem` 정상 렌더 경로가 있다.
② 순진한 해법의 실패: Limgrave의 축약 렌더러를 계속 고치면 제품별 두 번째 FX 경로를 확장하면서도 LoL 실제 runtime 계약을 검증하지 못한다.
③ 메커니즘: 동일 JSON을 `Data/LoL/FX/LostArk/BFX_Pilot`에 authoring copy로 두고, repo root working directory의 replay client에서 `Load -> Preview Edited`를 실행한다.
④ 대조: 별도 `WintersLOL Editor.exe`나 Cascade 변환기는 만들지 않는다. 현재 editor surface인 `WintersGame.exe` 내부 F7 workflow를 그대로 쓴다.
⑤ 대가: 수동 재구성 1개의 3-emitter parse와 로컬 replay의 최소 1-emitter visual gate만 증명한다. F7은 첫 spawn entity만 보고하므로 3개 emitter 전부의 개별 draw 성공, Cascade 원본 그래프 복원, 자동 변환, 전체 Lost Ark FX 지원은 증명하지 않는다. 가시 픽셀과 profiler gate가 통과하면 직전 RESULT의 rollback rule을 적용해 두 Limgrave 소스 파일에서 해당 진단 preview 추가분만 제거한다.

## 2. 사용자 작업 계약

```text
사용자 작업: 에셋 리드가 Lost Ark pilot WFX를 기존 LoL WFX 도구로 불러와 실제 이펙트 픽셀이 보일 때까지 preview한다.
대상 범위: LostArk_BFX_Pilot 단일 WFX의 3 emitter 정적 구성과 최소 1 emitter의 runtime visual gate, 통과 시 직전 Limgrave 진단 preview 소스 롤백.
필수 데이터: WFX path, 정적 emitter 3개와 DDS 3개 존재, document load status, preview distance, preview anchor Y, 첫 spawn status, aggregate Fx draw/cull counter.
핵심 행동: Load 후 Preview Edited.
제외: WFX 도구 UI 개편, 새 renderer, Cascade/Niagara 자동 변환, gameplay cue 연결, 자산 삭제, Limgrave의 기존/무관 코드 변경.
권위/저장: Data/LoL authoring JSON -> WfxDocument -> CFxAssetRegistry -> CFxCuePlayer -> CFxSystem; 이번 세션은 Save를 누르지 않는다.
완료 증거: replay 인게임에서 Preview spawned 상태와 magic circle/fire/sparks 중 최소 1개의 실제 픽셀을 캡처하고 같은 활성 구간의 F12 profiler counter를 보존한다.
```

| 필수 범위 | 편집/관측 경로 | 완료 조건 |
|---|---|---|
| 문서 로드 | 상단 `WFX Path` + `Load` | `Loaded: Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx` |
| emitter 구성 | PowerShell JSON/path gate, `Inspector`는 보조 확인 | emitter count 3, Billboard 2 + GroundDecal 1, DDS missing 0 |
| 배치 | `Preview`의 distance/anchor Y | 플레이어 전방의 카메라 가시 영역 |
| 실제 재생 | `Preview Edited` + F12 | 첫 entity spawn status, 최소 1 emitter의 실제 픽셀, aggregate `Fx::Drawn > 0` |

```text
WFX Effect Tool
  WFX Path [Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx]
  [Load] [Save] [Preview Edited]
  Loaded / Preview spawned status
  [WFX Assets] [Textures] [Inspector] [Preview]
                                  Preview Distance [3.00]
                                  Preview Anchor Y [0.00]
                                  [Preview Edited]
```

Workflow Editor의 기존 명령과 화면을 바꾸지 않는다. 이번 세션의 primary 실행은 `Preview Edited`, 보조 실행은 `Load`이며 `Save`는 사용하지 않는다. 현재 parser는 `schema: winters.fx.asset.v1`과 `source_note`를 무시하고 emitter를 수용하지만, `Save`를 누르면 `schema: WintersWfx`, `version: 1` 형식으로 다시 쓰므로 원본 동일성 보존을 위해 금지한다.

## 3. 반영해야 하는 파일

### 3-1. C:/Users/user/Desktop/Winters/Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx

새 파일 전체 내용:

```json
{
  "schema": "winters.fx.asset.v1",
  "name": "LostArk_BFX_Pilot",
  "source_note": "Representative reconstruction using original Lost Ark BFX textures; not an exact Cascade graph conversion.",
  "emitters": [
    {
      "name": "MagicCircle",
      "render_type": "GroundDecal",
      "texture": "Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_g_symbol_magic_01_cl.dds",
      "blend_mode": "Additive",
      "depth_mode": "OverlayNoDepth",
      "billboard": false,
      "width": 7.0,
      "height": 7.0,
      "lifetime": 4.0,
      "fade_in": 0.15,
      "fade_out": 0.35,
      "uv_scroll": [0.02, -0.01],
      "attach_offset": [0.0, 0.04, 0.0],
      "color": [1.0, 0.85, 0.85, 0.9]
    },
    {
      "name": "FireBurst",
      "render_type": "Billboard",
      "texture": "Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_c_fire_004.dds",
      "blend_mode": "Additive",
      "depth_mode": "OverlayNoDepth",
      "billboard": true,
      "width": 4.2,
      "height": 4.2,
      "lifetime": 3.0,
      "start_delay": 0.20,
      "fade_in": 0.10,
      "fade_out": 0.35,
      "atlas_cols": 6,
      "atlas_rows": 6,
      "atlas_frame_count": 36,
      "atlas_fps": 12.0,
      "atlas_loop": true,
      "attach_offset": [0.0, 2.0, 0.0],
      "color": [1.0, 0.8, 0.55, 0.95]
    },
    {
      "name": "Sparks",
      "render_type": "Billboard",
      "texture": "Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_a_fire_010.dds",
      "blend_mode": "Additive",
      "depth_mode": "OverlayNoDepth",
      "billboard": true,
      "width": 2.8,
      "height": 2.8,
      "lifetime": 2.2,
      "start_delay": 0.10,
      "fade_in": 0.05,
      "fade_out": 0.30,
      "atlas_cols": 2,
      "atlas_rows": 2,
      "atlas_frame_count": 4,
      "atlas_fps": 8.0,
      "atlas_loop": true,
      "attach_offset": [0.0, 3.4, 0.0],
      "color": [1.0, 0.85, 0.55, 1.0]
    }
  ]
}
```

이 파일은 기존 Elden runtime pilot과 byte-identical하게 복사한다. 세 texture는 canonical runtime root `Client/Bin/Resource`에서 계속 소비하며 중복 복사하지 않는다.

### 3-2. C:/Users/user/Desktop/Winters/EldenRingClient/Public/EldenLimgraveShowcaseScene.h

직전 세션의 Lost Ark 진단 preview 전용 추가분만 삭제한다.

삭제:

```cpp
struct EldenLostArkAssetPreviewState;
```

삭제:

```cpp
    bool InitializeLostArkAssetPreview();
    void UpdateLostArkAssetPreview(f32_t deltaTime);
    void RenderLostArkWfx(const Mat4& matViewProj, const Vec3& vEye, const Vec3& vTarget);
    void DrawLostArkHud();
    void DrawLostArkAssetPreviewControls();
```

삭제:

```cpp
    std::unique_ptr<EldenLostArkAssetPreviewState> m_pLostArkAssetPreview;
```

### 3-3. C:/Users/user/Desktop/Winters/EldenRingClient/Private/EldenLimgraveShowcaseScene.cpp

다음 직전 세션 전용 범위를 정확히 삭제한다.

삭제:

```cpp
#include "FX/Asset/FxAsset.h"
#include "Renderer/Plane/PlaneRenderer.h"
#include "Renderer/ShaderConstant/FxShaderConstants.h"
#include "Resource/Texture.h"
#include "WintersPaths.h"
#include <algorithm>
#include <utility>
```

위 include 행은 실제 파일에서 비연속이므로 각각 독립 hunk로 삭제하고, 사이의 기존 include는 보존한다.

삭제:

```cpp
    constexpr const wchar_t* kLostArkWfxPath =
        L"Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx";
    constexpr const wchar_t* kLostArkHudAtlasPath =
        L"Client/Bin/Resource/EldenRing/Runtime/UI/LostArk/EFUI_RAIDMEMBERFRAME/raidmemberframe_i6.png";
```

삭제 범위 anchor:

- `struct EldenLostArkAssetPreviewState` 전체 블록
- `InitializeLostArkAssetPreview`, `UpdateLostArkAssetPreview`, `RenderLostArkWfx`, `DrawLostArkHud`, `DrawLostArkAssetPreviewControls` 전체 함수 블록

삭제:

```cpp
    InitializeLostArkAssetPreview();
    m_pLostArkAssetPreview.reset();
    UpdateLostArkAssetPreview(deltaTime);
    RenderLostArkWfx(matViewProj, vEye, vTarget);
    DrawLostArkHud();
    DrawLostArkAssetPreviewControls();
    ImGui::Separator();
```

위 호출 행도 실제 파일의 여러 함수에 분산된 비연속 행이므로 각각 독립 hunk로 삭제한다. 마지막 `ImGui::Separator()`는 `DrawLostArkAssetPreviewControls()` 바로 뒤에 직전 세션이 추가한 1개만 삭제한다. 기존 separator는 보존한다. 적용 후 두 파일의 `git diff`가 0이어야 하며, runtime WFX/HUD 자산과 다른 dirty worktree는 보존한다.

## 4. 단계와 중단 조건

1. authoring copy를 만들고 원본 pilot과 SHA-256 동일성을 확인한다. JSON에서 emitter 3개와 render type 분포를 읽고 각 texture의 `Test-Path`가 모두 true인지 별도 검증한다.
2. 기존 `Client/Bin/Debug/WintersGame.exe`를 repo root working directory에서 `Replay/room1_tick1_2401.wrpl`로 실행한다.
3. F7을 열고 정확한 WFX path를 Load한 뒤 `Preview Edited`를 실행한다. 이전 preview 잔상과 혼동하지 않도록 새 client에서 시작한다. `Loaded`는 document parse/registry 등록만, `Preview spawned`는 첫 entity 생성만 뜻한다고 판정한다.
4. 기본 distance 3.0 / anchor Y 0.0에서 보이지 않으면 Preview 탭에서 distance 0~6, anchor Y 0~3 범위만 조정해 placement를 배제한다.
5. preview가 활성인 4초 안에 screenshot을 찍고 F12를 눌러 `Profiles/profiler_*.json`을 생성한다. 최신 capture의 마지막 구간에서 aggregate `Fx::Drawn`과 `Fx::CullSkipped`를 판독해 증거 폴더에 복사한다.
6. 가시 픽셀과 `Fx::Drawn > 0` gate가 통과하면 직전 RESULT의 rollback rule을 적용해 3-2/3-3의 Limgrave 진단 preview 추가분만 `apply_patch`로 제거한다. `git diff --quiet HEAD -- <two files>`로 두 소스 파일이 HEAD와 동일해졌는지 확인하고 EldenRingClient Debug x64를 다시 빌드한다.
7. `Preview spawned`인데 픽셀이 계속 0이면 C++를 즉시 수정하지 않는다. `Fx::Drawn=0`은 spawn 이후 render eligibility/texture load 전후를, `Fx::CullSkipped>0`은 placement/cull을 우선 조사하는 근거로만 쓴다. aggregate counter는 개별 Lost Ark emitter 3개를 식별하지 못하므로 screenshot·document fields와 함께 RESULT에 실패 증거로 남기고 실제 코드 변경 범위를 이 PLAN에 추가한 뒤 재비평한다.

## 5. 검증

예측:
- 새 authoring copy의 SHA-256은 Elden pilot과 같고, 정적 gate는 emitter 3개와 DDS missing 0을 보고한다.
- `Load`는 `Loaded: <path>`를, `Preview Edited`는 첫 entity가 만들어졌을 때 `Preview spawned: LostArk_BFX_Pilot`를 보고한다. 어느 상태도 3 texture load나 3 entity draw를 단독 증명하지 않는다.
- 정상 LoL FX renderer에서 additive magic circle, fire atlas, sparks 중 최소 하나가 플레이어 전방에 실제 픽셀로 보이고, 같은 활성 구간의 aggregate `Fx::Drawn`이 0보다 크다.
- 실패한다면 document load, first spawn, 화면 배치, aggregate draw/cull을 조합해 다음 조사 경계를 좁히되 개별 emitter 성공을 과장하지 않는다.
- 성공 후 Limgrave 롤백은 두 소스 파일의 진단 preview diff만 0으로 되도록 적용되고, Debug x64 빌드가 통과한다.

검증 명령:

```powershell
Get-FileHash Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx
Get-FileHash Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx
$asset = Get-Content -Raw -Encoding UTF8 Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx | ConvertFrom-Json
$typeCounts = $asset.emitters | Group-Object render_type
$textureChecks = $asset.emitters | ForEach-Object { [PSCustomObject]@{ Name=$_.name; Texture=$_.texture; Exists=(Test-Path -LiteralPath $_.texture) } }
$billboardGroup = @($typeCounts | Where-Object Name -eq 'Billboard')
$groundDecalGroup = @($typeCounts | Where-Object Name -eq 'GroundDecal')
if ($asset.emitters.Count -ne 3) { throw "Expected 3 emitters, got $($asset.emitters.Count)" }
if ($billboardGroup.Count -ne 1 -or $billboardGroup[0].Count -ne 2) { throw 'Expected 2 Billboard emitters' }
if ($groundDecalGroup.Count -ne 1 -or $groundDecalGroup[0].Count -ne 1) { throw 'Expected 1 GroundDecal emitter' }
if (@($textureChecks | Where-Object { -not $_.Exists }).Count -ne 0) { throw 'One or more emitter DDS paths are missing' }
$typeCounts | Select-Object Name,Count
$textureChecks
$profileGateStartedAt = Get-Date
& 'Client/Bin/Debug/WintersGame.exe' '--replay=Replay/room1_tick1_2401.wrpl'
$capture = Get-ChildItem Profiles/profiler_*.json | Where-Object LastWriteTime -gt $profileGateStartedAt | Sort-Object LastWriteTime | Select-Object -Last 1
if (-not $capture) { throw 'No new F12 profiler capture was created' }
$timeline = Get-Content -Raw -Encoding UTF8 -LiteralPath $capture.FullName | ConvertFrom-Json
$fxCounters = foreach ($frame in $timeline.frames) { foreach ($counter in $frame.counters) { if ($counter.name -in @('Fx::Drawn','Fx::CullSkipped')) { [PSCustomObject]@{ Frame=$frame.renderFrame; Name=$counter.name; Value=$counter.value } } } }
$fxCounters | Group-Object Name | ForEach-Object { [PSCustomObject]@{ Name=$_.Name; Count=$_.Count; Max=($_.Group.Value | Measure-Object -Maximum).Maximum; Last=$_.Group[-1].Value } }
Copy-Item -LiteralPath $capture.FullName -Destination '.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_profiler.json'
git diff --quiet HEAD -- EldenRingClient/Public/EldenLimgraveShowcaseScene.h EldenRingClient/Private/EldenLimgraveShowcaseScene.cpp
if ($LASTEXITCODE -ne 0) { throw 'Unexpected Limgrave source diff remains after rollback' }
$vswhere = 'C:/Program Files (x86)/Microsoft Visual Studio/Installer/vswhere.exe'
if (-not (Test-Path -LiteralPath $vswhere)) { throw "vswhere missing: $vswhere" }
$msbuild = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
if (-not $msbuild -or -not (Test-Path -LiteralPath $msbuild)) { throw 'MSBuild.exe not found via vswhere' }
& $msbuild EldenRingClient/Include/EldenRingClient.vcxproj /p:Configuration=Debug /p:Platform=x64 /m:1
if ($LASTEXITCODE -ne 0) { throw "EldenRingClient Debug x64 build failed: $LASTEXITCODE" }
git diff --check -- Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx .md/plan/2026-07-28_LOSTARK_WFX_LOL_TOOL_VISUAL_GATE_PLAN.md .md/plan/2026-07-28_LOSTARK_WFX_LOL_TOOL_VISUAL_GATE_RESULT.md
```

수동 시각 검증:
- 기준 executable/scene/shortcut: `Client/Bin/Debug/WintersGame.exe`, replay 인게임, F7.
- 지원 최소 해상도/DPI: 프로젝트 공식 기준 미확인(`CONFIRM_NEEDED`). 현재 데스크톱 해상도에서 창 잘림 여부를 함께 캡처한다.
- 성공 캡처: `.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_visible.png`.
- 상태 캡처: `.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_loaded.png`.
- profiler 증거: `.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_profiler.json`과 counter summary.
- 실패 시 캡처: `.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_spawned_but_invisible.png`.

미검증:
- 현재 Debug binary와 선택 replay가 이 worktree의 최신 source 상태를 모두 반영하는지 여부. 런타임 경로 검증에 필요하면 Client Debug x64 `/m:1` 빌드를 추가한다.
- 원본 Cascade graph와의 모양·timing 동등성.

확인 필요:
- 별도 `WintersLOL Editor.exe`와 공식 최소 해상도/DPI는 현재 존재/정의 근거가 없다.

## 6. 서브 에이전트 비평

비평 주체: `/root/lostark_wfx_lol_gate_critique` (read-only, 2026-07-28).

1차 비평: `P0=0, P1=3`, FAIL.

- P1 `Load`가 emitter 3개/texture missing 0을 보고한다는 오기: **수용**. UI status 의미를 document parse/registry 등록으로 제한하고, PowerShell JSON/path 정적 gate를 추가했다.
- P1 profiler counter의 생성·판독 절차 부재: **수용**. preview 활성 4초 안의 F12 capture, `Profiles/profiler_*.json` 선택, `Fx::Drawn/Fx::CullSkipped` 판독과 evidence copy를 추가했다.
- P1 첫 entity status로 3-emitter 실행을 증명할 수 없음: **수용**. runtime 성공 범위를 최소 1 emitter 실제 픽셀로 축소하고, 3-emitter는 정적 parse/spawn 대상 코드 근거까지만 판정하며 개별 draw 성공을 주장하지 않는다.
- P2 비정본 schema와 Save rewrite: **수용**. parser 수용 범위와 이번 세션 Save 금지를 명시했다.
- P2 중복 `Preview Edited` UX: **보류**. 기존 도구 부채지만 이번 read-only visual gate에서 UI를 바꾸지 않는다.

수정본 델타 재비평: `P0=0, P1=0`, **PASS**. 구현 게이트가 열렸다.

- P2 정적 출력만 있고 assertion이 없음: **수용**. emitter count/type과 DDS missing 조건에 `throw` gate를 추가했다.
- P2 stale profiler 선택 가능성과 evidence copy 명령 부재: **수용**. 실행 시작 timestamp 이후의 새 capture만 선택하고 없으면 실패하며, 선택한 JSON을 고정 evidence 이름으로 복사한다.
- P2 중복 `Preview Edited` UX: **보류 유지**. 별도 UI 정리 세션 전까지 이번 visual gate의 범위를 넓히지 않는다.

성공 후 Limgrave 롤백 델타 1차 비평: `P0=0, P1=1`, FAIL.

- P1 `msbuild`가 PATH에 없고 exit code 강제가 없음: **수용**. 고정 `vswhere.exe` 경로를 assert하고 MSBuild 절대 경로를 구한 뒤, 빌드 `$LASTEXITCODE` 비정상을 `throw`로 중단한다.
- P2 HEAD 동일성 검증이 worktree diff만 확인함: **수용**. `git diff --quiet HEAD -- <two files>`로 바꿘 stage/worktree 모두를 검사한다.
- P2 include/상수 삭제가 fenced block이 아님: **수용**. 실제 삭제 코드를 fenced block으로 전개했다.

롤백 델타 수정본 재비평: `P0=0, P1=0`, **PASS**. 소스 편집 게이트가 열렸다.

- P2 include·호출 삭제 항목이 실제 파일에서 비연속임: **수용**. 각 행을 독립 hunk로 삭제하고 사이의 기존 코드를 보존하도록 명시했다.
