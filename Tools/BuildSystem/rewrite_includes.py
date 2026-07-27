# -*- coding: utf-8 -*-
r"""rewrite_includes.py - Wave 2 이동 맵 기반 include 재작성기 (MSVC quote 의미론).

각 #include "X"를 [포함 파일의 디렉터리 -> 소유 프로젝트 include 루트 순]으로 이동 전 트리에서 실해소.
해소 대상이 이동 파일이면: 이동 후에도 같은 절차로 해소되면 무변경, 아니면 해소 가능한 최단 루트 상대 경로로 재작성.

모드:
  python rewrite_includes.py --gate            # 정적 게이트: 이동 후 해소 불가/재작성 필요 목록만 출력 (수정 없음)
  python rewrite_includes.py --apply [--project Server]  # 재작성 적용 (이동 자체는 하지 않음 - git mv는 별도)
게이트/적용 모두 "이동이 아직 실행되지 않은 트리" 기준으로 동작한다 (git mv 이전에 실행).
"""
import argparse
import io
import os
import re
import sys
from collections import defaultdict

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MAP_TSV = os.path.join(REPO, r".md\plan\2026-07-25_wave2_curation_snapshot\move_map_v2.tsv")

# 소유 트리 -> quote-include 해소 루트 (실측: 각 vcxproj AdditionalIncludeDirectories + CMake 타깃)
OWNER_ROOTS = {
    "Engine": [r"Engine\Private", r"Engine\Public", r"Engine\Include",
               r"Engine\Public\ECS", r"Engine\Public\ECS\Components", r"Engine\Public\ECS\Systems",
               r"Engine\Public\Sound"],
    "Client": ["", r"Client\Public", r"Engine\Public", r"Engine\Include"],
    "Server": ["", r"Server\Public", r"Shared", r"Engine\Public", r"Engine\Include"],
    "Shared": ["", r"Shared", r"Engine\Public", r"Engine\Include"],
    "Tools":  ["", r"Client\Public", r"Server\Public", r"Engine\Public", r"Engine\Include"],
    "EldenRingClient": ["", r"EldenRingClient\Public", r"Engine\Public", r"Engine\Include"],
    "EldenRingEditor": ["", r"EldenRingEditor\Public", r"Engine\Public", r"Engine\Include"],
    "LoLEditor": ["", r"LoLEditor\Public", r"Engine\Public", r"Engine\Include"],
}
# EngineSDK\inc == Engine\Public 미러 + Engine\Include 평면 - 루트 목록에서 Engine\Public/Include로 등가 처리

SCAN_ROOTS = ["Engine", "Client", "Server", "Shared", "Tools", "EldenRingClient", "EldenRingEditor", "LoLEditor"]
SKIP_DIRS = {"external", "thirdpartylib", "bin", "intermediate", ".vs", "obj", "x64", "enginesdk"}
INC_RE = re.compile(r'^(\s*#\s*include\s*)"([^"]+)"', re.M)

def norm(p):
    return os.path.normpath(p).replace("/", "\\")

def load_map():
    mm = {}
    with open(MAP_TSV, encoding="utf-8") as f:
        for line in f:
            old, new, proj, _ = line.rstrip("\n").split("\t")
            mm[norm(old).lower()] = (norm(old), norm(new), proj)
    return mm

def owner_of(repo_rel):
    top = repo_rel.split("\\")[0]
    return top if top in OWNER_ROOTS else None

