# -*- coding: utf-8 -*-
r"""sync_vcxproj_filters.py - .vcxproj.filters를 물리 트리 미러로 재생성/검증한다.

정책 (2026-07-25 계획서 .md/plan/2026-07-25_FOLDER_FILTERS_CMAKE_MIRROR_PLAN.md):
- 물리 폴더가 유일 진실. 필터 경로 = vcxproj 등록 항목의 실제 디렉터리
  (프로젝트 논리 루트 기준 상대 경로). 루트 직속 파일은 필터 없음.
- 논리 루트 밖 파일은 "_Imported\<레포 상대 dir>" 아래에 미러
  (예: Client의 ..\Shared\Network -> _Imported\Shared\Network).
- .filters는 이 도구로만 재생성한다. 수동 편집 금지 (.claude/gotchas.md 2026-07-25).
- --check: 필터 파일 불일치 / scan 범위 내 미등록 소스 / 스테일 등록 /
  scan 루트 부재를 종료 코드 1로 보고한다. 수정하지 않는다.
  GameSim PreBuildEvent에 배선되어 빌드를 실패시키는 게이트다.
- SCAN_SKIP_DIRS는 "경로 무관 이름 일치"(소문자 비교)다 - scan 루트 아래 어떤 깊이든
  같은 이름의 디렉터리는 게이트에서 제외된다.

사용:
  python Tools/BuildSystem/sync_vcxproj_filters.py            # 전 프로젝트 재생성
  python Tools/BuildSystem/sync_vcxproj_filters.py --check    # 검증만 (게이트 모드)
"""
import argparse
import os
import sys
import uuid
import xml.etree.ElementTree as ET
from xml.sax.saxutils import escape, quoteattr

if os.sep != "\\":
    sys.exit("sync_vcxproj_filters.py: Windows 전용 도구다 (msvc 경로 규칙 의존).")

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
NS = "http://schemas.microsoft.com/developer/msbuild/2003"

# 8개 vcxproj 전수 실측 태그 3종 (2026-07-25). 새 파일 아이템 태그가 등장하면 여기에 추가.
ITEM_TAGS = ["ClInclude", "ClCompile", "None"]

SRC_EXT = {".h", ".hpp", ".inl", ".c", ".cpp", ".cc", ".cxx",
           ".hlsl", ".hlsli", ".fx", ".natvis", ".rc", ".ico", ".fbs", ".def"}
SCAN_SKIP_DIRS = {"bin", "intermediate", ".vs", "obj", "x64"}

# scan: 이 범위의 소스는 전부 vcxproj에 등록돼 있어야 한다 (미등록 = 게이트 실패).
# allow_unregistered: 소유권 예외 (레포 상대 경로, 백슬래시).
PROJECTS = [
    {
        "name": "Engine",
        "vcxproj": r"Engine\Include\Engine.vcxproj",
        "root": r"Engine",
        "scan": [r"Engine\Private", r"Engine\Public", r"Engine\Include"],
        "allow_unregistered": [],
    },
    {
        "name": "Client",
        "vcxproj": r"Client\Include\Client.vcxproj",
        "root": r"Client",
        "scan": [r"Client\Private", r"Client\Public"],
        "allow_unregistered": [],
    },
    {
        "name": "Server",
        "vcxproj": r"Server\Include\Server.vcxproj",
        "root": r"Server",
        "scan": [r"Server\Private", r"Server\Public"],
        "allow_unregistered": [],
    },
    {
        "name": "GameSim",
        "vcxproj": r"Shared\GameSim\Include\GameSim.vcxproj",
        "root": r"Shared\GameSim",
        "scan": [r"Shared\GameSim"],
        "allow_unregistered": [],
    },
    {
        "name": "WintersAssetConverter",
        "vcxproj": r"Tools\WintersAssetConverter\WintersAssetConverter.vcxproj",
        "root": r"Tools\WintersAssetConverter",
        "scan": [r"Tools\WintersAssetConverter"],
        "allow_unregistered": [],
    },
    {
        "name": "SimLab",
        "vcxproj": r"Tools\SimLab\SimLab.vcxproj",
        "root": r"Tools\SimLab",
        "scan": [r"Tools\SimLab"],
        "allow_unregistered": [],
    },
    {
        # Tools\Harness의 나머지 probe들은 각자 Run*.ps1로 단독 빌드 - scan 제외
        "name": "ReplayClientSmoke",
        "vcxproj": r"Tools\Harness\ReplayClientSmoke.vcxproj",
        "root": r"Tools\Harness",
        "scan": [],
        "allow_unregistered": [],
    },
    {
        "name": "EldenRingClient",
        "vcxproj": r"EldenRingClient\Include\EldenRingClient.vcxproj",
        "root": r"EldenRingClient",
        "scan": [r"EldenRingClient\Private", r"EldenRingClient\Public"],
        "allow_unregistered": [],
    },
]


def parse_vcxproj_items(vcx_abs):
    """[(tag, include_str, resolved_abs_path)] 반환. 등록 파일 부재 시 그대로 반환(스테일 검출용)."""
    tree = ET.parse(vcx_abs)
    vcx_dir = os.path.dirname(vcx_abs)
    items = []
    for tag in ITEM_TAGS:
        for el in tree.getroot().iter("{%s}%s" % (NS, tag)):
            inc = el.get("Include")
            if inc:
                items.append((tag, inc, os.path.normpath(os.path.join(vcx_dir, inc))))
    return items


