# -*- coding: utf-8 -*-
r"""generate_projects.py - vcxproj 소스 ItemGroup을 물리 트리에서 생성한다 (UE GenerateProjectFiles 축소 재현).

정책 (2026-07-25 GENERATE_PROJECTS 계획서):
- 소스 목록의 유일 원천 = 디스크 스캔(PROJECTS.scan) + 명시 차입(BORROWS) + 메타데이터 규칙(METADATA_RULES).
- vcxproj의 소스 ItemGroup만 교체하고 나머지 섹션(설정·빌드 이벤트)은 바이트 보존.
- per-file 메타데이터는 규칙 테이블로만 존재한다 - VS에서 개별 파일 설정을 바꾸면 다음 생성 때 사라진다.
  빈 요소는 기능이다 (예: lua .c의 빈 <ForcedIncludeFiles> = 상속 강제 include 해제) - 원문 그대로 보존한다.
- 멱등: 결과가 기존과 동일하면 쓰지 않는다 (타임스탬프 불변 -> 증분 빌드 무영향).

모드:
  python Tools/BuildSystem/generate_projects.py                    # 8개 vcxproj 재생성 + filters 재생성
  python Tools/BuildSystem/generate_projects.py --check            # 게이트: vcxproj 불일치/차입 실종/filters 드리프트 -> exit 1
  python Tools/BuildSystem/generate_projects.py --verify-roundtrip # 별도 파서로 현 vcxproj와 생성 결과의 의미 diff 보고
진입점: 레포 루트 GenerateProjects.bat
"""
import argparse
import glob as globmod
import os
import sys
import xml.etree.ElementTree as ET
from xml.sax.saxutils import quoteattr

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sync_vcxproj_filters as syncmod

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
NS = "http://schemas.microsoft.com/developer/msbuild/2003"

CL_COMPILE_EXT = {".cpp", ".c", ".cc", ".cxx"}
CL_INCLUDE_EXT = {".h", ".hpp", ".inl"}
OTHER_SRC_EXT = {".hlsl", ".hlsli", ".fx", ".natvis", ".rc", ".ico", ".fbs", ".def"}
SCAN_SKIP_DIRS = {"bin", "intermediate", ".vs", "obj", "x64"}

# 차입: (레포 상대 glob). 스캔 루트 밖에서 이 프로젝트가 컴파일/등록하는 파일들.
# 이동 작업(apply_wave2_leg 등) 시 이 테이블도 갱신할 것 - --check의 BORROW TARGET MISSING이 fail-loud 게이트.
BORROWS = {
    "Engine": [
        r"Engine\External\imgui\backends\imgui_impl_dx11.cpp",
        r"Engine\External\imgui\backends\imgui_impl_dx12.cpp",
        r"Engine\External\imgui\backends\imgui_impl_win32.cpp",
        r"Engine\External\imgui\imgui.cpp",
        r"Engine\External\imgui\imgui_demo.cpp",
        r"Engine\External\imgui\imgui_draw.cpp",
        r"Engine\External\imgui\imgui_tables.cpp",
        r"Engine\External\imgui\imgui_widgets.cpp",
        r"Engine\External\lua-5.4.8\src\*.c",
    ],
    "Client": [
        r"Shared\Network\UdpReliabilityChannel.cpp",
        r"Shared\Network\UdpReliabilityChannel.h",
        # SDK 산출물 대신 추적 원본을 등록 (2026-07-25 비평 P2-4)
        r"Engine\Public\FX\Asset\FxLifeCycle.h",
    ],
    "Server": [
        r"Shared\Network\UdpReliabilityChannel.cpp",
        r"Shared\Network\UdpReliabilityChannel.h",
    ],
    "GameSim": [],
    "WintersAssetConverter": [
        r"Engine\Private\AssetFormat\Anim\WAnimLoader.cpp",
        r"Engine\Private\AssetFormat\Anim\WAnimWriter.cpp",
        r"Engine\Private\AssetFormat\Anim\WSkelLoader.cpp",
        r"Engine\Private\AssetFormat\Anim\WSkelWriter.cpp",
        r"Engine\Private\AssetFormat\Common\BinaryReader.cpp",
        r"Engine\Private\AssetFormat\Common\BinaryWriter.cpp",
        r"Engine\Private\AssetFormat\Material\WMaterialLoader.cpp",
        r"Engine\Private\AssetFormat\Material\WMaterialWriter.cpp",
        r"Engine\Private\AssetFormat\Mesh\WMeshLoader.cpp",
        r"Engine\Private\AssetFormat\Mesh\WMeshWriter.cpp",
        r"Engine\Private\Resource\Animation.cpp",
        r"Engine\Private\Resource\Bone.cpp",
        r"Engine\Private\Resource\Skeleton.cpp",
    ],
    "SimLab": [
        r"Server\Private\Data\Generated\LoLGameplayDefinitions.generated.cpp",
    ],
    "ReplayClientSmoke": [
        r"Tools\Harness\ReplayClientSmoke.cpp",
        r"Client\Private\Network\Backend\CHttpClient.cpp",
        r"Client\Private\Network\Backend\ReplayClient.cpp",
        r"Client\Private\Replay\ReplayLibrary.cpp",
    ],
    "EldenRingClient": [],
}

