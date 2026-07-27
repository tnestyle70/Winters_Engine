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


def write_glb(
    path: Path,
    document: dict,
    chunks: list[tuple[int, bytes]],
) -> None:
    json_payload = json.dumps(
        document,
        ensure_ascii=False,
        separators=(",", ":"),
    ).encode("utf-8")
    json_payload += b" " * ((4 - len(json_payload) % 4) % 4)
    output_chunks = [(0x4E4F534A, json_payload), *chunks[1:]]
    total_length = 12 + sum(
        8 + len(payload)
        for _, payload in output_chunks
    )
    output = bytearray(struct.pack("<4sII", b"glTF", 2, total_length))
    for chunk_type, payload in output_chunks:
        output.extend(struct.pack("<II", len(payload), chunk_type))
        output.extend(payload)
    path.write_bytes(output)


def apply_matrix(
    matrix: list[float],
    point: tuple[float, float, float],
) -> tuple[float, float, float]:
    x, y, z = point
    return (
        matrix[0] * x + matrix[4] * y + matrix[8] * z + matrix[12],
        matrix[1] * x + matrix[5] * y + matrix[9] * z + matrix[13],
        matrix[2] * x + matrix[6] * y + matrix[10] * z + matrix[14],
    )


def source_position_from_runtime(
    world_x: float,
    world_z: float,
) -> tuple[float, float]:
    return (
        (world_x - world_z) / (2.0 * MAP_SCALE),
        -(world_x + world_z) / (2.0 * MAP_SCALE),
    )


def read_surface_y(path: Path, source_x: float, source_z: float) -> float:
    data = path.read_bytes()
    require(
        data[:4] == b"WINT" and data[16:20] == b"WMSH",
        f"invalid WMesh: {path}",
    )
    header = struct.unpack_from("<4s7IB3s", data, 16)
    submesh_count = header[1]
    vertex_stride = header[4]
    vertex_count = header[5]
    index_count = header[6]
    index_stride = header[7]
    require(
        vertex_stride >= 12,
        f"unexpected surface vertex stride: {vertex_stride}",
    )
    require(
        index_stride in (2, 4),
        f"unexpected surface index stride: {index_stride}",
    )
    vertex_offset = 52 + submesh_count * 48
    index_offset = vertex_offset + vertex_count * vertex_stride
    require(
        index_offset + index_count * index_stride <= len(data),
        "surface vertex/index blobs are truncated",
    )

    def read_vertex(index: int) -> tuple[float, float, float]:
        require(
            0 <= index < vertex_count,
            f"surface vertex out of range: {index}",
        )
        return struct.unpack_from(
            "<3f",
            data,
            vertex_offset + index * vertex_stride,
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
            "<5IQ20s",
            data,
            52 + submesh_index * 48,
        )
        base_vertex = desc[0] // vertex_stride
        submesh_index_offset = desc[2]
        submesh_index_count = desc[3]
        for ordinal in range(0, submesh_index_count - 2, 3):
            a = read_vertex(
                base_vertex + read_index(submesh_index_offset, ordinal)
            )
            b = read_vertex(
                base_vertex + read_index(submesh_index_offset, ordinal + 1)
            )
            c = read_vertex(
                base_vertex + read_index(submesh_index_offset, ordinal + 2)
            )
            denominator = (
                (b[2] - c[2]) * (a[0] - c[0])
                + (c[0] - b[0]) * (a[2] - c[2])
            )
            if abs(denominator) <= 1e-6:
                continue
            w0 = (
                (b[2] - c[2]) * (source_x - c[0])
                + (c[0] - b[0]) * (source_z - c[2])
            ) / denominator
            w1 = (
                (c[2] - a[2]) * (source_x - c[0])
                + (a[0] - c[0]) * (source_z - c[2])
            ) / denominator
            w2 = 1.0 - w0 - w1
            if min(w0, w1, w2) < -0.001:
                continue

            height = a[1] * w0 + b[1] * w1 + c[1] * w2
            ab = (
                b[0] - a[0],
                b[1] - a[1],
                b[2] - a[2],
            )
            ac = (
                c[0] - a[0],
                c[1] - a[1],
                c[2] - a[2],
            )
            cross = (
                ab[1] * ac[2] - ab[2] * ac[1],
                ab[2] * ac[0] - ab[0] * ac[2],
                ab[0] * ac[1] - ab[1] * ac[0],
            )
            cross_length = math.sqrt(
                sum(value * value for value in cross)
            )
            normal_y = (
                abs(cross[1]) / cross_length
                if cross_length > 1e-6
                else 0.0
            )
            candidates.append((height, normal_y))

    require(candidates, "target is not covered by a surface triangle")
    walkable = [
        candidate
        for candidate in candidates
        if candidate[1] >= 0.60
    ]
    selected = max(
        walkable or candidates,
        key=lambda candidate: candidate[0],
    )
    return selected[0]


