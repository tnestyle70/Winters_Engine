# 2026-07-23 장로 처형·오브젝트 사운드·바론 부쉬·칼리스타 6번 회귀 복구 계획서

```text
Session - 장로 처형을 Ezreal.R.Cast fork로 교체하고 오브젝트 사운드, Map11 genuine foliage 누락, Kalista 6번 입력 회귀를 한 번에 닫는다
좌표: 신규 좌표 후보 · 축: C7 권위·정합성, C8 검증 병목
관련: 2026-07-19_JUNGLE_OBJECTIVE_ENDGAME_BUFFS_BALANCE_LAB_PLAN/_RESULT, 2026-07-15_MAP11_GENUINE_FOLIAGE_RECOVERY_REPORT, 2026-07-18_KALISTA_ITEM_SOUND_AOI_FIORA_YONE_RIVEN_RUNTIME_ACCEPTANCE_RESULT
```

## 1. 결정 기록

```text
① 문제·제약: Elder execute는 현재 Annie beam/burst 2 emitter이며 early-return 분기에 cue dedupe·sound가 없다. Elder BA와 execute는 각각 Jungle subKind=1 BasicAttack EffectTrigger와 kObjectiveEffectElderExecute로 분리돼 있다. Map visual foliage는 GLB의 VertexDeform_inst 803개이고 Stage bush는 B0이다. Kalista 3599는 2026-07-18 2aa67b0에서 전용 top-row 6 경로가 범용 1~6 loop로 교체된 뒤 ally Transform 위치·target validation을 잃었다.
② 전진하지 않은 대안·실패: execute에 projectile/cast sound를 붙이면 즉시 처형 서버 타임라인과 어긋난다. 부쉬를 Stage billboard나 두 번째 runtime renderer로 만들면 genuine foliage/렌더 소유권을 이중화한다. GrassTint 전체를 임의 quadrant로 이동하는 보정은 803개 샘플을 일관되게 개선하지 않는다. 3599를 별도 키 블록으로 다시 추가하면 범용 loop와 같은 키를 이중 소비한다.
③ 메커니즘: Objective.Elder.Execute는 실제 Ezreal R cast 경로가 모든 emitter lifetime을 1.0s로 override하는 것을 기준으로 1.4배속(0.714286s) fork한다. 사운드는 authoritative one-shot event의 기존 dedupe 직후 client presentation으로만 재생한다. 바론 앞 (112.5,38.0)에 기존 genuine foliage 13개를 GLB JSON node clone으로 옮기고 기존 --pretransform cook을 재사용한다. 3599는 범용 loop 안에서만 과거 ally hover 검증과 ally Transform groundPos를 복원한다.
④ 대조: 원본 Wwise mapping은 Elder BA 3개 random container, Elder execute hit 1개, Elder death 3 layer, Baron death 2 layer로 분리된다. GLB source 13개는 현재 runtime (110.94~113.58,34.22~38.38)에 오도록 이동하며 4.5m 안 13개를 예상한다. GrassTint 256x256 bilinear 중심 샘플은 saturation<0.10이 112/803, <0.18이 287/803이고 바론 후보 샘플은 RGB(16,6,49)다. 따라서 atlas 계약 복구를 완료했다고 주장하지 않는다.
⑤ 대가: 저채도 tint를 green fallback으로 75% 보정하는 가설은 foliage 재질에만 한정하되 smoothstep 0.04~0.10으로 줄여 최대 112/803 중심 샘플만 영향 후보로 둔다. 동일 카메라 A/B에서 회색 target의 `G-max(R,B)`가 0.04 이상 개선되고 기존 green control의 mean absolute RGB delta가 0.03 이하여야 채택한다. 실패하면 이 HLSL 보정만 rollback하고 atlas metadata/decode를 후속으로 넘긴다. 오디오 볼륨(BA 0.70, execute 0.85, death layer당 0.55)은 청감 튜닝 gate를 남긴다.
```

## 2. 반영해야 하는 코드

### 2-1. C:/Users/user/Desktop/Winters/Client/Private/Network/Client/EventApplier.cpp

표준 라이브러리 include 블록에 추가:

```cpp
#include <cstddef>
#include <iterator>
```

anonymous namespace의 kill-feed object kind 상수 바로 아래에 추가:

```cpp
    constexpr f32_t kElderBasicAttackVolume = 0.70f;
    constexpr f32_t kElderExecuteVolume = 0.85f;
    constexpr f32_t kObjectiveDeathLayerVolume = 0.55f;

    constexpr const wchar_t* kElderBasicAttackSounds[] = {
        L"LoL/Map/MAP/npc_map11_dragons_elder_sfx_audio_14_494176989.wav",
        L"LoL/Map/MAP/npc_map11_dragons_elder_sfx_audio_20_705068370.wav",
        L"LoL/Map/MAP/npc_map11_dragons_elder_sfx_audio_4_91742228.wav",
    };
    constexpr const wchar_t* kElderExecuteSound =
        L"LoL/Map/MAP/env_map11_srx_elemental_global_sfx_audio_10_436038687.wav";
    constexpr const wchar_t* kElderDeathSounds[] = {
        L"LoL/Map/MAP/npc_map11_dragons_elder_sfx_audio_21_731899421.wav",
        L"LoL/Map/MAP/npc_map11_dragons_elder_sfx_audio_12_450420562.wav",
        L"LoL/Map/MAP/npc_map11_dragons_elder_sfx_audio_5_96367683.wav",
    };
    constexpr const wchar_t* kBaronDeathSounds[] = {
        L"LoL/Map/MAP/npc_map11_baron_sfx_audio_55_805446954.wav",
        L"LoL/Map/MAP/npc_map11_baron_sfx_audio_59_869424594.wav",
    };

    template <std::size_t N>
    void PlayObjectiveSoundLayers(
        const wchar_t* const (&sounds)[N],
        f32_t volume)
    {
        for (const wchar_t* sound : sounds)
            CGameInstance::Get()->PlayEffect(sound, volume);
    }
```

`if (effectId == kObjectiveEffectElderExecute)` 블록 시작부를 아래로 교체해 generic 분기 전에 같은 replay event가 중복 재생되지 않게 한다:

