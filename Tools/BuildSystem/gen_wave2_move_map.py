# -*- coding: utf-8 -*-
r"""gen_wave2_move_map.py - Wave 2 물리 이동 맵 v2 생성기.

입력: .md/plan/2026-07-25_wave2_curation_snapshot/ 의 구 필터 큐레이션 + 현 vcxproj.
규칙(계획서 v2): R1 인접중복 붕괴 · R2-v2 3분기(도메인 미발견/루트 직속=무이동) ·
R3 동결존(Engine ECS·Core·Sound 도메인 전체 + Include) · R4 트레일링 노이즈(Core/Manager) 제거 ·
R5-v2 페어 동결 · R7 단일파일 폴더 흡수(페어 폴더는 허용) · R8 Renderer\FX 이원화 방지.
출력: move_map_v2.tsv (old \t new \t project \t old_filter) + dispositions.tsv (skip 사유 전 항목)
"""
import os
import re
import sys
import xml.etree.ElementTree as ET
from collections import defaultdict

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SNAP = os.path.join(REPO, r".md\plan\2026-07-25_wave2_curation_snapshot")
NS = {"m": "http://schemas.microsoft.com/developer/msbuild/2003"}
ITEM_TAGS = ["ClInclude", "ClCompile", "None"]
NUM = re.compile(r"^\d+\.\s*")

PROJECTS = [
    ("Engine", r"Engine\Include\Engine.vcxproj", "Engine__Include__Engine.vcxproj.filters", "Engine"),
    ("Client", r"Client\Include\Client.vcxproj", "Client__Include__Client.vcxproj.filters", "Client"),
    ("Server", r"Server\Include\Server.vcxproj", "Server__Include__Server.vcxproj.filters", "Server"),
]

# R3 동결: Engine의 include-루트 계약 도메인은 Wave 2 범위 밖 (후속 별도)
ENGINE_FROZEN_DOMAINS = {"ECS", "Core", "Sound"}


def strip_nums(p):
    return "\\".join(NUM.sub("", s) for s in p.split("\\"))


def parse_filters_map(path):
    tree = ET.parse(path)
    fmap = {}
    for tag in ITEM_TAGS:
        for el in tree.getroot().iter("{%s}%s" % (NS["m"], tag)):
            inc = el.get("Include")
            if inc is None:
                continue
            fel = el.find("m:Filter", NS)
            fmap[inc] = fel.text if fel is not None and fel.text else ""
    return fmap