# 스캔/차입 밖의 태그 고정 아이템 (glob 불가 형태)
EXTRA_ITEMS = {
    "EldenRingClient": [("None", r"..\CMakeLists.txt")],
}

# per-file 메타데이터 규칙: (vcxproj 상대 Include의 fnmatch 패턴, [원문 자식 줄들])
# 빈 <ForcedIncludeFiles> = C 파일에서 WintersPCH.h 강제 include 상속 해제 (기능 - 삭제 금지)
_LUA_META = ["      <PrecompiledHeader>NotUsing</PrecompiledHeader>",
             "      <ForcedIncludeFiles>",
             "      </ForcedIncludeFiles>"]
METADATA_RULES = {
    "Engine": [
        (r"..\External\lua-5.4.8\src\*.c", _LUA_META),
        (r"..\Private\Core\Profiler\TracyClientImpl.cpp", _LUA_META),
        (r"..\Private\Core\WintersPCH.cpp", ["      <PrecompiledHeader>Create</PrecompiledHeader>"]),
    ],
    "Client": [
        # [Phase T] R-4: CommandQueueComponent는 전 구성 빌드 제외 (사유 원장: 구 vcxproj 주석에서 이관)
        (r"..\Private\GamePlay\CommandQueue\CommandQueueComponent.cpp",
         ["      <ExcludedFromBuild>true</ExcludedFromBuild>"]),
        # [Phase T] R-4: 기본 제외 + Debug/Release x64에서만 활성 (구 vcxproj 원문 보존)
        (r"..\Private\GamePlay\Systems\Input\InputSystem.cpp",
         ["      <ExcludedFromBuild>true</ExcludedFromBuild>",
          "      <ExcludedFromBuild Condition=\"'$(Configuration)|$(Platform)'=='Debug|x64'\">false</ExcludedFromBuild>",
          "      <ExcludedFromBuild Condition=\"'$(Configuration)|$(Platform)'=='Release|x64'\">false</ExcludedFromBuild>"]),
        (r"..\Private\GamePlay\Systems\SkillDispatchSystem.cpp",
         ["      <ExcludedFromBuild>true</ExcludedFromBuild>",
          "      <ExcludedFromBuild Condition=\"'$(Configuration)|$(Platform)'=='Debug|x64'\">false</ExcludedFromBuild>",
          "      <ExcludedFromBuild Condition=\"'$(Configuration)|$(Platform)'=='Release|x64'\">false</ExcludedFromBuild>"]),
    ],
}


def tag_for(path):
    ext = os.path.splitext(path)[1].lower()
    if ext in CL_COMPILE_EXT:
        return "ClCompile"
    if ext in CL_INCLUDE_EXT:
        return "ClInclude"
    if ext in OTHER_SRC_EXT:
        return "None"
    return None


def collect_items(project):
    """[(tag, vcxproj-상대 Include)] - 스캔 + 차입 + 고정, 결정론 정렬."""
    name = project["name"]
    vcx_dir = os.path.dirname(os.path.join(REPO, project["vcxproj"]))
    items = []
    missing = []
    for scan_rel in project["scan"]:
        base = os.path.join(REPO, scan_rel)
        if not os.path.isdir(base):
            missing.append("SCAN ROOT MISSING: " + scan_rel)
            continue
        for dp, dns, fns in os.walk(base):
            dns[:] = [d for d in dns if d.lower() not in SCAN_SKIP_DIRS]
            for fn in fns:
                t = tag_for(fn)
                if t is None:
                    continue
                rel = os.path.relpath(os.path.join(dp, fn), vcx_dir)
                items.append((t, rel))
    for pat in BORROWS.get(name, []):
        hits = sorted(globmod.glob(os.path.join(REPO, pat)))
        # lua 단독 실행 진입점(main 보유)은 라이브러리 빌드에서 의도적 미등록
        hits = [h for h in hits if os.path.basename(h).lower() not in ("lua.c", "luac.c")]
        if not hits:
            missing.append("BORROW TARGET MISSING: " + pat)
            continue
        for h in hits:
            t = tag_for(h)
            if t is None:
                missing.append("BORROW EXT UNSUPPORTED: " + pat)
                continue
            items.append((t, os.path.relpath(h, vcx_dir)))
    items.extend(EXTRA_ITEMS.get(name, []))
    items = sorted(set(items), key=lambda x: (x[0], x[1].lower()))
    return items, missing