```cpp
    if (effectId == kObjectiveEffectElderExecute)
    {
        const u64_t cueKey = BuildCueKey(
            ev->effectId(),
            ev->sourceNet(),
            ev->targetNet(),
            ev->startTick(),
            ev->flags());
        if (m_seenEffectCueKeys.size() > 4096u)
            m_seenEffectCueKeys.clear();
        if (!m_seenEffectCueKeys.insert(cueKey).second)
            return;

        const EntityID target = ResolveLiveEntity(world, entityMap, ev->targetNet());
```

같은 Elder execute 블록의 `CFxCuePlayer::PlayAll` 호출 바로 아래에 추가:

```cpp
        CGameInstance::Get()->PlayEffect(
            kElderExecuteSound,
            kElderExecuteVolume);
```

`Objective.Elder.BasicAttack`의 WFX entity 등록 loop 바로 아래에 추가:

```cpp
        const size_t soundIndex =
            static_cast<size_t>(cueKey % std::size(kElderBasicAttackSounds));
        CGameInstance::Get()->PlayEffect(
            kElderBasicAttackSounds[soundIndex],
            kElderBasicAttackVolume);
```

`ApplyKillFeed`의 `m_seenKillFeedKeys.insert(killFeedKey)` 성공 직후에 추가:

```cpp
    if (objectKind == kKillFeedObjectDragon)
    {
        PlayObjectiveSoundLayers(
            kElderDeathSounds,
            kObjectiveDeathLayerVolume);
    }
    else if (objectKind == kKillFeedObjectBaron)
    {
        PlayObjectiveSoundLayers(
            kBaronDeathSounds,
            kObjectiveDeathLayerVolume);
    }
```

### 2-2. C:/Users/user/Desktop/Winters/Data/LoL/FX/Object/Jungle/elder_execute.wfx

새 파일 전체를 아래로 교체:

```json
{
  "schema": "WintersWfx",
  "version": 1,
  "name": "Objective.Elder.Execute",
  "emitters": [
    {
      "name": "elder_execute_r_cast_bow",
      "render_type": "MeshParticle",
      "blend_mode": "Additive",
      "depth_mode": "DepthTestWriteOff",
      "model": "Client/Bin/Resource/Texture/Character/Ezreal/particles/fbx/ezreal_r_cas_bow_mesh.fbx",
      "texture": "Client/Bin/Resource/Texture/Character/Ezreal/particles/ezreal_base_r_bow_tex.png",
      "lifetime": 0.714286,
      "fade_in": 0.028571,
      "fade_out": 0.114286,
      "scale": [0.0125, 0.0125, 0.0125],
      "color": [1.32, 1.00, 0.28, 0.70],
      "attach_offset": [0.0, 1.44, 0.48],
      "style_mode": 4,
      "style_color_a": [1.90, 1.35, 0.40, 2.10],
      "style_color_b": [0.10, 0.34, 0.95, 1.45],
      "rim_color": [0.70, 0.95, 1.60, 1.10],
      "rim_power": 3.0,
      "magic_scroll_a": [0.112, 0.420, 0.196, 0.112],
      "magic_shape": [2.40, 0.080, 0.50, 0.020],
      "magic_core": [1.80, 0.80, 1.60, 0.0],
      "material_random": 0.23
    },
    {
      "name": "elder_execute_r_cast_noodles",
      "render_type": "MeshParticle",
      "blend_mode": "Additive",
      "depth_mode": "DepthTestWriteOff",
      "model": "Client/Bin/Resource/Texture/Character/Ezreal/particles/fbx/ezreal_r_cas_noodles.fbx",
      "texture": "Client/Bin/Resource/Texture/Character/Ezreal/particles/ezreal_base_r_trail.png",
      "lifetime": 0.714286,
      "fade_in": 0.028571,
      "fade_out": 0.142857,
      "scale": [0.0110, 0.0110, 0.0110],
      "world_yaw_spin_speed": 4.9,
      "color": [0.42, 1.28, 1.45, 0.64],
      "attach_offset": [0.0, 1.22, 0.12],
      "style_mode": 4,
      "style_color_a": [0.70, 2.20, 3.20, 2.20],
      "style_color_b": [0.12, 0.38, 1.05, 1.40],
      "rim_color": [0.70, 0.95, 1.60, 1.70],
      "rim_power": 2.7,
      "magic_scroll_a": [0.028, 0.980, 0.252, 0.308],
      "magic_shape": [2.20, 0.060, 0.64, 0.038],
      "magic_core": [1.70, 0.95, 2.20, 0.0],
      "material_random": 0.57
    },
    {
      "name": "elder_execute_r_cast_pulse",
      "render_type": "MeshParticle",
      "blend_mode": "Additive",
      "depth_mode": "DepthTestWriteOff",
      "model": "Client/Bin/Resource/Texture/Character/Ezreal/particles/fbx/ezreal_r_cas_pulse.fbx",
      "texture": "Client/Bin/Resource/Texture/Character/Ezreal/particles/ezreal_r_cas_pulse.png",
      "lifetime": 0.714286,
      "start_delay": 0.042857,
      "fade_in": 0.014286,
      "fade_out": 0.128571,
      "scale": [0.0120, 0.0120, 0.0120],
      "world_yaw_spin_speed": -2.8,
      "color": [1.40, 1.05, 0.30, 0.76],
      "attach_offset": [0.0, 1.30, 0.14],
      "style_mode": 4,
      "style_color_a": [1.65, 1.20, 0.32, 1.70],
      "style_color_b": [0.10, 0.32, 0.90, 1.10],
      "rim_color": [0.70, 0.95, 1.60, 0.90],
      "rim_power": 2.6,
      "magic_scroll_a": [0.084, 0.476, 0.140, 0.140],
      "magic_shape": [2.00, 0.065, 0.42, 0.024],
      "magic_core": [1.80, 0.82, 1.55, 0.0],
      "material_random": 0.37
    },
    {
      "name": "elder_execute_r_cast_flare",
      "render_type": "Billboard",
      "blend_mode": "Additive",
      "depth_mode": "DepthTestWriteOff",
      "texture": "Client/Bin/Resource/Texture/Character/Ezreal/particles/common_flare-rainbow_blue_green_02.png",
      "lifetime": 0.714286,
      "fade_in": 0.028571,
      "fade_out": 0.128571,
      "width": 2.80,
      "height": 2.00,
      "color": [0.45, 1.45, 1.45, 0.58],
      "attach_offset": [0.0, 1.20, 0.0],
      "billboard": true,
      "alpha_clip": 0.018,
      "style_mode": 4,
      "style_color_a": [0.72, 2.20, 3.10, 2.10],
      "style_color_b": [0.10, 0.36, 1.00, 1.20],
      "rim_color": [0.70, 0.95, 1.60, 1.30],
      "magic_scroll_a": [0.028, 1.064, 0.280, 0.336],
      "magic_shape": [2.00, 0.070, 0.68, 0.044],
      "magic_core": [1.70, 0.95, 2.20, 0.0],
      "material_random": 0.67
    }
  ]
}
```

