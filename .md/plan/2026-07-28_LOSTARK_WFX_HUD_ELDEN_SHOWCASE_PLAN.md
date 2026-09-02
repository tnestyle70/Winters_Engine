# Session - Lost Ark WFX and HUD in the Elden Limgrave showcase

Date: 2026-07-28
Status: IMPLEMENTED_WITH_WFX_VISIBILITY_GAP
Goal: active Lost Ark final team portfolio, axis 2 asset conversion
Related: `2026-07-28_LOSTARK_CHARACTER_ELDEN_SMOKE_PLAN.md`

## 1. Decision record

- Problem / constraint: UModel exposes Lost Ark Cascade module metadata but does not reproduce the proprietary particle graph. It does export the original material-linked DDS textures. Winters already owns a `.wfx` data contract and DX11 sprite renderer. The honest vertical slice is therefore an original-texture WFX reconstruction, not a claim of exact Cascade conversion.
- Most direct alternative and why it fails: linking the LoL Client `CFxSystem` into `EldenRingClient` would violate the product boundary and create a second gameplay/runtime owner. This slice uses only exported Engine primitives from the already linked `Winters::Engine` target.
- Mechanism: copy four original Lost Ark DDS files and one UI PNG atlas into canonical `Client/Bin/Resource`, author one representative `.wfx`, then add a small read-only preview adapter to the existing Limgrave scene.
- Compatibility: the normal Elden map/character renderer remains unchanged. The preview owns no gameplay state, server cue, asset authoring save path, or EFSWF/Cascade fidelity claim.

## 2. Success criteria

1. The canonical WFX path resolves through `WintersResolveContentPath`; `lostark_bfx_pilot.wfx` then loads through `LoadFxAssetFromFile` with three emitters and each referenced texture loads from `Client/Bin/Resource`.
2. The existing Limgrave scene renders a looping magic circle, fire atlas, and spark atlas using `CPlaneRenderer` on DX11.
3. The original `raidmemberframe_i6.png` atlas is displayed as a four-row raid HUD reconstruction through ImGui's foreground draw list.
4. The existing `SK_GSC_BST_00` model, animation, and material remain visible in the same scene.
5. `EldenRingClient` builds as `Debug|x64`, the process remains alive, and a screenshot captures character texture, WFX, HUD, and the compact preview controls.
6. The result explicitly labels this as one representative effect/UI slice. Full package conversion remains open until the batch catalog reports every source package as converted, unsupported, or failed.

## 3. Ownership and boundaries

- Source-of-record extracted assets: `C:/Users/user/Desktop/Resource_LostArk/01_Extracted`.
- Runtime consumption root: `C:/Users/user/Desktop/Winters/Client/Bin/Resource` only.
- Engine owns `.wfx` parsing, texture loading, blend/depth state, and plane rendering.
- `EldenRingClient` owns only the product-specific preview composition and ImGui verification shell.
- No change to Engine, Shared/GameSim, Server, LoL Client, RHI, or converter code.
- No import of `Client/Private/GameObject/FX/FxSystem.cpp` into the Elden product.

## 4. ImGui product contract

User job: the asset lead selects the Lost Ark preview, sees whether WFX/HUD source files loaded, moves the effect to a visible location, frames the slice, and replays it.

- Target scope: the single `LostArk_BFX_Pilot + EFUI_RAIDMEMBERFRAME` preview.
- Required data: WFX load state, HUD load state, emitter count, preview position.
- Main interaction: edit the three-dimensional preview position.
- Primary action: `Frame Asset Slice`.
- Secondary action: `Replay WFX`.
- Excluded: graph editing, save/hot-load, Cascade module editing, EFSWF behavior, gameplay cue binding, bulk package conversion.
- Authority/state: source files are read-only; the scene owns transient preview state; there is no draft/persist/apply/ack transaction.
- Completion evidence: screenshot from `WintersElden.exe --rhi=dx11 --stage=limgrave` at 1280x720 or larger, plus runtime diagnostics for loaded emitter and texture counts.