def filter_path_for(abs_path, root_abs):
    rel = os.path.relpath(abs_path, root_abs)
    if rel.startswith(".."):
        repo_rel = os.path.relpath(abs_path, REPO)
        if repo_rel.startswith(".."):
            return "_Imported"
        d = os.path.dirname(repo_rel)
        return ("_Imported\\" + d) if d else "_Imported"
    d = os.path.dirname(rel)
    return d  # ""(루트 직속)면 필터 없음


def filter_guid(project_name, filter_path):
    u = uuid.uuid5(uuid.NAMESPACE_URL, "winters-filters:%s:%s" % (project_name, filter_path.lower()))
    return "{%s}" % str(u).upper()


def build_filters_xml(project, items):
    root_abs = os.path.join(REPO, project["root"])
    per_item = []  # (tag, include, filter_path)
    filters = set()
    for tag, inc, absp in items:
        fp = filter_path_for(absp, root_abs)
        per_item.append((tag, inc, fp))
        # 모든 조상 필터 등록
        while fp:
            filters.add(fp)
            fp = os.path.dirname(fp) if "\\" in fp else ""

    lines = []
    lines.append('<?xml version="1.0" encoding="utf-8"?>')
    lines.append('<Project ToolsVersion="4.0" xmlns="%s">' % NS)
    lines.append('  <ItemGroup>')
    for fp in sorted(filters, key=str.lower):
        lines.append('    <Filter Include=%s>' % quoteattr(fp))
        lines.append('      <UniqueIdentifier>%s</UniqueIdentifier>' % filter_guid(project["name"], fp))
        lines.append('    </Filter>')
    lines.append('  </ItemGroup>')
    for tag in ITEM_TAGS:
        tagged = sorted([x for x in per_item if x[0] == tag], key=lambda x: x[1].lower())
        if not tagged:
            continue
        lines.append('  <ItemGroup>')
        for _, inc, fp in tagged:
            if fp:
                lines.append('    <%s Include=%s>' % (tag, quoteattr(inc)))
                lines.append('      <Filter>%s</Filter>' % escape(fp))
                lines.append('    </%s>' % tag)
            else:
                lines.append('    <%s Include=%s />' % (tag, quoteattr(inc)))
        lines.append('  </ItemGroup>')
    lines.append('</Project>')
    return "\r\n".join(lines) + "\r\n"


def scan_unregistered(project, items, report_failure):
    registered = {absp.lower() for _, _, absp in items}
    allow = {os.path.normpath(os.path.join(REPO, p)).lower() for p in project["allow_unregistered"]}
    missing = []
    for scan_rel in project["scan"]:
        base = os.path.join(REPO, scan_rel)
        if not os.path.isdir(base):
            report_failure("[%s] SCAN ROOT MISSING: %s" % (project["name"], scan_rel))
            continue
        for dirpath, dirnames, filenames in os.walk(base):
            dirnames[:] = [d for d in dirnames if d.lower() not in SCAN_SKIP_DIRS]
            for f in filenames:
                if os.path.splitext(f)[1].lower() not in SRC_EXT:
                    continue
                absp = os.path.normpath(os.path.join(dirpath, f))
                if absp.lower() not in registered and absp.lower() not in allow:
                    missing.append(os.path.relpath(absp, REPO))
    return sorted(missing)


def run(check_only):
    failures = [0]

    def report_failure(msg):
        print(msg)
        failures[0] += 1

    for project in PROJECTS:
        vcx_abs = os.path.join(REPO, project["vcxproj"])
        items = parse_vcxproj_items(vcx_abs)

        for _, _, absp in items:
            if not os.path.exists(absp):
                report_failure("[%s] STALE registration (file missing): %s"
                               % (project["name"], os.path.relpath(absp, REPO)))

        for m in scan_unregistered(project, items, report_failure):
            report_failure("[%s] UNREGISTERED source on disk (or registered under a tag missing from ITEM_TAGS): %s"
                           % (project["name"], m))

        generated = build_filters_xml(project, items)
        filters_abs = vcx_abs + ".filters"
        current = None
        if os.path.exists(filters_abs):
            with open(filters_abs, "r", encoding="utf-8-sig") as f:
                current = f.read().replace("\r\n", "\n").replace("\n", "\r\n")
        if current != generated:
            if check_only:
                report_failure("[%s] FILTERS OUT OF SYNC: %s"
                               % (project["name"], project["vcxproj"] + ".filters"))
            else:
                with open(filters_abs, "w", encoding="utf-8-sig", newline="") as f:
                    f.write(generated)
                print("[%s] filters regenerated: %s" % (project["name"], project["vcxproj"] + ".filters"))
        else:
            print("[%s] filters up to date" % project["name"])
    return failures[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true", help="검증만, 수정 없음 (게이트 모드)")
    args = ap.parse_args()
    failures = run(args.check)
    if failures:
        print("FAILED: %d issue(s)" % failures)
        sys.exit(1)
    print("OK")


if __name__ == "__main__":
    main()