### 2-3. C:/Users/user/Desktop/Winters/Client/Private/Scene/Scene_InGameInput.cpp

anonymous namespace의 `s_uNetworkAttackMissLogCount` 아래에 추가:

```cpp
    u32_t s_uKalistaItemLogCount = 0u;
```

범용 item loop의 `const Vec3 itemPos`부터 `targetNet` 계산까지:

```cpp
            const Vec3 itemPos = ResolveMouseMapSurfacePos();
            const Vec3 origin = m_pPlayerTransform
                ? m_pPlayerTransform->GetPosition()
                : itemPos;
            NetEntityId targetNet = NULL_NET_ENTITY;
            if (m_pEntityIdMap && GetHoveredEntity() != NULL_ENTITY)
                targetNet = m_pEntityIdMap->ToNet(GetHoveredEntity());
```

아래로 교체:

```cpp
            Vec3 itemPos = ResolveMouseMapSurfacePos();
            NetEntityId targetNet = NULL_NET_ENTITY;
            if (itemId == kKalistaOathswornItemId)
            {
                const EntityID target = GetHoveredEntity();
                const bool_t bValidTarget =
                    slot == kKalistaOathswornInventorySlot &&
                    GetPlayerChampionId() == eChampion::KALISTA &&
                    target != NULL_ENTITY &&
                    target != m_PlayerEntity &&
                    m_pEntityIdMap &&
                    m_World.HasComponent<ChampionComponent>(m_PlayerEntity) &&
                    m_World.HasComponent<ChampionComponent>(target) &&
                    m_World.HasComponent<TransformComponent>(target) &&
                    m_World.GetComponent<ChampionComponent>(target).team ==
                        m_World.GetComponent<ChampionComponent>(
                            m_PlayerEntity).team;
                if (!bValidTarget)
                {
                    if (s_uKalistaItemLogCount < 32u)
                    {
                        Winters::DevSmoke::Log(
                            "[Kalista3599] reject slot=%u target=%u targetTeam=%d playerTeam=%d\n",
                            static_cast<u32_t>(slot),
                            static_cast<u32_t>(target),
                            static_cast<i32_t>(GetHoveredTeam()),
                            static_cast<i32_t>(GetPlayerTeam()));
                        ++s_uKalistaItemLogCount;
                    }
                    continue;
                }

                targetNet = m_pEntityIdMap->ToNet(target);
                if (targetNet == NULL_NET_ENTITY)
                {
                    if (s_uKalistaItemLogCount < 32u)
                    {
                        Winters::DevSmoke::Log(
                            "[Kalista3599] reject target-net target=%u\n",
                            static_cast<u32_t>(target));
                        ++s_uKalistaItemLogCount;
                    }
                    continue;
                }
                itemPos =
                    m_World.GetComponent<TransformComponent>(target).GetPosition();
                if (s_uKalistaItemLogCount < 32u)
                {
                    Winters::DevSmoke::Log(
                        "[Kalista3599] send slot=%u target=%u targetNet=%u\n",
                        static_cast<u32_t>(slot),
                        static_cast<u32_t>(target),
                        static_cast<u32_t>(targetNet));
                    ++s_uKalistaItemLogCount;
                }
            }
            else if (m_pEntityIdMap && GetHoveredEntity() != NULL_ENTITY)
            {
                targetNet = m_pEntityIdMap->ToNet(GetHoveredEntity());
            }

            const Vec3 origin = m_pPlayerTransform
                ? m_pPlayerTransform->GetPosition()
                : itemPos;
```

### 2-4. C:/Users/user/Desktop/Winters/Tools/patch_map11_baron_foliage.py

새 파일:

