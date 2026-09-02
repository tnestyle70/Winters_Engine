# Session - Lost Ark character animation in Elden smoke result

Date: 2026-07-28
Result: PASS_WITH_TEXTURE_GAP

## Outcome

The Lost Ark `SK_GSC_BST_00` Winters binary bundle was loaded into the existing Elden Limgrave showcase rather than the isolated probe. The model, skeleton, and animation all loaded; the user visually confirmed the animated untextured mesh.

## Applied artifacts

- Runtime character root: `Client/Bin/Resource/EldenRing/Runtime/Character/LostArk/SK_GSC_BST_00`
- Mesh: `sk_gsc_bst_00.wmesh`
- Skeleton: `sk_gsc_bst_00.wskel`
- Material metadata: `sk_gsc_bst_00.wmat`
- Animation: `anims/sk_transformationattack.wanim`
- Placement: appended `LostArk SK_GSC_BST_00` to `Client/Bin/Resource/EldenRing/Maps/Limgrave/showcase_character_placement.json`

The abandoned probe-scene C++ changes were reverted. No Elden/Engine C++ source change is required for the Limgrave smoke.

## Verification

- Placement JSON parsed successfully with 7 authored showcase characters.
- Runtime mesh: 1 submesh, 17 bones, 19,164 vertices, 58,704 indices.
- Skeleton hash: `0xf5ba6d047a19b23a`.
- Animation: 15 channels, 99 ticks, 24 TPS, skeleton hash `0xf5ba6d047a19b23a`.
- Debug x64 `EldenRingClient.vcxproj` build: PASS.
- Runtime lineup log: `LostArk SK_GSC_BST_00 ... anims=1`.
- Runtime scene log: `placed=3038 failed=0 animated=10`.
- Automated capture: `.md/build/lostark-character-elden-smoke/lostark-character-limgrave-showcase.png`.
- User visual confirmation: model and animation are present; texture is absent.

## Known texture gap

`sk_gsc_bst_00.wmat` currently reports one material with an empty diffuse path, so the engine correctly falls back to its white default texture. The source export also reported an external material import:

```text
fx_m_mi_k_00.fx_k_sk_gsc_wing_01_01_op
```

The next slice is dependency closure for that material: resolve its physical package, export referenced texture objects, convert them to runtime DDS/PNG as required, and write the resolved diffuse path into the character `.wmat`. Particle/effect graph reconstruction is not part of this completed model/animation smoke.

## Review gate

- Initial probe plan final review: `P0=0, P1=0`, PASS.
- User-pivot Limgrave data-only override review: `P0=0, P1=0`, PASS.

