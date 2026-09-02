# Session - Lost Ark WFX and HUD in the Elden Limgrave showcase result

Date: 2026-07-28
Status: PARTIAL_PASS_HANDOFF
Related plan: `2026-07-28_LOSTARK_WFX_HUD_ELDEN_SHOWCASE_PLAN.md`

## 1. Expected versus actual

| Gate | Actual result |
|---|---|
| Original Lost Ark DDS/PNG copied without mutation | PASS. SHA-256 matched for the magic-circle, fire-atlas, spark-atlas, and raid-member atlas files. |
| WFX data load | PASS. The live panel reported `WFX ready (3 emitters)` and `canonical WFX and all emitter textures loaded`. |
| HUD source-atlas display | PASS. Four colored raid rows plus the original `1024x256` atlas appeared in the live Limgrave window. |
| Visible WFX pixels | FAIL. No magic circle, fire billboard, or spark billboard was visible in the user capture despite successful load status. |
| Lost Ark character/material presentation | PARTIAL. The character bundle remains loadable, but the crowded Limgrave lineup and foliage make this a poor asset-review surface. |
| Debug x64 build | PASS. `EldenRingClient/Include/EldenRingClient.vcxproj` linked `EldenRingClient/Bin/Debug/WintersElden.exe`. |

Visible evidence:

- `.md/build/lostark-wfx-hud-elden-showcase/lostark_wfx_hud_user_capture.png`
- `.md/build/lostark-wfx-hud-elden-showcase/lostark_wfx_hud_limgrave_initial.png`
- `.md/build/lostark-wfx-hud-elden-showcase/lostark_wfx_hud_limgrave_f2.png`
- `.md/build/lostark-wfx-hud-elden-showcase/lostark_wfx_hud_limgrave_printwindow.png`

## 2. Implemented files

Runtime data:

- `Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx`
- `Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_g_symbol_magic_01_cl.dds`
- `Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_c_fire_004.dds`
- `Client/Bin/Resource/EldenRing/Runtime/Effect/LostArk/BFX_Pilot/textures/fx_a_fire_010.dds`
- `Client/Bin/Resource/EldenRing/Runtime/UI/LostArk/EFUI_RAIDMEMBERFRAME/raidmemberframe_i6.png`

Preview integration:

- `EldenRingClient/Public/EldenLimgraveShowcaseScene.h`
- `EldenRingClient/Private/EldenLimgraveShowcaseScene.cpp`

The preview integration is a diagnostic slice, not a final editor architecture. Do not extend it until the LoL WFX tool route below is evaluated.

## 3. Technical state: Cascade, WFX, Niagara-style editor

### UE3 Cascade source state

- Lost Ark UPK packages contain `ParticleSystem`, `ParticleEmitter`, and many Cascade particle-module objects.
- UModel can list their classes/counts and can export referenced textures/material-side data.
- The current UModel build does not reconstruct or export the executable Cascade graph with all distributions, curves, module order, event wiring, and game-specific behavior.
- Therefore the source state is **partially inspected and texture dependencies extracted**, not converted one-to-one.

### Winters WFX state

- `.wfx` is Winters' current runtime/authoring JSON contract. `LoadFxAssetFromFile`, `CFxSystem`, `CPlaneRenderer`, atlas playback, blend/depth modes, and the in-game WFX Effect Tool already exist.
- The Lost Ark pilot WFX was manually reconstructed from original DDS textures as three emitters. It is not generated automatically from Cascade.
- Parse and texture-load gates pass, but visible playback in the Elden preview does not. The next session must diagnose render submission/placement/state rather than re-extracting the same DDS files.

### Niagara-style direction

- Winters does not currently contain a Niagara-equivalent finished editor or a UE3-Cascade-to-Niagara/WFX translator.
- Engine `CFxGraph` / compiler work and the `WintersEldenRingEditor.exe` verification panels are prototypes.
- The current LoL runtime does not execute the graph compiler; it consumes `.wfx` through the WFX runtime path.
- Niagara remains the target authoring model: node graph, modules, parameters, timeline/curves, preview viewport, validation, and cook to WFX/runtime binaries. It must not be described as implemented parity today.

## 4. Recommended next session

Use the existing LoL product tools instead of adding more Limgrave preview code:

1. Launch `Client/Bin/Debug/WintersGame.exe` through a known replay (`--replay=<repo Replay/*.wrpl>`) so login/server setup is not required.
2. In game, press `F7` for `WFX Effect Tool`.
3. Place an authoring copy at `Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx`, load it in the tool, and press `Preview Edited`.
4. Use the existing preview anchor/distance controls to distinguish world placement from render-state failure.
5. Press `7` for the current `Model & Animation Lab`; note that it selects existing champion entities and is not yet a generic arbitrary-model browser.
6. Press `F8` for the existing UI tuner. The Lost Ark HUD atlas still needs a product-specific preview/catalog entry if it is to appear there.

There is no separate finished `WintersLOL Editor.exe` in this tree. The practical LoL editor surface today is the in-game `WintersGame.exe` tool set. `WintersEldenRingEditor.exe` is a separate DX12 prototype and its 3D viewport is not the cleanest immediate WFX validation route.

## 5. Handoff cautions

- Do not claim full Lost Ark effect conversion.
- Do not relabel the manually authored WFX as an exact Cascade graph.
- Do not call the current graph prototype Niagara parity.
- Do not continue adding a second FX runtime to Elden. Reuse `CFxSystem` in the LoL tool surface first.
- The user explicitly observed that the WFX was invisible; this visual failure overrides the green load-status text.
- Valtan/Illiakan internal asset mapping remains unverified and must not be guessed.

## 6. Decision

Accepted: retain the extracted original textures, WFX pilot, HUD atlas, hashes, and evidence.

Held: the Limgrave integration is useful only as a diagnostic record. The next session decides whether to keep it after the LoL WFX tool produces a visible effect.

Rollback rule: if the LoL tool succeeds, remove only this session's two Limgrave source-file additions with an explicit `apply_patch`; preserve the runtime/source assets and unrelated user changes.