```text
Lost Ark Asset Preview
  WFX: ready (3 emitters)    HUD atlas: ready
  [x] Show WFX              [x] Show HUD
  Effect Position [ x ][ y ][ z ]
  [Frame Asset Slice] [Replay WFX]
  Read-only runtime preview; Cascade/EFSWF graphs are not reconstructed.
```

The panel is a compact presentation preview tuner inside the existing placement editor. It does not add a second window, duplicated save path, raw resource dump, or gameplay mutation control.

## 5. Planned data changes

### 5.1 Runtime files copied without mutation

```text
Resource_LostArk/01_Extracted/Effect/BFX_Pilot/FX_TEX_HIGH_01/Texture2D/fx_g_symbol_magic_01_cl.dds
  -> Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_g_symbol_magic_01_cl.dds
Resource_LostArk/01_Extracted/Effect/BFX_Pilot/FX_TEX_00/Texture2D/fx_a_fire_010.dds
  -> Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_a_fire_010.dds
Resource_LostArk/01_Extracted/Effect/BFX_Pilot/FX_TEX_01/Texture2D/fx_c_fire_004.dds
  -> Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_c_fire_004.dds
Resource_LostArk/01_Extracted/UI/EFUI_RAIDMEMBERFRAME/EFUI_RAIDMEMBERFRAME/Texture2D/raidmemberframe_i6.png
  -> Client/Bin/Resource/EldenRing/Runtime/UI/LostArk/EFUI_RAIDMEMBERFRAME/raidmemberframe_i6.png
```

### 5.2 New file: `Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx`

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

## 6. Planned source changes

### 6.1 `EldenRingClient/Public/EldenLimgraveShowcaseScene.h`

Add an opaque preview state next to the existing renderer forward declaration:

```cpp
class ModelRenderer;
struct EldenLostArkAssetPreviewState;
```

Add these private methods below `GetStageName()`:

```cpp
    bool InitializeLostArkAssetPreview();
    void UpdateLostArkAssetPreview(f32_t deltaTime);
    void RenderLostArkWfx(const Mat4& matViewProj, const Vec3& vEye, const Vec3& vTarget);
    void DrawLostArkHud();
    void DrawLostArkAssetPreviewControls();
```

Add the owner below the placement vectors:

```cpp
    std::unique_ptr<EldenLostArkAssetPreviewState> m_pLostArkAssetPreview;
```

### 6.2 `EldenRingClient/Private/EldenLimgraveShowcaseScene.cpp`

Add only Engine-owned public includes below `ModelRenderer.h`:

```cpp
#include "FX/Asset/FxAsset.h"
#include "Renderer/Plane/PlaneRenderer.h"
#include "Renderer/ShaderConstant/FxShaderConstants.h"
#include "Resource/Texture.h"
#include "WintersPaths.h"
```

Add the standard algorithm and utility includes around the existing standard includes:

```cpp
#include <algorithm>
#include <cmath>
#include <utility>
```

Add constants inside the existing anonymous namespace:

```cpp
    constexpr const wchar_t* kLostArkWfxPath =
        L"Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx";
    constexpr const wchar_t* kLostArkHudAtlasPath =
        L"Client/Bin/Resource/EldenRing/Runtime/UI/LostArk/EFUI_RAIDMEMBERFRAME/raidmemberframe_i6.png";
```

Define the opaque state after the anonymous namespace and before `Create()`:

```cpp
struct EldenLostArkAssetPreviewState
{
    FxAsset fxAsset{};
    std::unique_ptr<CPlaneRenderer> pPlane;
    std::vector<std::unique_ptr<Engine::CTexture>> fxTextures;
    std::unique_ptr<Engine::CTexture> pHudAtlas;
    Vec3 vEffectPosition{ 11.862f, 104.84f, -120.10f };
    f32_t fElapsed = 0.f;
    std::string strWfxStatus{ "not initialized" };
    std::string strHudStatus{ "not initialized" };
    bool bShowWfx = true;
    bool bShowHud = true;
    bool bWfxReady = false;
    bool bHudReady = false;
};
```