```python
from __future__ import annotations

import argparse
import copy
import json
import math
import struct
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
DEFAULT_GLB = ROOT / "Client/Bin/Resource/Texture/MAP/output/sr_base_flip.glb"
DEFAULT_SURFACE = (
    ROOT / "Client/Bin/Resource/Texture/MAP/output/sr_base_flip_surface.wmesh"
)
BASE_ROOT_NAME = "Maps/MapGeometry/Map11/Base"
CLONE_PREFIX = "Winters_BaronFrontFoliage_"
SOURCE_NAMES = (
    "MapGeo_Instance_410",
    "MapGeo_Instance_411",
    "MapGeo_Instance_414",
    "MapGeo_Instance_417",
    "MapGeo_Instance_428",
    "MapGeo_Instance_429",
    "MapGeo_Instance_430",
    "MapGeo_Instance_435",
    "MapGeo_Instance_442",
    "MapGeo_Instance_447",
    "MapGeo_Instance_452",
    "MapGeo_Instance_455",
    "MapGeo_Instance_457",
)
ANCHOR_NAME = "MapGeo_Instance_414"
FOLIAGE_MATERIAL = "VertexDeform_inst"
MAP_SCALE = math.sqrt(0.5) * 0.01


def require(condition: bool, message: str) -> None:
    if not condition:
        raise RuntimeError(message)


def read_glb(path: Path) -> tuple[dict, list[tuple[int, bytes]]]:
    data = path.read_bytes()
    magic, version, total_length = struct.unpack_from("<4sII", data, 0)
    require(magic == b"glTF" and version == 2, f"unsupported GLB: {path}")
    require(total_length == len(data), f"GLB length mismatch: {path}")
    chunks: list[tuple[int, bytes]] = []
    offset = 12
    while offset < len(data):
        chunk_length, chunk_type = struct.unpack_from("<II", data, offset)
        offset += 8
        payload = data[offset:offset + chunk_length]
        require(len(payload) == chunk_length, "truncated GLB chunk")
        chunks.append((chunk_type, payload))
        offset += chunk_length
    require(chunks and chunks[0][0] == 0x4E4F534A, "GLB JSON chunk missing")
    document = json.loads(chunks[0][1].rstrip(b" \0").decode("utf-8"))
    return document, chunks


def write_glb(path: Path, document: dict, chunks: list[tuple[int, bytes]]) -> None:
    json_payload = json.dumps(
        document, ensure_ascii=False, separators=(",", ":")
    ).encode("utf-8")
    json_payload += b" " * ((4 - len(json_payload) % 4) % 4)
    output_chunks = [(0x4E4F534A, json_payload), *chunks[1:]]
    total_length = 12 + sum(8 + len(payload) for _, payload in output_chunks)
    output = bytearray(struct.pack("<4sII", b"glTF", 2, total_length))
    for chunk_type, payload in output_chunks:
        output.extend(struct.pack("<II", len(payload), chunk_type))
        output.extend(payload)
    path.write_bytes(output)


def apply_matrix(matrix: list[float], point: tuple[float, float, float]) -> tuple[float, float, float]:
    x, y, z = point
    return (
        matrix[0] * x + matrix[4] * y + matrix[8] * z + matrix[12],
        matrix[1] * x + matrix[5] * y + matrix[9] * z + matrix[13],
        matrix[2] * x + matrix[6] * y + matrix[10] * z + matrix[14],
    )


def source_position_from_runtime(world_x: float, world_z: float) -> tuple[float, float]:
    return (
        (world_x - world_z) / (2.0 * MAP_SCALE),
        -(world_x + world_z) / (2.0 * MAP_SCALE),
    )


def read_surface_y(path: Path, source_x: float, source_z: float) -> float:
    data = path.read_bytes()
    require(data[:4] == b"WINT" and data[16:20] == b"WMSH", f"invalid WMesh: {path}")
    header = struct.unpack_from("<4s7IB3s", data, 16)
    submesh_count = header[1]
    vertex_stride = header[4]
    vertex_count = header[5]
    index_count = header[6]
    index_stride = header[7]
    require(vertex_stride >= 12, f"unexpected surface vertex stride: {vertex_stride}")
    require(index_stride in (2, 4), f"unexpected surface index stride: {index_stride}")
    vertex_offset = 52 + submesh_count * 48
    index_offset = vertex_offset + vertex_count * vertex_stride
    require(
        index_offset + index_count * index_stride <= len(data),
        "surface vertex/index blobs are truncated",
    )

    def read_vertex(index: int) -> tuple[float, float, float]:
        require(0 <= index < vertex_count, f"surface vertex out of range: {index}")
        return struct.unpack_from(
            "<3f", data, vertex_offset + index * vertex_stride
        )

    def read_index(byte_offset: int, ordinal: int) -> int:
        fmt = "<I" if index_stride == 4 else "<H"
        return struct.unpack_from(
            fmt,
            data,
            index_offset + byte_offset + ordinal * index_stride,
        )[0]

    candidates: list[tuple[float, float]] = []
    for submesh_index in range(submesh_count):
        desc = struct.unpack_from(
            "<5IQ20s", data, 52 + submesh_index * 48
        )
        base_vertex = desc[0] // vertex_stride
        submesh_index_offset = desc[2]
        submesh_index_count = desc[3]
        for ordinal in range(0, submesh_index_count - 2, 3):
            a = read_vertex(base_vertex + read_index(submesh_index_offset, ordinal))
            b = read_vertex(base_vertex + read_index(submesh_index_offset, ordinal + 1))
            c = read_vertex(base_vertex + read_index(submesh_index_offset, ordinal + 2))
            denominator = (
                (b[2] - c[2]) * (a[0] - c[0]) +
                (c[0] - b[0]) * (a[2] - c[2])
            )
            if abs(denominator) <= 1e-6:
                continue
            w0 = (
                (b[2] - c[2]) * (source_x - c[0]) +
                (c[0] - b[0]) * (source_z - c[2])
            ) / denominator
            w1 = (
                (c[2] - a[2]) * (source_x - c[0]) +
                (a[0] - c[0]) * (source_z - c[2])
            ) / denominator
            w2 = 1.0 - w0 - w1
            if min(w0, w1, w2) < -0.001:
                continue

            height = a[1] * w0 + b[1] * w1 + c[1] * w2
            ab = (b[0] - a[0], b[1] - a[1], b[2] - a[2])
            ac = (c[0] - a[0], c[1] - a[1], c[2] - a[2])
            cross = (
                ab[1] * ac[2] - ab[2] * ac[1],
                ab[2] * ac[0] - ab[0] * ac[2],
                ab[0] * ac[1] - ab[1] * ac[0],
            )
            cross_length = math.sqrt(sum(value * value for value in cross))
            normal_y = abs(cross[1]) / cross_length if cross_length > 1e-6 else 0.0
            candidates.append((height, normal_y))

    require(candidates, "target is not covered by a surface triangle")
    walkable = [candidate for candidate in candidates if candidate[1] >= 0.60]
    selected = max(walkable or candidates, key=lambda candidate: candidate[0])
    return selected[0]


def position_bounds(document: dict, node: dict) -> tuple[list[float], list[float]]:
    mesh = document["meshes"][node["mesh"]]
    require(mesh.get("primitives"), f"node has no mesh primitives: {node.get('name')}")
    primitive = mesh["primitives"][0]
    accessor = document["accessors"][primitive["attributes"]["POSITION"]]
    require("min" in accessor and "max" in accessor, f"POSITION bounds missing: {node.get('name')}")
    return accessor["min"], accessor["max"]


def validate_foliage_node(document: dict, node: dict) -> None:
    require("matrix" in node and len(node["matrix"]) == 16, f"matrix missing: {node.get('name')}")
    mesh = document["meshes"][node["mesh"]]
    for primitive in mesh.get("primitives", []):
        material_index = primitive.get("material")
        require(material_index is not None, f"material missing: {node.get('name')}")
        material_name = document["materials"][material_index].get("name", "")
        require(
            FOLIAGE_MATERIAL in material_name,
            f"not genuine foliage: {node.get('name')} material={material_name}",
        )


def expected_clone_matrix(
    source_matrix: list[float],
    delta_x: float,
    delta_y: float,
    delta_z: float,
) -> list[float]:
    result = list(source_matrix)
    result[12] -= delta_x
    result[13] += delta_y
    result[14] -= delta_z
    return result


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Clone genuine Map11 foliage into the missing Baron-front brush."
    )
    parser.add_argument("--glb", type=Path, default=DEFAULT_GLB)
    parser.add_argument("--surface", type=Path, default=DEFAULT_SURFACE)
    parser.add_argument("--target-x", type=float, default=112.5)
    parser.add_argument("--target-z", type=float, default=38.0)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()

    document, chunks = read_glb(args.glb)
    nodes = document["nodes"]
    name_to_indices: dict[str, list[int]] = {}
    for index, node in enumerate(nodes):
        if node.get("name"):
            name_to_indices.setdefault(node["name"], []).append(index)
    root_indices = name_to_indices.get(BASE_ROOT_NAME, [])
    require(len(root_indices) == 1, f"base root must be unique: {BASE_ROOT_NAME}")
    root_index = root_indices[0]
    root_children = document["nodes"][root_index].setdefault("children", [])
    require(
        len(root_children) == len(set(root_children)),
        "Base root contains duplicate child indices",
    )

    source_nodes: dict[str, dict] = {}
    for source_name in SOURCE_NAMES:
        indices = name_to_indices.get(source_name, [])
        require(len(indices) == 1, f"source foliage must be unique: {source_name}")
        source_index = indices[0]
        require(
            root_children.count(source_index) == 1,
            f"source must be exactly one direct Base child: {source_name}",
        )
        source_node = nodes[source_index]
        validate_foliage_node(document, source_node)
        source_nodes[source_name] = source_node

    anchor = source_nodes[ANCHOR_NAME]
    anchor_min, anchor_max = position_bounds(document, anchor)
    anchor_local = (
        (anchor_min[0] + anchor_max[0]) * 0.5,
        anchor_min[1],
        (anchor_min[2] + anchor_max[2]) * 0.5,
    )
    anchor_transformed = apply_matrix(anchor["matrix"], anchor_local)
    anchor_source = (
        -anchor_transformed[0],
        anchor_transformed[1],
        -anchor_transformed[2],
    )
    target_source_x, target_source_z = source_position_from_runtime(
        args.target_x, args.target_z
    )
    target_source_y = read_surface_y(
        args.surface, target_source_x, target_source_z
    )
    delta_x = target_source_x - anchor_source[0]
    delta_y = target_source_y - anchor_source[1]
    delta_z = target_source_z - anchor_source[2]

    expected_names = {
        f"{CLONE_PREFIX}{source_name}"
        for source_name in SOURCE_NAMES
    }
    existing_names = expected_names.intersection(name_to_indices)
    require(
        not existing_names or existing_names == expected_names,
        "partial Baron-front foliage patch detected",
    )

    if existing_names:
        for source_name in SOURCE_NAMES:
            clone_name = f"{CLONE_PREFIX}{source_name}"
            clone_indices = name_to_indices.get(clone_name, [])
            require(
                len(clone_indices) == 1,
                f"patched foliage clone must be unique: {clone_name}",
            )
            clone_index = clone_indices[0]
            require(
                root_children.count(clone_index) == 1,
                f"patched foliage must be exactly one direct Base child: {clone_name}",
            )
            clone = nodes[clone_index]
            validate_foliage_node(document, clone)
            require(
                clone.get("mesh") == source_nodes[source_name].get("mesh"),
                f"patched foliage mesh drifted: {clone_name}",
            )
            expected = expected_clone_matrix(
                source_nodes[source_name]["matrix"],
                delta_x,
                delta_y,
                delta_z,
            )
            require(
                all(abs(actual - wanted) <= 1e-4 for actual, wanted in zip(clone["matrix"], expected)),
                f"patched foliage transform drifted: {clone_name}",
            )
        print(
            f"Map11 Baron-front foliage up-to-date: clones={len(existing_names)} "
            f"target=({args.target_x:.2f},{args.target_z:.2f})"
        )
        return 0

    require(not args.check, "Map11 Baron-front foliage patch is missing")
    for source_name in SOURCE_NAMES:
        clone = copy.deepcopy(source_nodes[source_name])
        clone["name"] = f"{CLONE_PREFIX}{source_name}"
        clone["matrix"] = expected_clone_matrix(
            clone["matrix"], delta_x, delta_y, delta_z
        )
        nodes.append(clone)
        root_children.append(len(nodes) - 1)

    write_glb(args.glb, document, chunks)
    print(
        f"Patched Map11 Baron-front foliage: clones={len(SOURCE_NAMES)} "
        f"target=({args.target_x:.2f},{args.target_z:.2f}) "
        f"sourceDelta=({delta_x:.3f},{delta_y:.3f},{delta_z:.3f})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
```