def main():
    moves = []       # (old, new, proj, filt)
    dispo = []       # (old, proj, reason)
    for name, vcx_rel, snap_name, proj_root in PROJECTS:
        vcx_abs = os.path.join(REPO, vcx_rel)
        vcx_dir = os.path.dirname(vcx_abs)
        old_filters = parse_filters_map(os.path.join(SNAP, snap_name))
        tree = ET.parse(vcx_abs)
        for tag in ITEM_TAGS:
            for el in tree.getroot().iter("{%s}%s" % (NS["m"], tag)):
                inc = el.get("Include")
                if not inc:
                    continue
                absp = os.path.normpath(os.path.join(vcx_dir, inc))
                repo_rel = os.path.relpath(absp, REPO)
                if not repo_rel.startswith(proj_root + "\\"):
                    continue  # 차입 - 소유 프로젝트에서 처리
                parts = repo_rel[len(proj_root) + 1:].split("\\")
                top, fname = parts[0], parts[-1]
                phys = parts[1:-1]
                if top == "Include":
                    dispo.append((repo_rel, name, "R3-frozen: Include SDK 진입 헤더"))
                    continue
                if top not in ("Private", "Public"):
                    continue
                if len(phys) == 0:
                    dispo.append((repo_rel, name, "R2b: 루트 직속 무이동"))
                    continue
                if len(phys) >= 2:
                    continue  # already nested - 무이동 (침묵, 정상)
                dom = phys[0]
                if name == "Engine" and dom in ENGINE_FROZEN_DOMAINS:
                    dispo.append((repo_rel, name, "R3-frozen: Engine %s 도메인 (include 계약/페어 동결)" % dom))
                    continue
                filt = old_filters.get(inc)
                if filt is None:
                    dispo.append((repo_rel, name, "구 필터 조회 실패(Wave1 이동분 등) - 무이동"))
                    continue
                stripped = strip_nums(filt) if filt else ""
                sparts = stripped.split("\\") if stripped else []
                idx = -1
                for i, sp in enumerate(sparts):
                    if sp.lower().rstrip("s") == dom.lower().rstrip("s"):
                        idx = i
                        break
                if idx < 0:
                    dispo.append((repo_rel, name, "R2a: 물리 도메인(%s)이 구 필터(%s)에 없음 - 무이동" % (dom, filt)))
                    continue
                leaf = sparts[idx + 1:]
                # R8: Engine Renderer 필터의 'FX' 중간 세그 제거 + RHI -> RHIResources
                if name == "Engine" and dom == "Renderer" and leaf and leaf[0] == "FX":
                    leaf = leaf[1:]
                    if leaf == ["RHI"]:
                        leaf = ["RHIResources"]
                # R4: 트레일링 노이즈 세그 제거
                while leaf and leaf[-1] in ("Core", "Manager"):
                    leaf = leaf[:-1]
                # R1: 인접 중복 붕괴 (dom 포함 전체 경로 기준)
                full = [top, dom] + leaf
                dedup = [full[0]]
                for s in full[1:]:
                    if s.lower() != dedup[-1].lower():
                        dedup.append(s)
                if len(dedup) <= 2:  # top+dom뿐 - 이동 없음
                    continue
                new_rel = proj_root + "\\" + "\\".join(dedup) + "\\" + fname
                if new_rel != repo_rel:
                    moves.append((repo_rel, new_rel, name, filt))

    # R5-v2 페어 정합: 같은 베이스네임(C-프리픽스 예외 포함)의 h/cpp가 한쪽만 이동하거나 리프가 다르면 Public h 경로를 정본으로 통일
    def base_key(path):
        b = os.path.splitext(os.path.basename(path))[0].lower()
        return b[1:] if b.startswith("c") and len(b) > 1 else b

    by_key = defaultdict(list)
    for m in moves:
        by_key[(m[2], base_key(m[0]))].append(m)
    fixed = []
    for key, group in by_key.items():
        hs = [m for m in group if m[0].lower().endswith((".h", ".hpp", ".inl"))]
        canon = None
        for m in hs:
            if "\\Public\\" in m[0]:
                canon = m
                break
        if canon is None and hs:
            canon = hs[0]
        if canon is not None:
            canon_leaf = os.path.dirname(canon[1]).split("\\")[2:]  # proj\top 제외
            for m in group:
                old_parts = m[1].split("\\")
                new_dir = "\\".join(old_parts[:2] + canon_leaf)
                fixed.append((m[0], new_dir + "\\" + os.path.basename(m[0]), m[2], m[3]))
        else:
            fixed.extend(group)
    moves = fixed

    # R7: 단일파일 폴더 흡수 - 타깃 dir별 파일 수 1이고 리프==베이스네임이면 부모로
    dir_count = defaultdict(int)
    for m in moves:
        dir_count[os.path.dirname(m[1])] += 1
    final = []
    for old, new, proj, filt in moves:
        d = os.path.dirname(new)
        leaf_seg = d.split("\\")[-1]
        base = os.path.splitext(os.path.basename(new))[0]
        if dir_count[d] == 1 and leaf_seg.lower() == base.lower().lstrip("c"):
            d = os.path.dirname(d)
            new = d + "\\" + os.path.basename(new)
            if new == old:
                dispo.append((old, proj, "R7: 단일파일 폴더 흡수 결과 원위치 - 무이동"))
                continue
        final.append((old, new, proj, filt))

    out_dir = os.path.join(REPO, r".md\plan\2026-07-25_wave2_curation_snapshot")
    with open(os.path.join(out_dir, "move_map_v2.tsv"), "w", encoding="utf-8") as f:
        for r in sorted(final):
            f.write("\t".join(r) + "\n")
    with open(os.path.join(out_dir, "dispositions.tsv"), "w", encoding="utf-8") as f:
        for r in sorted(dispo):
            f.write("\t".join(r) + "\n")
    per = defaultdict(int)
    for m in final:
        per[m[2]] += 1
    print("moves:", len(final), dict(per), "| dispositions:", len(dispo))


if __name__ == "__main__":
    main()
