# Session - Lost Ark character animation in Elden smoke

Date: 2026-07-28
Status: COMPLETE_FOR_MODEL_AND_ANIMATION_SMOKE

## 1. Objective and success criteria

Load the already cooked Lost Ark `SK_GSC_BST_00` character through the existing Elden DX11 asset-probe scene and visibly loop `sk_transformationattack`.

Success requires all of the following:

1. The runtime bundle lives only below `Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/SK_GSC_BST_00` with same-stem `.wmesh/.wskel/.wmat` and `anims/*.wanim`.
2. `WintersAssetConverter info` reports matching skeleton hashes for `.wskel` and `.wanim`.
3. The existing cube probe remains unchanged unless `--scene=probe --asset=lostark-character` is supplied.
4. `WintersElden` Debug x64 builds.
5. A launched smoke reaches the render loop with one loaded animation and produces a visible capture or, if visual capture is blocked externally, an explicit runtime diagnostic and screenshot of the blocker.

## 2. Current code evidence

- `CEldenRingApp` already selects `CEldenRingAssetProbeScene` with `--scene=probe`.
- `CEldenRingAssetProbeScene` currently owns only `CRHITestCubeRenderer`; it is the smallest isolated smoke surface.
- `ModelRenderer::Initialize` resolves a `.wmesh`, loads the adjacent same-stem `.wskel/.wmat`, then scans the adjacent `anims` directory for `.wanim` files.
- The cooked source bundle has `wskel` hash `0xf5ba6d047a19b23a`; `sk_transformationattack.wanim` has the same hash, 15 channels, 99 ticks, and 24 TPS.
- The Blender mesh is approximately 290 units tall on Y, so a `0.01` uniform scale gives a roughly 2.9-unit display height.

## 3. Ownership and boundaries

- Source assets remain outside the repository in `C:/Users/user/Desktop/Resource_LostArk`.
- Runtime consumption uses only canonical Winters binaries under `Client/Bin/Resource`.
- No Engine, Shared/GameSim, server, RHI, converter, or normal Elden showcase behavior changes.
- This is an explicit local asset-probe path, not the normal default scene.

## 4. Planned changes

### 4.1 Runtime bundle placement

Copy without format mutation:

```text
Resource_LostArk/03_RuntimePack/EldenSmoke/Character/SK_GSC_BST_00/sk_gsc_bst_00.wmesh
  -> Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/SK_GSC_BST_00/sk_gsc_bst_00.wmesh
Resource_LostArk/03_RuntimePack/EldenSmoke/Character/SK_GSC_BST_00/sk_gsc_bst_00.wskel
  -> Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/SK_GSC_BST_00/sk_gsc_bst_00.wskel
Resource_LostArk/03_RuntimePack/EldenSmoke/Character/SK_GSC_BST_00/sk_gsc_bst_00.wmat
  -> Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/SK_GSC_BST_00/sk_gsc_bst_00.wmat
Resource_LostArk/03_RuntimePack/EldenSmoke/Character/SK_GSC_BST_00/sk_transformationattack.wanim
  -> Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/SK_GSC_BST_00/anims/sk_transformationattack.wanim
```

### 4.2 `EldenRingClient/Public/EldenRingProbeScene.h`

Add the `ModelRenderer` forward declaration below the existing renderer declaration:

```cpp
class CRHITestCubeRenderer;
class ModelRenderer;
```

Add one optional renderer owner below `m_pCubeRenderer`:

```cpp
std::unique_ptr<CRHITestCubeRenderer> m_pCubeRenderer;
std::unique_ptr<ModelRenderer> m_pCharacterRenderer;
```

### 4.3 `EldenRingClient/Private/EldenAssetProbeScene.cpp`

Add the existing model renderer include and an explicit command-line selector:

```cpp
#include "EldenRingRHITestCubeRenderer.h"
#include "GameInstance.h"
#include "Renderer/Model/Renderer/ModelRenderer.h"
#include "RHI/Interface/IRHIDevice.h"

#include <Windows.h>

#include <cstdio>
#include <cwchar>

namespace
{
    constexpr const char* kLostArkCharacterMesh =
        "Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/"
        "SK_GSC_BST_00/sk_gsc_bst_00.wmesh";
    constexpr const char* kLostArkCharacterAnimation = "sk_transformationattack";
    constexpr f32_t kDegToRad = 3.14159265358979323846f / 180.f;

    bool IsLostArkCharacterRequested()
    {
        const wchar_t* const pCommandLine = ::GetCommandLineW();
        return pCommandLine &&
            (wcsstr(pCommandLine, L"--asset=lostark-character") ||
             wcsstr(pCommandLine, L"/asset:lostark-character"));
    }
}
```

At the start of `OnEnter`, before cube creation, add the isolated character path:

```cpp
    if (IsLostArkCharacterRequested())
    {
        m_pCharacterRenderer = std::make_unique<ModelRenderer>();
        if (!m_pCharacterRenderer->Initialize(kLostArkCharacterMesh))
        {
            OutputDebugStringA("[EldenRingAssetProbeScene] Lost Ark character load failed\n");
            m_pCharacterRenderer.reset();
            return false;
        }

        const Mat4 matWorld =
            Mat4::Scale(Vec3{ 0.01f, 0.01f, 0.01f }) *
            Mat4::RotationY(180.f * kDegToRad) *
            Mat4::Translation(Vec3{ 0.f, 1.45f, 0.f });
        m_pCharacterRenderer->UpdateTransform(matWorld);
        if (!m_pCharacterRenderer->PlayAnimationByNameAdvanced(
                kLostArkCharacterAnimation,
                true,
                false,
                1.f))
        {
            OutputDebugStringA("[EldenRingAssetProbeScene] Lost Ark animation missing\n");
            m_pCharacterRenderer.reset();
            return false;
        }

        char message[192]{};
        sprintf_s(message,
                  "[EldenRingAssetProbeScene] Lost Ark animation ready: %s count=%u\n",
                  kLostArkCharacterAnimation,
                  m_pCharacterRenderer->GetAnimationCount());
        OutputDebugStringA(message);
        return true;
    }
```