In `OnEnter`, initialize the optional preview after cursor release; failure does not block the map scene:

```cpp
    EnsureCursorReleasedAndVisible();
    InitializeLostArkAssetPreview();
```

In `OnExit`, release preview GPU resources before existing world owners:

```cpp
    EnsureCursorReleasedAndVisible();
    m_pLostArkAssetPreview.reset();
    m_CharacterPlacements.clear();
    m_Instances.clear();
```

In `OnUpdate`, update the preview after stage and camera progression and before model animation iteration:

```cpp
    UpdateStageProgression();
    UpdateFreeCamera(deltaTime);
    UpdateLostArkAssetPreview(deltaTime);
```

At the end of `OnRender`, after the model loop, render the preview:

```cpp
    RenderLostArkWfx(matViewProj, vEye, vTarget);
```

At the start of `OnImGui`, draw the HUD independently of the editor window. After the existing `Frame Lineup` controls, add the compact preview controls:

```cpp
    DrawLostArkHud();
```

```cpp
    DrawLostArkAssetPreviewControls();
    ImGui::Separator();
```

The implementation bodies will follow these exact behaviors:

```cpp
bool CEldenLimgraveShowcaseScene::InitializeLostArkAssetPreview()
{
    auto state = std::make_unique<EldenLostArkAssetPreviewState>();
    CGameInstance* const pGameInstance = CGameInstance::Get();
    IRHIDevice* const pDevice = pGameInstance ? pGameInstance->Get_RHIDevice() : nullptr;
    auto* const pFxShader = pGameInstance ? pGameInstance->Get_FxSpriteShader() : nullptr;
    auto* const pFxPipeline = pGameInstance ? pGameInstance->Get_FxSpritePipeline() : nullptr;
    auto* const pBlendCache = pGameInstance ? pGameInstance->Get_BlendStateCache() : nullptr;

    wchar_t resolvedWfxPath[MAX_PATH]{};
    FxAssetLoadResult loadResult{};
    if (!pDevice || !pFxShader || !pFxPipeline || !pBlendCache)
    {
        state->strWfxStatus = "DX11 FX resources unavailable";
    }
    else if (!WintersResolveContentPath(kLostArkWfxPath, resolvedWfxPath, MAX_PATH))
    {
        state->strWfxStatus = "canonical WFX path unresolved";
    }
    else
    {
        loadResult = LoadFxAssetFromFile(resolvedWfxPath);
        state->strWfxStatus = loadResult.bSucceeded
            ? "WFX parsed"
            : (loadResult.strError.empty() ? "WFX parse failed" : loadResult.strError);
    }

    if (loadResult.bSucceeded && !loadResult.asset.emitters.empty())
    {
        state->fxAsset = std::move(loadResult.asset);
        state->pPlane = CPlaneRenderer::Create(
            pDevice,
            pFxShader,
            pFxPipeline);
        if (state->pPlane)
            state->pPlane->SetBlendCache(pBlendCache, eBlendPreset::AlphaBlend);
        state->fxTextures.reserve(state->fxAsset.emitters.size());
        for (const FxEmitterDesc& emitter : state->fxAsset.emitters)
        {
            state->fxTextures.push_back(Engine::CTexture::Create(
                pDevice,
                emitter.strTexturePath,
                Engine::eTexSamplerMode::Clamp,
                Engine::eTexColorSpace::ShaderLocalSRGB));
        }
        state->bWfxReady = state->pPlane != nullptr &&
            !state->fxTextures.empty() &&
            std::all_of(state->fxTextures.begin(), state->fxTextures.end(),
                [](const std::unique_ptr<Engine::CTexture>& texture) { return texture != nullptr; });
        state->strWfxStatus = state->bWfxReady
            ? "ready: canonical WFX and all emitter textures loaded"
            : "WFX parsed; plane or emitter texture load failed";
    }

    if (pDevice)
    {
        state->pHudAtlas = Engine::CTexture::Create(
            pDevice,
            kLostArkHudAtlasPath,
            Engine::eTexSamplerMode::Clamp,
            Engine::eTexColorSpace::ShaderLocalSRGB);
    }
    state->bHudReady = state->pHudAtlas != nullptr;
    state->strHudStatus = state->bHudReady
        ? "ready: original 1024x256 atlas loaded"
        : (pDevice ? "HUD atlas load failed" : "DX11 device unavailable");
    m_pLostArkAssetPreview = std::move(state);

    char message[256]{};
    sprintf_s(message,
        "[LimgraveShowcase] LostArk preview wfx=%d emitters=%zu hud=%d\n",
        m_pLostArkAssetPreview->bWfxReady ? 1 : 0,
        m_pLostArkAssetPreview->fxAsset.emitters.size(),
        m_pLostArkAssetPreview->bHudReady ? 1 : 0);
    ::OutputDebugStringA(message);
    return m_pLostArkAssetPreview->bWfxReady && m_pLostArkAssetPreview->bHudReady;
}

void CEldenLimgraveShowcaseScene::UpdateLostArkAssetPreview(f32_t deltaTime)
{
    if (!m_pLostArkAssetPreview)
        return;
    m_pLostArkAssetPreview->fElapsed =
        std::fmod(m_pLostArkAssetPreview->fElapsed + deltaTime, 4.f);
}
```