def emit_groups(project, items):
    name = project["name"]
    rules = METADATA_RULES.get(name, [])
    import fnmatch
    lines = []
    for tag in ("ClCompile", "ClInclude", "None"):
        tagged = [i for t, i in items if t == tag]
        if not tagged:
            continue
        lines.append("  <ItemGroup>")
        for inc in tagged:
            meta = None
            for pat, mlines in rules:
                if fnmatch.fnmatch(inc.lower(), pat.lower()):
                    meta = mlines
                    break
            if meta:
                lines.append("    <%s Include=%s>" % (tag, quoteattr(inc)))
                lines.extend(meta)
                lines.append("    </%s>" % tag)
            else:
                lines.append("    <%s Include=%s />" % (tag, quoteattr(inc)))
        lines.append("  </ItemGroup>")
    return "\r\n".join(lines)


def splice(text, generated_block):
    """소스 아이템을 포함한 ItemGroup 블록들을 제거하고 첫 위치에 생성 블록 삽입.
    ProjectConfigurations/ProjectReference 그룹은 보존."""
    out = []
    pos = 0
    first_slot = None
    while True:
        s = text.find("<ItemGroup", pos)
        if s < 0:
            out.append(text[pos:])
            break
        e = text.find("</ItemGroup>", s)
        if e < 0:
            out.append(text[pos:])
            break
        e += len("</ItemGroup>")
        block = text[s:e]
        is_source = ("<ClCompile " in block or "<ClInclude " in block or
                     ("<None " in block and "ProjectConfiguration" not in block))
        # 블록 앞 공백/개행 포함 범위 계산
        line_start = text.rfind("\n", 0, s) + 1
        prefix = text[pos:line_start]
        if is_source:
            out.append(prefix)
            if first_slot is None:
                first_slot = len(out)
                out.append(None)  # placeholder
            # 블록과 뒤따르는 개행 제거
            e2 = e
            while e2 < len(text) and text[e2] in "\r\n":
                e2 += 1
            pos = e2
        else:
            out.append(text[pos:e])
            pos = e
    if first_slot is None:
        raise RuntimeError("source ItemGroup not found")
    out[first_slot] = generated_block + "\r\n"
    return "".join(out)


def parse_semantic(vcx_text):
    """별도 파서 경로: (tag, include) -> [(자식이름, Condition, 텍스트)] (빈 텍스트 구분 보존)."""
    root = ET.fromstring(vcx_text)
    model = {}
    for tag in ("ClCompile", "ClInclude", "None"):
        for el in root.iter("{%s}%s" % (NS, tag)):
            inc = el.get("Include")
            if not inc:
                continue
            kids = [(ch.tag.split("}")[1], ch.get("Condition"), (ch.text if ch.text is not None else ""))
                    for ch in el]
            kids = [(n, c, t.strip()) for n, c, t in kids]
            model[(tag, inc.lower())] = kids
    return model


def load(vcx_abs):
    with open(vcx_abs, "rb") as f:
        raw = f.read()
    text = raw.decode("utf-8-sig")
    # EOL 정규화 (sync_vcxproj_filters와 동일 정책) - LF 체크아웃에서 거짓 게이트 실패 방지
    text = text.replace("\r\n", "\n").replace("\n", "\r\n")
    return raw, text, raw.startswith(b"\xef\xbb\xbf")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--verify-roundtrip", action="store_true")
    args = ap.parse_args()

    failures = 0
    for project in syncmod.PROJECTS:
        vcx_abs = os.path.join(REPO, project["vcxproj"])
        raw, text, bom = load(vcx_abs)
        items, missing = collect_items(project)
        for m in missing:
            print("[%s] %s" % (project["name"], m))
            failures += 1
        new_text = splice(text, emit_groups(project, items))

        if args.verify_roundtrip:
            a, b = parse_semantic(text), parse_semantic(new_text)
            added = sorted(set(b) - set(a))
            removed = sorted(set(a) - set(b))
            meta_diff = sorted(k for k in set(a) & set(b) if a[k] != b[k])
            status = "OK" if not (added or removed or meta_diff) else "DIFF"
            print("[%s] roundtrip %s: +%d -%d meta%d" % (project["name"], status,
                                                         len(added), len(removed), len(meta_diff)))
            for k in added[:10]:
                print("   +", k)
            for k in removed[:10]:
                print("   -", k)
            for k in meta_diff[:10]:
                print("   ~", k, a[k], "->", b[k])
            if status == "DIFF":
                failures += 1
            continue

        if new_text != text:
            if args.check:
                print("[%s] VCXPROJ OUT OF SYNC with disk scan" % project["name"])
                failures += 1
            else:
                out = new_text.encode("utf-8")
                if bom:
                    out = b"\xef\xbb\xbf" + out
                with open(vcx_abs, "wb") as f:
                    f.write(out)
                print("[%s] vcxproj regenerated" % project["name"])
        else:
            print("[%s] vcxproj up to date" % project["name"])

    if not args.verify_roundtrip:
        failures += syncmod.run(args.check)
    if failures:
        print("FAILED: %d issue(s)" % failures)
        sys.exit(1)
    print("OK")


if __name__ == "__main__":
    main()