def resolve(inc, includer_dir_rel, roots, exists):
    """이동 전/후 트리 함수 exists(repo_rel)->bool 로 해소. 반환: repo_rel 또는 None."""
    cand = norm(os.path.join(includer_dir_rel, inc))
    if exists(cand):
        return cand
    for r in roots:
        cand = norm(os.path.join(r, inc)) if r else norm(inc)
        if exists(cand):
            return cand
    return None

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--gate", action="store_true")
    ap.add_argument("--apply", action="store_true")
    ap.add_argument("--project", default=None, help="이동 맵을 이 프로젝트 소유분으로 한정")
    args = ap.parse_args()

    mm_all = load_map()
    mm = {k: v for k, v in mm_all.items() if args.project is None or v[2].lower() == args.project.lower()}
    moved_new = {v[1].lower() for v in mm.values()}

    # 이동 전 존재 = 실제 디스크 / 이동 후 존재 = (디스크 - old) + new  (전체 맵 기준: 타 프로젝트 미이동분은 old 유지)
    def exists_pre(repo_rel):
        return os.path.isfile(os.path.join(REPO, repo_rel))
    def exists_post(repo_rel):
        k = repo_rel.lower()
        if k in mm:
            return False
        if k in moved_new:
            return True
        return os.path.isfile(os.path.join(REPO, repo_rel))

    # 스캔 대상 수집
    files = []
    for root in SCAN_ROOTS:
        base = os.path.join(REPO, root)
        if not os.path.isdir(base):
            continue
        for dp, dns, fns in os.walk(base):
            dns[:] = [d for d in dns if d.lower() not in SKIP_DIRS]
            for fn in fns:
                if os.path.splitext(fn)[1].lower() in (".h", ".hpp", ".inl", ".cpp", ".c", ".cc"):
                    files.append(norm(os.path.relpath(os.path.join(dp, fn), REPO)))

    unresolved, rewrites = [], []  # (file, line#, inc) / (file, old_inc, new_inc)
    for frel in files:
        fabs = os.path.join(REPO, frel)
        with open(fabs, "rb") as fh:
            raw = fh.read()
        has_bom = raw.startswith(b"\xef\xbb\xbf")
        try:
            text = raw.decode("utf-8-sig")
        except UnicodeDecodeError:
            # cp949 등 비UTF8은 재작성 대상에서 제외하고 보고만 (무단 인코딩 변환 금지)
            unresolved.append((frel, "<non-utf8 file - skipped, verify manually>"))
            continue
        owner = owner_of(frel)
        if owner is None:
            continue
        roots = OWNER_ROOTS[owner]
        # 이 파일 자체가 이동 대상이면 이동 후 자기 디렉터리 기준으로 판정
        self_mv = mm.get(frel.lower())
        post_dir = os.path.dirname(self_mv[1]) if self_mv else os.path.dirname(frel)
        pre_dir = os.path.dirname(frel)
        changed = {}
        for m in INC_RE.finditer(text):
            inc = m.group(2)
            tgt = resolve(inc.replace("/", "\\"), pre_dir, roots, exists_pre)
            if tgt is None or tgt.lower() not in mm:
                continue  # 우리 이동 대상 아님
            new_tgt = mm[tgt.lower()][1]
            # 이동 후 같은 문자열이 new_tgt로 해소되는가?
            post_hit = resolve(inc.replace("/", "\\"), post_dir, roots, exists_post)
            if post_hit is not None and post_hit.lower() == new_tgt.lower():
                continue  # 무변경으로 OK (예: 페어 동반 이동)
            # 재작성 후보: 루트 상대 최단 경로
            best = None
            for r in roots:
                if r and new_tgt.lower().startswith(r.lower() + "\\"):
                    cand = new_tgt[len(r) + 1:]
                elif not r:
                    cand = new_tgt
                else:
                    continue
                hit = resolve(cand, post_dir, roots, exists_post)
                if hit is not None and hit.lower() == new_tgt.lower():
                    if best is None or len(cand) < len(best):
                        best = cand
            if best is None:
                unresolved.append((frel, inc))
            else:
                changed[inc] = best.replace("\\", "/")
        if changed and args.apply:
            def sub(m):
                return m.group(1) + '"' + changed.get(m.group(2), m.group(2)) + '"'
            new_text = INC_RE.sub(sub, text)
            out = new_text.encode("utf-8")
            if has_bom:
                out = b"\xef\xbb\xbf" + out
            with open(fabs, "wb") as fh:
                fh.write(out)
        for old_inc, new_inc in changed.items():
            rewrites.append((frel, old_inc, new_inc))

    print("scanned:", len(files), "| rewrites:", len(rewrites), "| unresolved:", len(unresolved))
    for f, i in unresolved[:40]:
        print("UNRESOLVED:", f, '->', i)
    if args.gate and not args.apply:
        by = defaultdict(int)
        for f, o, n in rewrites:
            by[f.split("\\")[0]] += 1
        print("rewrites by tree:", dict(by))
    sys.exit(1 if unresolved else 0)

if __name__ == "__main__":
    main()