Add the complete WFX render body. It is a direct reduction of the existing `CFxSystem::Render`: it keeps only the three supported preview render types and owns no registry, ECS, cue, lifecycle, or cache policy.

```cpp
void CEldenLimgraveShowcaseScene::RenderLostArkWfx(
    const Mat4& matViewProj,
    const Vec3& vEye,
    const Vec3& vTarget)
{
    if (!m_pLostArkAssetPreview ||
        !m_pLostArkAssetPreview->bShowWfx ||
        !m_pLostArkAssetPreview->bWfxReady ||
        m_eStage != EldenShowcaseStage::LimgraveVista)
    {
        return;
    }

    CGameInstance* const pGameInstance = CGameInstance::Get();
    IRHIDevice* const pDevice = pGameInstance ? pGameInstance->Get_RHIDevice() : nullptr;
    auto* const pBlendCache = pGameInstance ? pGameInstance->Get_BlendStateCache() : nullptr;
    if (!pDevice || !pBlendCache)
        return;

    EldenLostArkAssetPreviewState& state = *m_pLostArkAssetPreview;
    const Vec3 vCameraForward = (vTarget - vEye).Normalized();
    const Vec3 vCameraRight = Vec3::Cross(Vec3{ 0.f, 1.f, 0.f }, vCameraForward).Normalized();
    const Vec3 vCameraUp = Vec3::Cross(vCameraForward, vCameraRight).Normalized();

    const size_t emitterCount = (std::min)(state.fxAsset.emitters.size(), state.fxTextures.size());
    for (size_t i = 0; i < emitterCount; ++i)
    {
        const FxEmitterDesc& emitter = state.fxAsset.emitters[i];
        Engine::CTexture* const pTexture = state.fxTextures[i].get();
        if (!pTexture ||
            (emitter.renderType != eFxRenderType::Billboard &&
             emitter.renderType != eFxRenderType::GroundDecal &&
             emitter.renderType != eFxRenderType::ShockwaveRing))
        {
            continue;
        }

        const f32_t fEmitterTime = state.fElapsed - emitter.fStartDelay;
        if (fEmitterTime < 0.f || fEmitterTime > emitter.fLifetime)
            continue;

        f32_t fFadeAlpha = 1.f;
        if (emitter.fFadeIn > 0.f && fEmitterTime < emitter.fFadeIn)
            fFadeAlpha *= fEmitterTime / emitter.fFadeIn;
        if (emitter.fFadeOut > 0.f && fEmitterTime > emitter.fLifetime - emitter.fFadeOut)
            fFadeAlpha *= (emitter.fLifetime - fEmitterTime) / emitter.fFadeOut;
        fFadeAlpha = std::clamp(fFadeAlpha, 0.f, 1.f);

        f32_t fWidth = emitter.fWidth;
        f32_t fHeight = emitter.fHeight;
        if (emitter.renderType == eFxRenderType::GroundDecal && emitter.fGrowDuration > 0.f)
        {
            const f32_t fGrow = std::clamp(fEmitterTime / emitter.fGrowDuration, 0.f, 1.f);
            fWidth *= fGrow;
            fHeight *= fGrow;
        }
        else if (emitter.renderType == eFxRenderType::ShockwaveRing)
        {
            const f32_t fAge = emitter.fLifetime > 0.f
                ? std::clamp(fEmitterTime / emitter.fLifetime, 0.f, 1.f)
                : 0.f;
            const f32_t fStartRadius = emitter.fStartRadius > 0.f
                ? emitter.fStartRadius
                : emitter.fWidth * 0.5f;
            const f32_t fEndRadius = emitter.fEndRadius > 0.f
                ? emitter.fEndRadius
                : emitter.fHeight * 0.5f;
            fWidth = fHeight = (fStartRadius + (fEndRadius - fStartRadius) * fAge) * 2.f;
        }

        Vec4 vUvRect{ 0.f, 0.f, 1.f, 1.f };
        const u32_t iAtlasCols = emitter.iAtlasCols > 0 ? emitter.iAtlasCols : 1;
        const u32_t iAtlasRows = emitter.iAtlasRows > 0 ? emitter.iAtlasRows : 1;
        const u32_t iAtlasCapacity = iAtlasCols * iAtlasRows;
        const u32_t iFrameCount = (std::min)(
            emitter.iAtlasFrameCount > 0 ? emitter.iAtlasFrameCount : 1,
            iAtlasCapacity);
        if (iFrameCount > 1 && emitter.fAtlasFps > 0.f)
        {
            u32_t iFrame = static_cast<u32_t>(fEmitterTime * emitter.fAtlasFps);
            iFrame = emitter.bAtlasLoop
                ? iFrame % iFrameCount
                : (std::min)(iFrame, iFrameCount - 1);
            const u32_t iColumn = iFrame % iAtlasCols;
            const u32_t iRow = iFrame / iAtlasCols;
            vUvRect = Vec4{
                static_cast<f32_t>(iColumn) / iAtlasCols,
                static_cast<f32_t>(iRow) / iAtlasRows,
                static_cast<f32_t>(iColumn + 1) / iAtlasCols,
                static_cast<f32_t>(iRow + 1) / iAtlasRows
            };
        }

        const Vec3 vWorldPosition = state.vEffectPosition + emitter.vAttachOffset;
        DirectX::XMMATRIX matWorldDirectX;
        if (emitter.bBillboard)
        {
            matWorldDirectX = DirectX::XMMatrixIdentity();
            matWorldDirectX.r[0] = DirectX::XMVectorScale(vCameraRight.ToXMVECTOR(), fWidth);
            matWorldDirectX.r[1] = DirectX::XMVectorSet(
                -vCameraForward.x, -vCameraForward.y, -vCameraForward.z, 0.f);
            matWorldDirectX.r[2] = DirectX::XMVectorScale(vCameraUp.ToXMVECTOR(), fHeight);
            matWorldDirectX.r[3] = DirectX::XMVectorSet(
                vWorldPosition.x, vWorldPosition.y, vWorldPosition.z, 1.f);
        }
        else
        {
            const f32_t fYaw = emitter.fYaw + emitter.fWorldYawSpinSpeed * fEmitterTime;
            matWorldDirectX =
                DirectX::XMMatrixScaling(fWidth, 1.f, fHeight) *
                DirectX::XMMatrixRotationY(fYaw) *
                DirectX::XMMatrixTranslation(
                    vWorldPosition.x, vWorldPosition.y, vWorldPosition.z);
        }

        Mat4 matWorld;
        DirectX::XMStoreFloat4x4(&matWorld.m, matWorldDirectX);
        FxMaterialDesc material = emitter.material;
        material.vTint = Vec4{
            emitter.vColor.x,
            emitter.vColor.y,
            emitter.vColor.z,
            emitter.vColor.w * fFadeAlpha
        };
        material.vUVRect = vUvRect;
        material.vUVScroll = Vec2{
            emitter.fUvScrollU * fEmitterTime,
            emitter.fUvScrollV * fEmitterTime
        };
        const f32_t fNormalizedAge = emitter.fLifetime > 0.f
            ? std::clamp(fEmitterTime / emitter.fLifetime, 0.f, 1.f)
            : 0.f;

        state.pPlane->SetBlendCache(pBlendCache, emitter.blendMode);
        state.pPlane->SetDepthMode(emitter.depthMode);
        state.pPlane->SetTexture(pTexture);
        state.pPlane->SetWorld(matWorld);
        state.pPlane->SetFxParams(MakeFxParamsFromMaterial(
            material,
            material.vTint,
            material.vUVRect,
            material.vUVScroll,
            fEmitterTime,
            fNormalizedAge));
        state.pPlane->Render(pDevice, matViewProj);
        state.pPlane->ResetFxParams();
    }

    state.pPlane->SetBlendCache(pBlendCache, eBlendPreset::AlphaBlend);
    state.pPlane->SetDepthMode(eFxDepthMode::DepthTestWriteOff);
}
```

