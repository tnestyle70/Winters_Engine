# -*- coding: utf-8 -*-
r"""apply_wave2_leg.py - Wave 2 프로젝트 레그 실행기.

순서: ①rewrite_includes --apply --project X (이동 전 트리 기준)
      ②git mv 일괄  ③해당/차입 vcxproj Include= 경로 패치  ④sync_vcxproj_filters 재생성
사용: python Tools/BuildSystem/apply_wave2_leg.py Server
"""
import os
import subprocess
import sys

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
MAP_TSV = os.path.join(REPO, r".md\plan\2026-07-25_wave2_curation_snapshot\move_map_v2.tsv")

# 이동 파일을 vcxproj에 등록하는 프로젝트들 (Include= 상대 기준 디렉터리)
VCXPROJS = [
    r"Engine\Include\Engine.vcxproj",
    r"Client\Include\Client.vcxproj",
    r"Server\Include\Server.vcxproj",
    r"Shared\GameSim\Include\GameSim.vcxproj",
    r"Tools\WintersAssetConverter\WintersAssetConverter.vcxproj",
    r"Tools\SimLab\SimLab.vcxproj",
    r"Tools\Harness\ReplayClientSmoke.vcxproj",
    r"EldenRingClient\Include\EldenRingClient.vcxproj",
]


def run(cmd, cwd=REPO):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, shell=False)
    if r.returncode != 0:
        print("FAILED:", " ".join(cmd))
        print(r.stdout[-2000:] if r.stdout else "", r.stderr[-2000:] if r.stderr else "")
        sys.exit(1)
    return r.stdout


def main():
    if len(sys.argv) < 2:
        sys.exit("usage: apply_wave2_leg.py <Engine|Client|Server>")
    leg = sys.argv[1]

    moves = []
    with open(MAP_TSV, encoding="utf-8") as f:
        for line in f:
            old, new, proj, _ = line.rstrip("\n").split("\t")
            if proj.lower() == leg.lower():
                moves.append((old, new))
    if not moves:
        sys.exit("no moves for leg " + leg)
    print("[1/4] include rewrite --apply --project", leg)
    out = run([sys.executable, os.path.join(REPO, r"Tools\BuildSystem\rewrite_includes.py"),
               "--apply", "--project", leg])
    print(out.splitlines()[0] if out else "")

    print("[2/4] git mv x", len(moves))
    for old, new in moves:
        nd = os.path.dirname(os.path.join(REPO, new))
        if not os.path.isdir(nd):
            os.makedirs(nd)
        run(["git", "mv", old.replace("\\", "/"), new.replace("\\", "/")])

    print("[3/4] vcxproj path patch")
    for vp in VCXPROJS:
        vabs = os.path.join(REPO, vp)
        vdir = os.path.dirname(vabs)
        with open(vabs, "rb") as f:
            raw = f.read()
        text = raw.decode("utf-8-sig")
        bom = raw.startswith(b"\xef\xbb\xbf")
        orig = text
        for old, new in moves:
            old_rel = os.path.relpath(os.path.join(REPO, old), vdir)
            new_rel = os.path.relpath(os.path.join(REPO, new), vdir)
            text = text.replace('Include="%s"' % old_rel, 'Include="%s"' % new_rel)
        if text != orig:
            out_b = text.encode("utf-8")
            if bom:
                out_b = b"\xef\xbb\xbf" + out_b
            with open(vabs, "wb") as f:
                f.write(out_b)
            print("  patched:", vp)

    print("[4/4] filters regen")
    print(run([sys.executable, os.path.join(REPO, r"Tools\BuildSystem\sync_vcxproj_filters.py")]).splitlines()[-1])
    print("leg %s done: %d moves" % (leg, len(moves)))


if __name__ == "__main__":
    main()