### 2-5. C:/Users/user/Desktop/Winters/Tools/audit_map11_foliage.py

상수 블록에 추가:

```python
BARON_FRONT_WORLD = (112.5, 38.0)
BARON_FRONT_RADIUS = 4.5
BARON_FRONT_MIN_FOLIAGE = 8
MAP_SCALE = 2 ** -0.5 * 0.01
```

`fnv1a64` 바로 위에 추가:

```python
def map_source_to_world(source_x: float, source_z: float) -> tuple[float, float]:
    return (
        MAP_SCALE * (source_x - source_z),
        -MAP_SCALE * (source_x + source_z),
    )


def count_baron_front_foliage(mesh: MeshAudit) -> int:
    target_x, target_z = BARON_FRONT_WORLD
    result = 0
    for index in mesh.foliage_indices:
        bounds = mesh.bounds[index]
        source_x = (bounds[0] + bounds[3]) * 0.5
        source_z = (bounds[2] + bounds[5]) * 0.5
        world_x, world_z = map_source_to_world(source_x, source_z)
        if math.hypot(world_x - target_x, world_z - target_z) <= BARON_FRONT_RADIUS:
            result += 1
    return result
```

import 블록에 `import math`를 추가한다.

`main`에서 visual audit 직후에 추가:

```python
    baron_front_foliage = count_baron_front_foliage(visual)
    require(
        baron_front_foliage >= BARON_FRONT_MIN_FOLIAGE,
        "Baron-front genuine foliage is still missing: "
        f"actual={baron_front_foliage} expected>={BARON_FRONT_MIN_FOLIAGE}",
    )
```

최종 출력에 `baronFront={baron_front_foliage}`를 추가한다.

### 2-6. C:/Users/user/Desktop/Winters/Shaders/Mesh3D.hlsl