Add the complete read-only HUD body. The actual source atlas is `1024x256`. Four rows intentionally reuse four verified colored source rectangles: orange `[0,160]-[248,187]`, green `[247,160]-[495,187]`, magenta `[495,160]-[744,187]`, and red `[736,188]-[920,215]`. Reuse is a preview composition, not a claim that an EFSWF roster layout was recovered.

```cpp
void CEldenLimgraveShowcaseScene::DrawLostArkHud()
{
    if (!m_pLostArkAssetPreview ||
        !m_pLostArkAssetPreview->bShowHud ||
        !m_pLostArkAssetPreview->bHudReady)
    {
        return;
    }

    void* const pSrv = m_pLostArkAssetPreview->pHudAtlas->GetNativeSRV();
    if (!pSrv)
        return;

    constexpr f32_t kAtlasWidth = 1024.f;
    constexpr f32_t kAtlasHeight = 256.f;
    struct AtlasRect { f32_t x0, y0, x1, y1; };
    constexpr AtlasRect kRaidBars[4] = {
        { 0.f,   160.f, 248.f, 187.f },
        { 247.f, 160.f, 495.f, 187.f },
        { 495.f, 160.f, 744.f, 187.f },
        { 736.f, 188.f, 920.f, 215.f }
    };
    constexpr const char* kMemberLabels[4] = {
        "01  LostArk Lead",
        "02  Party Member",
        "03  Party Member",
        "04  Party Member"
    };

    const ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    const f32_t fPanelWidth = 370.f;
    const ImVec2 panelMin{ (std::max)(16.f, displaySize.x - fPanelWidth - 16.f), 18.f };
    const ImVec2 panelMax{ panelMin.x + fPanelWidth, panelMin.y + 292.f };
    ImDrawList* const pDrawList = ImGui::GetForegroundDrawList();
    const ImTextureRef textureRef(reinterpret_cast<ImTextureID>(pSrv));

    pDrawList->AddRectFilled(panelMin, panelMax, IM_COL32(9, 12, 20, 218), 8.f);
    pDrawList->AddRect(panelMin, panelMax, IM_COL32(120, 190, 255, 210), 8.f, 0, 1.5f);
    pDrawList->AddText(
        ImVec2(panelMin.x + 14.f, panelMin.y + 10.f),
        IM_COL32(235, 245, 255, 255),
        "LOST ARK RAID HUD - SOURCE ATLAS PREVIEW");

    for (i32_t i = 0; i < 4; ++i)
    {
        const AtlasRect& rect = kRaidBars[i];
        const ImVec2 rowMin{ panelMin.x + 14.f, panelMin.y + 38.f + i * 34.f };
        const ImVec2 rowMax{ panelMin.x + 254.f, rowMin.y + 27.f };
        const ImVec2 uvMin{ rect.x0 / kAtlasWidth, rect.y0 / kAtlasHeight };
        const ImVec2 uvMax{ rect.x1 / kAtlasWidth, rect.y1 / kAtlasHeight };
        pDrawList->AddImage(textureRef, rowMin, rowMax, uvMin, uvMax, IM_COL32_WHITE);
        pDrawList->AddText(
            ImVec2(rowMin.x + 8.f, rowMin.y + 5.f),
            IM_COL32(255, 255, 255, 255),
            kMemberLabels[i]);
        pDrawList->AddText(
            ImVec2(rowMax.x + 10.f, rowMin.y + 5.f),
            IM_COL32(210, 235, 255, 255),
            "100%");
    }

    const ImVec2 atlasMin{ panelMin.x + 14.f, panelMin.y + 184.f };
    const ImVec2 atlasMax{ atlasMin.x + 336.f, atlasMin.y + 84.f };
    pDrawList->AddImage(
        textureRef,
        atlasMin,
        atlasMax,
        ImVec2(0.f, 0.f),
        ImVec2(1.f, 1.f),
        IM_COL32_WHITE);
    pDrawList->AddText(
        ImVec2(panelMin.x + 14.f, panelMin.y + 270.f),
        IM_COL32(170, 190, 210, 255),
        "Original 1024x256 atlas; EFSWF behavior not reconstructed.");
}
```