Extend lifecycle methods without changing the cube branch:

```cpp
void CEldenRingAssetProbeScene::OnExit()
{
    m_pCharacterRenderer.reset();
    m_pCubeRenderer.reset();
}

void CEldenRingAssetProbeScene::OnUpdate(f32_t deltaTime)
{
    if (m_pCharacterRenderer)
        m_pCharacterRenderer->Update(deltaTime);
    else if (m_pCubeRenderer)
        m_pCubeRenderer->Update(deltaTime);
}

void CEldenRingAssetProbeScene::OnRender()
{
    IRHIDevice* pDevice = CGameInstance::Get()->Get_RHIDevice();

    if (m_pCharacterRenderer)
    {
        const Vec3 vEye{ 0.f, 1.5f, -5.2f };
        const Vec3 vTarget{ 0.f, 1.45f, 0.f };
        const Mat4 matView = Mat4::LookAt(vEye, vTarget, Vec3{ 0.f, 1.f, 0.f });
        const Mat4 matProj = Mat4::Perspective(55.f * kDegToRad, 16.f / 9.f, 0.1f, 100.f);
        const Mat4 matViewProj = matView * matProj;
        m_pCharacterRenderer->UpdateCamera(matViewProj, vEye);
        m_pCharacterRenderer->Render();
    }
    else if (m_pCubeRenderer)
    {
        m_pCubeRenderer->Render(pDevice);
    }
}
```

## 5. Verification

1. Run converter `info` on source and placed runtime binaries; compare skeleton hashes.
2. Build `EldenRingClient/Include/EldenRingClient.vcxproj` as `Debug|x64`.
3. Launch from the repository working directory:

```powershell
EldenRingClient/Bin/Debug/WintersElden.exe --rhi=dx11 --scene=probe --asset=lostark-character
```

4. Launch visibly with `Start-Process -PassThru`, wait at most 10 seconds, confirm the process remains alive, and capture only the `WintersElden` window to `.md/build/lostark-character-elden-smoke/`.
5. Close only that captured process after verification.
6. If orientation or framing is wrong, adjust only the smoke transform/camera constants and repeat capture.

## 6. Critique gate

Independent reviewer: `/root/lostark_character_smoke_critique`.

First pass: `P0=0, P1=1, P2=3`, not passed.

- P1 bare `EldenRing/...` path bypasses canonical resource-root parsing: **accepted**. Changed to the existing `Client/Bin/Resource/EldenRing/...` convention.
- P2 void animation play and unconditional ready log: **accepted**. Changed to checked `PlayAnimationByNameAdvanced`, failure exit, and an animation-count diagnostic.
- P2 fixed 16:9 projection: **rejected for this bounded smoke**. `main.cpp` fixes the smoke window to 1280x720 and runtime resize support is outside this asset validation slice.
- P2 launch/capture procedure was underspecified: **accepted**. Added visible bounded launch, capture destination, and targeted shutdown.

Re-critique pending. Implementation must not start until no accepted or held P0/P1 remains.

Second pass: `P0=0, P1=1`, not passed.

- P1 `sprintf_s` was planned without an explicit `<cstdio>` include: **accepted**. Added `<cstdio>` to the intended translation-unit includes.

Final re-critique pending.

Final pass: `P0=0, P1=0`, **PASS**. The implementation gate is open.

Implementation observation: the first capture produced no model draw while using the Limgrave-oriented submesh frustum mask. This bounded one-model smoke now calls direct `Render()` so validation does not depend on cooked submesh bounds; no normal showcase behavior is changed.

## 7. User pivot - active implementation override

The user rejected the isolated black-background probe and requested the existing Elden Limgrave map, camera, lighting, and placement editor as the verification surface. All probe-scene C++ edits were reverted; Sections 4.2 and 4.3 above are retained only as the abandoned attempt record and must not be applied.

The active implementation is data-only:

1. Keep the runtime bundle from Section 4.1.
2. Append the following entry to `Client/Bin/Resource/EldenRing/Maps/Limgrave/showcase_character_placement.json`, after `treeguard c3251`:

```json
{
  "label": "LostArk SK_GSC_BST_00",
  "model": "sk_gsc_bst_00",
  "wmesh": "Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/SK_GSC_BST_00/sk_gsc_bst_00.wmesh",
  "position": [11.862, 106.249, -120.100],
  "rotationDeg": [0.0, 173.100, 0.0],
  "axisFixDeg": [0.0, 0.0, 0.0],
  "scale": [0.0100, 0.0100, 0.0100],
  "animated": true
}
```

3. Build `WintersElden` and launch the normal default scene with `--rhi=dx11` only.
4. Leave the visible app open for the user. In `Elden Placement Editor`, `Frame Lineup` focuses the character row and the new label can be selected for transform inspection.

The zero axis fix is intentional: this FBX was exported Y-up through Blender, unlike the existing FromSoftware assets that require the scene's X+90 correction. Its local minimum Y is `-144.903`; at `0.01` scale the center is translated to `106.249` so the feet land at the lineup ground height `104.800`.

This override requires a focused re-critique before editing the placement JSON.

Section 7 focused re-critique: `P0=0, P1=0`, **PASS**. The data-only implementation gate is open.