`ResolveGrassTintUV` 아래에 추가:

```hlsl
float3 ApplyNeutralGrassTintHypothesis(float3 grassTint)
{
    const float tintMax = max(grassTint.r, max(grassTint.g, grassTint.b));
    const float tintMin = min(grassTint.r, min(grassTint.g, grassTint.b));
    const float saturation = (tintMax - tintMin) / max(tintMax, 0.0001f);
    const float neutralMask = 1.f - smoothstep(0.04f, 0.10f, saturation);
    const float luminance = dot(grassTint, float3(0.2126f, 0.7152f, 0.0722f));
    const float3 greenFallback =
        saturate(luminance * float3(0.78f, 1.04f, 0.70f));
    return lerp(grassTint, greenFallback, neutralMask * 0.75f);
}
```

기존 코드:

```hlsl
        const float3 grassTint =
            g_GrassTintMap.Sample(g_GrassTintSampler, input.vGrassTintUV).rgb;
        texColor.rgb = saturate(texColor.rgb * grassTint * 2.f);
```

아래로 교체:

```hlsl
        const float3 grassTint = ApplyNeutralGrassTintHypothesis(
            g_GrassTintMap.Sample(
                g_GrassTintSampler,
                input.vGrassTintUV).rgb);
        texColor.rgb = saturate(texColor.rgb * grassTint * 2.f);
```

`Skinned3D.hlsl`은 Map11 static foliage 경로가 아니므로 수정하지 않는다.

## 3. 검증·예측

```text
예측:
- Elder BA와 execute는 서로 다른 authoritative event에서 각각 1회 재생되고, execute replay/rebase 중복은 m_seenEffectCueKeys가 막는다.
- execute WFX는 Ezreal.R.Cast와 같은 4 emitter/resource/style을 쓰되 화면에서 보던 1.0s lifetime 기준 0.714286s로 끝난다.
- Elder BA는 3개 원본 hit 중 cueKey 기반 1개만, execute는 hit 1개만, Elder/Baron death는 각각 3/2 layer가 kill-feed dedupe 뒤 재생된다.
- Map cook 후 visual foliage 803→816, visual submesh 1080→1093, surface submesh 277 유지, Stage B0 유지, Baron-front 4.5m 안 genuine foliage 13개를 예상한다.
- top-row 6에서 실제 ChampionComponent 기준 same-team non-self Champion hover만 targetNet과 ally Transform 위치로 전송된다. alive/range/targetable 같은 authoritative target gate는 기존처럼 서버가 판정한다. 다른 item slot 1~6은 기존 범용 경로를 유지한다.
- 회색 tint 샘플은 밝기를 대체로 유지하면서 녹색 chroma를 회복한다. 채도 0.10 이상인 foliage tint는 변하지 않는다.

검증 명령:
- `py -3 Tools/patch_map11_baron_foliage.py`
- `py -3 Tools/patch_map11_baron_foliage.py --check`
- `powershell -ExecutionPolicy Bypass -File Tools/convert_all_assets.ps1 -Mode maps`
- `py -3 Tools/audit_map11_foliage.py`
- `py -3 Tools/LoLData/Test-WfxTintRegression.py`
- WFX JSON semantic 검사: 4 emitter, lifetime 전부 0.714286, Ezreal R resource/style 보존, scroll/spin 1.4배 확인.
- Client Debug isolated OutDir/IntDir build, SimLab objective/Kalista probe, `git diff --check`.

미검증:
- 현재 automated test는 실제 FMOD 청감, target attach 위치의 execute 가독성, Map11 런타임 지면 접점, FOW 전후 색상을 픽셀로 판정하지 않는다.

확인 필요:
- 정상 F5에서 Elder BA 1회/execute 1회/death layer와 Baron death layer 청감 확인.
- Elder buff champion으로 threshold 아래 적 처형 시 4-emitter FX가 처형 대상에 붙고 약 0.714s에 끝나는지 확인.
- 바론 앞 (112.5,38.0) 부쉬가 terrain에 뜨거나 묻지 않고 concealment volume과 겹치는지 확인.
- FOW reveal-all 상태의 기존 회색/초록 부쉬와 FOW 적용 상태를 같은 카메라로 A/B 캡처한다. 회색 target의 `G-max(R,B)` 개선이 0.04 미만이거나 기존 green control의 mean absolute RGB delta가 0.03을 넘으면 HLSL 가설을 rollback한다.
- Kalista가 slot 6의 3599를 아군 champion에 top-row 6으로 사용하면 `[Kalista3599] send` 후 item 소비/의식 시작이 보이는지 확인한다.
```

## 서브 에이전트 비평

```text
비평 주체: objective_fix_plan_critique 독립 read-only 비평
P0: 0건.
P1-1 수용: `std::size`/`size_t` 전이 include 의존을 지적받아 `<cstddef>`, `<iterator>`, `std::size_t`를 계획에 명시했다.
P1-2 수용: GLB full-name 상태가 duplicate name, direct-child 누락/중복, mesh drift를 up-to-date로 오판할 수 있어 exact uniqueness, root child exactly-once, mesh/material/matrix 검증을 추가했다.
P1-3 수용: GrassTint 전역 remap의 근거와 rollback 판정선이 약해 bilinear 중심 샘플 112/803(<0.10), 287/803(<0.18)을 기록하고 영향 구간을 0.04~0.10으로 축소했다. 동일 카메라 target/control의 0.04/0.03 정량 A/B gate를 추가했다.
P1-4 수용: Kalista team 판정이 hover cache에 의존하고 검증 문구가 서버 gate까지 보장하는 것처럼 쓰였다. 실제 ChampionComponent team 비교로 바꾸고 alive/range/targetable은 서버 판정임을 명시했다.
재비평 P1-1 수용: nearest vertex Y는 target에서 raw 108.94(런타임 약 1.09m) 떨어져 지면 접점을 보장하지 못한다. surface WMesh submesh index/triangle을 읽어 XZ barycentric height를 계산하도록 교체했으며 현재 후보는 단일 포함 triangle, raw Y=-79.357, normalY=0.9991이다.
2차 재비평: brush_fow_diagnosis가 triangle barycentric projection 수정본을 확인했고 `P0/P1 0 PASS`로 판정했다. 수용 또는 보류 P0/P1 0건으로 구현 gate 통과.
```

---