Add the complete compact preview-control body inside the existing editor. `Frame Asset Slice` is the primary action and `Replay WFX` is the only secondary action. A failed WFX load disables replay and displays the reason in the normal panel flow.

```cpp
void CEldenLimgraveShowcaseScene::DrawLostArkAssetPreviewControls()
{
    if (!ImGui::CollapsingHeader("Lost Ark Asset Preview", ImGuiTreeNodeFlags_DefaultOpen))
        return;

    if (!m_pLostArkAssetPreview)
    {
        ImGui::TextColored(ImVec4(1.f, 0.35f, 0.35f, 1.f), "Preview state unavailable.");
        return;
    }

    EldenLostArkAssetPreviewState& state = *m_pLostArkAssetPreview;
    ImGui::TextColored(
        state.bWfxReady ? ImVec4(0.45f, 0.95f, 0.55f, 1.f) : ImVec4(1.f, 0.35f, 0.35f, 1.f),
        "WFX %s (%zu emitters)",
        state.bWfxReady ? "ready" : "failed",
        state.fxAsset.emitters.size());
    ImGui::TextWrapped("WFX detail: %s", state.strWfxStatus.c_str());
    ImGui::TextColored(
        state.bHudReady ? ImVec4(0.45f, 0.95f, 0.55f, 1.f) : ImVec4(1.f, 0.35f, 0.35f, 1.f),
        "HUD atlas %s",
        state.bHudReady ? "ready" : "failed");
    ImGui::TextWrapped("HUD detail: %s", state.strHudStatus.c_str());

    ImGui::Checkbox("Show WFX##LostArkAssetPreview", &state.bShowWfx);
    ImGui::SameLine();
    ImGui::Checkbox("Show HUD##LostArkAssetPreview", &state.bShowHud);
    ImGui::DragFloat3(
        "Effect Position##LostArkAssetPreview",
        &state.vEffectPosition.x,
        0.1f,
        -2000.f,
        2000.f,
        "%.3f");

    ImGui::BeginDisabled(!state.bWfxReady);
    if (ImGui::Button("Frame Asset Slice"))
    {
        const Vec3 vEye = state.vEffectPosition + Vec3{ 0.f, 5.f, -13.f };
        const Vec3 vTarget = state.vEffectPosition + Vec3{ 0.f, 2.f, 0.f };
        SetFreeCameraLookAt(vEye, vTarget);
    }
    ImGui::SameLine();
    if (ImGui::Button("Replay WFX"))
        state.fElapsed = 0.f;
    ImGui::EndDisabled();

    if (!state.bWfxReady)
        ImGui::TextDisabled("Replay unavailable: WFX, texture, or DX11 FX resources failed to load.");
    if (!state.bHudReady)
        ImGui::TextDisabled("HUD unavailable: source atlas failed to load.");
    ImGui::TextWrapped(
        "Read-only runtime preview. Original DDS/PNG are used; Cascade and EFSWF graphs are not reconstructed.");
}
```