def position_bounds(
    document: dict,
    node: dict,
) -> tuple[list[float], list[float]]:
    mesh = document["meshes"][node["mesh"]]
    require(
        mesh.get("primitives"),
        f"node has no mesh primitives: {node.get('name')}",
    )
    primitive = mesh["primitives"][0]
    accessor = document["accessors"][
        primitive["attributes"]["POSITION"]
    ]
    require(
        "min" in accessor and "max" in accessor,
        f"POSITION bounds missing: {node.get('name')}",
    )
    return accessor["min"], accessor["max"]


def validate_foliage_node(document: dict, node: dict) -> None:
    require(
        "matrix" in node and len(node["matrix"]) == 16,
        f"matrix missing: {node.get('name')}",
    )
    mesh = document["meshes"][node["mesh"]]
    for primitive in mesh.get("primitives", []):
        material_index = primitive.get("material")
        require(
            material_index is not None,
            f"material missing: {node.get('name')}",
        )
        material_name = document["materials"][material_index].get(
            "name",
            "",
        )
        require(
            FOLIAGE_MATERIAL in material_name,
            f"not genuine foliage: {node.get('name')} "
            f"material={material_name}",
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
        description=(
            "Clone genuine Map11 foliage into the missing Baron-front brush."
        )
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
    require(
        len(root_indices) == 1,
        f"base root must be unique: {BASE_ROOT_NAME}",
    )
    root_index = root_indices[0]
    root_children = document["nodes"][root_index].setdefault(
        "children",
        [],
    )
    require(
        len(root_children) == len(set(root_children)),
        "Base root contains duplicate child indices",
    )

    source_nodes: dict[str, dict] = {}
    for source_name in SOURCE_NAMES:
        indices = name_to_indices.get(source_name, [])
        require(
            len(indices) == 1,
            f"source foliage must be unique: {source_name}",
        )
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
        args.target_x,
        args.target_z,
    )
    target_source_y = read_surface_y(
        args.surface,
        target_source_x,
        target_source_z,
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
                "patched foliage must be exactly one direct Base child: "
                f"{clone_name}",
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
                all(
                    abs(actual - wanted) <= 1e-4
                    for actual, wanted in zip(clone["matrix"], expected)
                ),
                f"patched foliage transform drifted: {clone_name}",
            )
        print(
            "Map11 Baron-front foliage up-to-date: "
            f"clones={len(existing_names)} "
            f"target=({args.target_x:.2f},{args.target_z:.2f})"
        )
        return 0

    require(
        not args.check,
        "Map11 Baron-front foliage patch is missing",
    )
    for source_name in SOURCE_NAMES:
        clone = copy.deepcopy(source_nodes[source_name])
        clone["name"] = f"{CLONE_PREFIX}{source_name}"
        clone["matrix"] = expected_clone_matrix(
            clone["matrix"],
            delta_x,
            delta_y,
            delta_z,
        )
        nodes.append(clone)
        root_children.append(len(nodes) - 1)

    write_glb(args.glb, document, chunks)
    print(
        "Patched Map11 Baron-front foliage: "
        f"clones={len(SOURCE_NAMES)} "
        f"target=({args.target_x:.2f},{args.target_z:.2f}) "
        f"sourceDelta=({delta_x:.3f},{delta_y:.3f},{delta_z:.3f})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