Session - 오브젝트 버프 공격력·재생 수치 후속 밸런스 조정
좌표: 없음 · 축: C7 권위와 정합성, C8 검증이 병목
관련: 2026-07-23_ELDER_EXECUTE_BARON_FOLIAGE_KALISTA_ITEM_REGRESSION_PLAN.md

## 1. 결정 기록

① 문제·제약: 현재 Blue 10 mana/s, Red 10 hp/s, Baron minion AD ×2.0, Elder champion AD ×1.7을 각각 50, 30, ×1.2, ×1.2로 바꾸되 JSON·fallback·generated pack·probe가 갈라지지 않아야 한다.
② 순진한 해법의 실패: JSON만 바꾸면 pack 미장착 fallback과 기존 generated cpp가 이전 수치를 유지한다.
③ 메커니즘: JSON과 `ObjectiveGameplayDef` fallback을 함께 바꾸고 generator로 pack을 재생성하며 objective probe의 관측값을 새 수치로 고정한다.
④ 대조: Baron의 “공격력”은 챔피언 공격력 필드가 없으므로 현재 존재하는 `baronMinionAttackDamageMultiplier`를 뜻한다. HP ×3, scale ×2는 유지한다.
⑤ 대가: Blue/Red 재생이 각각 5배/3배 강해지고 Baron/Elder 공격력 증폭은 약해진다. 현재 generator `--check`는 이 변경 전부터 6개 산출물이 stale이므로 동일한 현재 canonical source에서 임시 baseline/candidate를 각각 생성해 이번 delta를 네 값+필연적 hash 변화로 격리한 뒤 실제 workspace에 출판한다.

## 2. 반영해야 하는 코드

### 2-1. C:/Users/user/Desktop/Winters/Data/LoL/ServerPrivate/Gameplay/EconomyGameplayDefs.json

기존 코드:

```json
    "baronMinionAttackDamageMultiplier": 2.0,
    "baronMinionScaleMultiplier": 2.0,
    "elderAttackDamageMultiplier": 1.7,
    "elderBurnDurationSec": 3.0,
    "elderBurnTickIntervalSec": 1.0,
    "elderBurnTargetMaxHpRatioPerTick": 0.01,
    "elderExecuteThresholdRatio": 0.2,
    "blueManaRegenPerSec": 10.0,
    "redHealthRegenPerSec": 10.0,
```

아래로 교체:

```json
    "baronMinionAttackDamageMultiplier": 1.2,
    "baronMinionScaleMultiplier": 2.0,
    "elderAttackDamageMultiplier": 1.2,
    "elderBurnDurationSec": 3.0,
    "elderBurnTickIntervalSec": 1.0,
    "elderBurnTargetMaxHpRatioPerTick": 0.01,
    "elderExecuteThresholdRatio": 0.2,
    "blueManaRegenPerSec": 50.0,
    "redHealthRegenPerSec": 30.0,
```

### 2-2. C:/Users/user/Desktop/Winters/Shared/GameSim/Definitions/EconomyGameplayDef.h

기존 코드:

```cpp
    f32_t baronMinionAttackDamageMultiplier = 2.f;
    f32_t baronMinionScaleMultiplier = 2.f;
    f32_t elderAttackDamageMultiplier = 1.7f;
    f32_t elderBurnDurationSec = 3.f;
    f32_t elderBurnTickIntervalSec = 1.f;
    f32_t elderBurnTargetMaxHpRatioPerTick = 0.01f;
    f32_t elderExecuteThresholdRatio = 0.2f;
    f32_t blueManaRegenPerSec = 10.f;
    f32_t redHealthRegenPerSec = 10.f;
```

아래로 교체:

```cpp
    f32_t baronMinionAttackDamageMultiplier = 1.2f;
    f32_t baronMinionScaleMultiplier = 2.f;
    f32_t elderAttackDamageMultiplier = 1.2f;
    f32_t elderBurnDurationSec = 3.f;
    f32_t elderBurnTickIntervalSec = 1.f;
    f32_t elderBurnTargetMaxHpRatioPerTick = 0.01f;
    f32_t elderExecuteThresholdRatio = 0.2f;
    f32_t blueManaRegenPerSec = 50.f;
    f32_t redHealthRegenPerSec = 30.f;
```

### 2-3. C:/Users/user/Desktop/Winters/Tools/LoLData/Build-LoLDefinitionPack.py

기존 코드:

```python
    ("baronMinionAttackDamageMultiplier", 2.0),
    ("baronMinionScaleMultiplier", 2.0),
    ("elderAttackDamageMultiplier", 1.7),
    ("elderBurnDurationSec", 3.0),
    ("elderBurnTickIntervalSec", 1.0),
    ("elderBurnTargetMaxHpRatioPerTick", 0.01),
    ("elderExecuteThresholdRatio", 0.2),
    ("blueManaRegenPerSec", 10.0),
    ("redHealthRegenPerSec", 10.0),
```

아래로 교체:

```python
    ("baronMinionAttackDamageMultiplier", 1.2),
    ("baronMinionScaleMultiplier", 2.0),
    ("elderAttackDamageMultiplier", 1.2),
    ("elderBurnDurationSec", 3.0),
    ("elderBurnTickIntervalSec", 1.0),
    ("elderBurnTargetMaxHpRatioPerTick", 0.01),
    ("elderExecuteThresholdRatio", 0.2),
    ("blueManaRegenPerSec", 50.0),
    ("redHealthRegenPerSec", 30.0),
```

### 2-4. C:/Users/user/Desktop/Winters/Tools/SimLab/main.cpp

`RunObjectiveBuffsProbe`에서 `definitions`와 `TickContext` 초기화 사이에 추가:

```cpp
        const EconomyGameplayDef* generatedEconomy = definitions.FindEconomy();
        const ObjectiveGameplayDef fallbackObjectives{};
        if (!generatedEconomy ||
            !NearlyEqual(
                generatedEconomy->objectives.baronMinionAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(
                generatedEconomy->objectives.elderAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(generatedEconomy->objectives.blueManaRegenPerSec, 50.f) ||
            !NearlyEqual(generatedEconomy->objectives.redHealthRegenPerSec, 30.f) ||
            !NearlyEqual(fallbackObjectives.baronMinionAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(fallbackObjectives.elderAttackDamageMultiplier, 1.2f) ||
            !NearlyEqual(fallbackObjectives.blueManaRegenPerSec, 50.f) ||
            !NearlyEqual(fallbackObjectives.redHealthRegenPerSec, 30.f))
        {
            std::printf("[SimLab][Objectives] FAIL: generated/fallback tuning contract\n");
            return false;
        }
```