## 7. Verification

- Hash copied runtime files against extracted sources with `Get-FileHash` and require equality.
- Parse the new WFX through a launch diagnostic; require `wfx=1 emitters=3 hud=1`.
- Build:

```powershell
msbuild EldenRingClient/Include/EldenRingClient.vcxproj /p:Configuration=Debug /p:Platform=x64 /m:1
```

- Launch:

```powershell
EldenRingClient/Bin/Debug/WintersElden.exe --rhi=dx11 --stage=limgrave
```

- Manual visual pass at 1280x720 or larger: textured Lost Ark character visible; animated fire/sparks and ground circle visible; four-row HUD and source thumbnail visible; preview controls fit without clipping; normal-path load diagnostics identify the exact failed WFX/path/texture/HUD stage without mutating or renaming source files.
- Capture success to `.md/build/lostark-wfx-hud-elden-showcase/` and record exact filenames in the result.
- Inspect `git diff -- EldenRingClient/Public/EldenLimgraveShowcaseScene.h EldenRingClient/Private/EldenLimgraveShowcaseScene.cpp` so unrelated dirty files are not claimed.

## 8. Known limits and next gate

- This closes a representative WFX/UI runtime slice, not every Lost Ark package.
- Exact Cascade emitter graphs and EFSWF interaction scripts remain unsupported by current UModel output.
- Valtan and Illiakan character labels remain blocked on verified internal package-to-boss mapping; no arbitrary skeletal mesh will be renamed as either boss.
- After this visual gate, extraction/cook automation and the whole-package catalog can reuse the proven mesh/material/animation/WFX/UI contracts.

## 9. Independent sub-agent critique

Reviewer: `/root/lostark_character_smoke_critique`.

First pass: `P0=0, P1=4`, not passed.

- P1 prose-only render/HUD/control bodies: **accepted**. Added complete intended bodies and exact call-site anchors.
- P1 WFX current-working-directory dependency: **accepted**. Added `WintersPaths.h`, canonical path resolution, and absolute-path load.
- P1 incorrect `1024x239` HUD metadata: **accepted**. `System.Drawing.Image` verified `1024x256`; all UVs now use that denominator and named pixel rectangles.
- P1 missing graphics-resource validation and blend-cache wiring: **accepted**. Device, shader, pipeline, and blend cache are required before WFX initialization; the plane receives the cache and each emitter's blend/depth modes.
- P2 `<algorithm>`: **accepted**.
- P2 unused `fx_i_magiccirle_001_cl.dds`: **accepted**. It remains in extracted source inventory but is no longer copied into this three-emitter runtime slice.
- P2 exact Frame/Replay and visible disabled state: **accepted**.
- P2 use emitter depth mode: **accepted**.
- Revision 1 P1 incorrect red HUD strip rectangle: **accepted**. Pixel inspection moved the fourth crop from `[736,160]-[920,187]` to `[736,188]-[920,215]`.
- Revision 1 P2 concrete load status: **accepted**. The preview state now retains and displays WFX/HUD failure stages.
- Revision 1 P2 frame-empty behavior: **accepted**. Both frame and replay actions are disabled until WFX is ready.
- Revision 1 P2 explicit `<utility>`: **accepted**.
- Revision 1 P2 temporary-rename negative test: **accepted**. Removed from the verification procedure; normal-path diagnostics are inspected without source mutation.
- P2 claim that the current Lost Ark material has an empty diffuse path: **rejected as stale**. Binary inspection shows `sk_gsc_bst_00.wmat` contains the canonical `sk_gsc_cha_00_d_2.dds` path; texture visibility remains a required screenshot check.

Final re-critique: `P0=0, P1=0`, **PASS**. The implementation gate is open.