`RunObjectiveBuffsProbe`의 Elder AD 기대값:

```cpp
        if (!NearlyEqual(world.GetComponent<StatComponent>(allies[0]).ad, baseAd * 1.7f))
```

아래로 교체:

```cpp
        if (!NearlyEqual(world.GetComponent<StatComponent>(allies[0]).ad, baseAd * 1.2f))
```

Baron minion AD 기대값:

```cpp
            !NearlyEqual(world.GetComponent<MinionStateComponent>(minionEntity).attackDamage, 20.f) ||
```

아래로 교체:

```cpp
            !NearlyEqual(world.GetComponent<MinionStateComponent>(minionEntity).attackDamage, 12.f) ||
```

Blue/Red 1초 재생 기대값:

```cpp
        if (!NearlyEqual(world.GetComponent<ManaComponent>(allies[0]).fCurrent, 10.f) ||
            !NearlyEqual(regenHealth.fCurrent, 60.f))
```

아래로 교체:

```cpp
        if (!NearlyEqual(world.GetComponent<ManaComponent>(allies[0]).fCurrent, 50.f) ||
            !NearlyEqual(regenHealth.fCurrent, 80.f))
```

### 2-5. C:/Users/user/Desktop/Winters/.md/plan/2026-07-23_OBJECTIVE_BUFF_TUNING_DRAFT.json

새 파일:

```json
{
  "version": 1,
  "source": "Data/LoL/ServerPrivate/Gameplay/EconomyGameplayDefs.json",
  "baseBuildHash": "0xBEC4359E",
  "edits": [
    {
      "path": "/objectives/baronMinionAttackDamageMultiplier",
      "value": 1.2
    },
    {
      "path": "/objectives/elderAttackDamageMultiplier",
      "value": 1.2
    },
    {
      "path": "/objectives/blueManaRegenPerSec",
      "value": 50.0
    },
    {
      "path": "/objectives/redHealthRegenPerSec",
      "value": 30.0
    }
  ]
}
```

`baseBuildHash`는 변경 전 canonical source 전체의 실측 hash다. 실제 workspace에는 이 draft를 `--apply-draft`로 적용해 canonical `buildHash`와 derived output을 함께 출판한다.

### 2-6. C:/Users/user/Desktop/Winters/Tools/LoLData/Test-F4BalanceContracts.py

기존 코드:

```python
    require(economy["objectives"]["teamGoldPerChampion"] == 2000.0 and
            economy["objectives"]["teamLevelGrant"] == 3,
            "objective shared team reward defaults")
```

아래로 교체:

```python
    require(economy["objectives"]["teamGoldPerChampion"] == 2000.0 and
            economy["objectives"]["teamLevelGrant"] == 3,
            "objective shared team reward defaults")
    require(
        economy["objectives"]["baronMinionAttackDamageMultiplier"] == 1.2 and
        economy["objectives"]["elderAttackDamageMultiplier"] == 1.2 and
        economy["objectives"]["blueManaRegenPerSec"] == 50.0 and
        economy["objectives"]["redHealthRegenPerSec"] == 30.0,
        "objective buff tuning defaults",
    )
```

### 2-7. 생성 산출물

변경 전 canonical 11개와 schemas를 임시 baseline/candidate root에 동일하게 복사한다. baseline에는 일반 generator를, candidate에는 위 draft의 `--apply-draft`를 실행한다. 두 임시 root의 canonical/manifest/generated/parity를 비교해 네 수치와 buildHash 외 balance delta가 없음을 확인한 뒤 실제 workspace에도 같은 `--apply-draft`를 실행한다. generated cpp는 직접 편집하지 않는다.

```cpp
        def.objectives.baronMinionAttackDamageMultiplier = 1.2f;
        def.objectives.elderAttackDamageMultiplier = 1.2f;
        def.objectives.blueManaRegenPerSec = 50.f;
        def.objectives.redHealthRegenPerSec = 30.f;
```

동시에 manifest/buildHash/parity 산출물이 source-of-truth와 동기화되어야 한다.

## 3. 검증

```text
- 변경 전 임시 baseline generator PASS
- 임시 candidate `--verify-draft` / `--apply-draft` PASS
- baseline/candidate semantic delta = 네 objective 값 + buildHash
- 실제 workspace `py -3 Tools/LoLData/Build-LoLDefinitionPack.py --apply-draft .md/plan/2026-07-23_OBJECTIVE_BUFF_TUNING_DRAFT.json`
- `py -3 Tools/LoLData/Build-LoLDefinitionPack.py --check`
- generated cpp의 네 필드가 1.2/1.2/50/30인지 확인
- SimLab Debug x64 build
- `Tools/Bin/Debug/SimLab.exe --objective-buffs-only`
- `py -3 Tools/LoLData/Test-F4BalanceContracts.py`
- 관련 파일 `git diff --check`
```

## 후속 서브 에이전트 비평

```text
비평 주체: objective_fix_plan_critique read-only 비평
P0: 0건
P1-1 수용/해소: 바로 앞 대화의 표에서 Baron 수치를 “미니언 공격력 ×2”로 제시했고 사용자가 그 Baron/Elder 공격력을 1.2로 바꾸자고 답했으므로 `baronMinionAttackDamageMultiplier` 해석을 명시 확정했다.
P1-2 수용: generator의 `ECONOMY_OBJECTIVE_FLOAT_FIELDS` 기본값 네 개도 함께 동기화한다.
P1-3 수용: 직접 JSON 편집 대신 base hash 0xBEC4359E의 economy draft를 `--apply-draft`로 출판해 canonical buildHash까지 동기화한다.
P1-4 수용: 변경 전 동일 canonical source로 임시 baseline/candidate를 생성해 기존 stale 6개 동기화와 이번 네 값 delta를 분리 검증한다.
P1-5 수용: SimLab에 generated/fallback raw field assert를 추가하고 F4 contract에 canonical JSON 네 값 assert를 추가한다.
재비평: objective_fix_plan_critique가 수정된 delta와 disposition을 다시 검토해 `P0 0건, P1 0건 PASS`로 판정했다.
구현 gate: 통과
```
