# 2026-07-25 물리 폴더 ↔ filters ↔ CMake 미러 통일 계획서 (rev.2 — 비평 반영)

```text
Session - 필터·CMake source_group을 물리 트리의 결정론적 투영(생성물)으로 통일하고 PreBuildEvent 게이트로 드리프트 재발을 차단
좌표: 신규 좌표 후보 · 축: C8 검증이 병목 (+C1 기준계)
관련: .md/plan/2026-07-25_FOLDER_FILTERS_CMAKE_AUDIT.md (전수 감사 원장 — 수치는 2026-07-25 dirty tree 기준, Phase 0에서 재실측)
```

## 1. 결정 기록

```text
① 문제·제약: 같은 소스 트리에 수작업 뷰 4개(vcxproj.filters 7개·CMake regex 지도 90블록·WorkspaceMap·sln 솔루션 폴더).
   실측: 필터↔물리 미러 불일치 Client 338/338·Server 70/70·GameSim 241/241·Engine 316/323,
   CMake 지도는 "sync 유지" 주석에도 filters와 상호 드리프트(Cube 02↔01, JobSystem 10↔03 등 6계열), ReplayClientSmoke는 filters 부재.
   2026-07-15 수동 전수 동기화 후 10일 만에 재드리프트 — 재발 2회째. 병행 세션이 지금도 vcxproj/filters 7개를 수정 중(드리프트 현재진행 실증).
② 순진한 해법의 실패: (a) 손 동기화 재수행 — 07-15에 이미 1회, 기계 강제가 없어 재발 실측. (b) 역방향(물리 폴더를 큐레이션 필터에 맞춰 이동)
   — 수백 파일 move + include 경로 churn으로 회귀 위험만 크고 얻는 건 없음.
③ 메커니즘: 물리 트리를 유일 진실로 선언. .filters는 도구(sync_vcxproj_filters.py)가 vcxproj 등록 항목에서 결정론적으로 재생성,
   CMake는 수작업 지도를 source_group(TREE)로 교체, --check를 GameSim PreBuildEvent에 배선(Check-SharedBoundary.ps1 선례 패턴). 상세는 §2 코드.
④ 대조: UE는 GenerateProjectFiles/UBT가 .filters를 디스크 미러로 전량 생성(수작업 편집 대상이 아님), CMake 표준도 source_group(TREE).
   현 NN. 큐레이션 드리프트는 "생성 단계 부재"에서 온 구조적 결과. Winters 고유 번호 체계는 sln 솔루션 폴더(00. Docs~08. Tools) 레벨에 유지.
⑤ 대가: 파일 단위 의미 큐레이션 상실 — Private\X.cpp와 Public\X.h가 한 필터에 묶이던 쌍 묶음, NN. 학습 순서 내비게이션이 필터에서 사라짐.
   물리 폴더가 곧 뷰가 되므로 폴더 설계가 큐레이션 책임을 진다. VS에서 파일 추가 시 VS가 쓴 filters는 게이트에 걸린다 — sync 도구 재실행이 새 습관 비용.
   GameSim 빌드가 python 실행 가능 환경을 전제하게 된다(레포 python 도구 관례상 기존 전제와 동일).
   틀리게 되는 때: VS 탐색이 번호 큐레이션에 실사용 의존하고 있었고 Alt+O(헤더/소스 토글)로 대체가 안 될 때.
```

## 2. 반영해야 하는 코드

### Phase 구분과 순서

```text
Phase 0 (선행 조건): 병행 세션의 vcxproj/filters 수정 7개 파일이 커밋될 때까지 대기 -> git status에서 *.vcxproj·*.vcxproj.filters 클린 확인
        -> 감사 스크립트 재실행으로 수치 갱신 + §2-1~2-3 등록 구멍 4건 잔존 재확인(병행 세션이 먼저 등록했을 수 있음)
        -> git status의 ?? 목록과 vcxproj 등록 항목 대조로 "등록됐지만 untracked"인 파일 0건 확인(현재 실측 3건: 병행 세션의
           PracticeMinionAttackDamagePolicy.h·TeamPingDef.h·MinionSoftSeparationPolicy.h. AIDebugEvidenceDecoder.h는 아직 미등록 -
           §2-2에서 등록 예정이며 git add는 Phase A 담당) 후에만 Phase A 진입.
Phase A: §2-1~2-3 등록 구멍 수복 + git add(§2-2의 헤더는 현재 untracked) -> 검증: 4구성 빌드 그린
Phase B: §2-4 도구 신설 + 8개 filters 재생성 + §2-8 게이트 배선 -> 검증: --check 0건·멱등성·git diff가 baseline 대비 .filters와 §2 명시분만
Phase C: §2-5 CMake 교체 -> 검증: cmake --preset vs2022 재구성 후 WintersEngine.vcxproj.filters "실측" (WorkspaceMap 상호작용, 아래 §2-5 주의)
Phase D: §2-6·§2-7 규칙/문서 갱신 (gotchas 2건 + compass + 면접 문서 1건)
Phase E (전건 CONFIRM 보류, 별도 커밋): 물리 정리 후보 - §3 확인 필요 목록 참조
```

### 2-1. C:/Users/user/Desktop/Winters/Engine/Include/Engine.vcxproj

등록 구멍 수복 (RenderFrameStats.h는 DX11/Renderer 10+ 파일이 include하는 실사용 헤더).

기존 코드:

```xml
    <ClInclude Include="..\Public\Core\Profiler\ProfilerTypes.h" />
```

아래에 추가:

```xml
    <ClInclude Include="..\Private\Core\Profiler\RenderFrameStats.h" />
```

### 2-2. C:/Users/user/Desktop/Winters/Client/Include/Client.vcxproj

등록 구멍 수복 (AIDebugEvidenceDecoder.h는 등록된 SnapshotApplier.cpp·SimLab이 include). **이 헤더는 현재 git untracked — 등록 커밋에 `git add Client/Public/Network/Client/AIDebugEvidenceDecoder.h`를 반드시 동반**(클린 체크아웃 컴파일 실패 + --check STALE 방지, gotcha 2026-07-17 untracked 해저드 패턴). Phase 0에서 병행 세션의 신규 등록-미추적 파일도 같은 검사를 전수 수행.

기존 코드:

```xml
    <ClInclude Include="..\Public\Network\Client\SnapshotApplier.h" />
```

아래에 추가:

```xml
    <ClInclude Include="..\Public\Network\Client\AIDebugEvidenceDecoder.h" />
```

### 2-3. C:/Users/user/Desktop/Winters/Shared/GameSim/Include/GameSim.vcxproj

등록 구멍 수복 2건.

기존 코드:

```xml
    <ClInclude Include="..\Definitions\ItemDef.h" />
```

아래에 추가:

```xml
    <ClInclude Include="..\Definitions\RuneGameplayDef.h" />
```

기존 코드:

```xml
    <ClInclude Include="..\Generated\ChampionGameData.generated.h" />
```

아래에 추가:

```xml
    <ClInclude Include="..\Generated\ChampionAIPolicyData.generated.inl" />
```

### 2-4. C:/Users/user/Desktop/Winters/Tools/BuildSystem/sync_vcxproj_filters.py (새 파일)

```python
# -*- coding: utf-8 -*-
"""sync_vcxproj_filters.py - .vcxproj.filters를 물리 트리 미러로 재생성/검증한다.

정책 (2026-07-25 계획서):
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
        # WintersAssetConverter가 소유·컴파일하는 엔트리 포인트
        "allow_unregistered": [r"Engine\Private\Tools\AssetConverter\main.cpp"],
    },
    {
        "name": "Client",
        "vcxproj": r"Client\Include\Client.vcxproj",
        "root": r"Client",
        "scan": [r"Client\Private", r"Client\Public"],
        # 죽은 코드 후보 - 처분(삭제/리네임 후 등록) 확정 시 이 목록에서 제거할 것.
        # Backend\SnapshotApplier.cpp는 단순 등록 금지: Client\Public\Network\{Client,Backend}\SnapshotApplier.h가
        # 서로 다른 전역 class CSnapshotApplier를 정의하므로 등록 시 ODR 위반이다.
        "allow_unregistered": [
            r"Client\Private\Network\Backend\SnapshotApplier.cpp",
            r"Client\Private\Scene\Scene_GameSelect.cpp",
        ],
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
```

### 2-5. C:/Users/user/Desktop/Winters/cmake/WintersEngine.cmake

수작업 regex source_group 지도 전체를 물리 미러로 교체.

삭제: `set(WINTERS_ENGINE_SOURCE_GROUP_FILES` 줄부터 `WintersEngineSourceGroup("11. Scripting\\00. Lua VM"` 호출 블록의 닫는 `)` 까지 전부 삭제 (약 124~542줄, `# Keep this domain map in sync ...` 주석 포함). `if(WINTERS_ENABLE_ENGINE_POST_BUILD_DEPLOY)` 블록은 남긴다.

삭제 자리에 추가:

```cmake
# 물리 트리 미러 - .vcxproj.filters와 동일 규칙 (Tools/BuildSystem/sync_vcxproj_filters.py 참조)
source_group(TREE "${WINTERS_ENGINE_DIR}" FILES
    ${WINTERS_IMGUI_SOURCES}
    ${WINTERS_LUA_SOURCES}
    ${WINTERS_ENGINE_PRIVATE_SOURCES}
    ${WINTERS_ENGINE_HEADERS}
)
```

주의 (비평 실측 상충 — configure 실측으로만 판정): `cmake/WintersWorkspaceMap.cmake`가 같은 디렉터리 스코프에서 나중에 include되어 동일 Engine 파일들에 `PREFIX "30. Engine"` TREE 그룹을 재선언한다. 비평자 A는 "앞선 비-PREFIX 명시 그룹이 이긴다"를 cmake 4.3.1 최소 재현으로, 비평자 B는 "마지막 선언이 이긴다"를 문헌으로 주장 — Phase C 게이트는 예측 단정 대신 configure 후 `out\build\vs2022\WintersEngine.vcxproj.filters`와 `WintersWorkspaceMap.vcxproj.filters` 양쪽을 실측한다. WorkspaceMap의 Engine 블록 정리(수동 예외 2파일 포함)는 실측 결과에 따라 Phase E CONFIRM 항목으로 처리.

### 2-6. C:/Users/user/Desktop/Winters/Shared/GameSim/Include/GameSim.vcxproj (게이트 배선)

Debug·Release 두 PreBuildEvent 모두 동일 수정 (Check-SharedBoundary.ps1 선례 패턴).

기존 코드 (Debug, Release 각 1회 출현 — 두 곳 모두):

```xml
    <PreBuildEvent>
      <Command>call $(MSBuildThisFileDirectory)..\..\..\UpdateLib.bat
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$(MSBuildThisFileDirectory)..\..\..\Tools\Harness\Check-SharedBoundary.ps1"</Command>
    </PreBuildEvent>
```

아래로 교체 (**주의: PreBuildEvent 멀티라인은 마지막 명령의 errorlevel만 빌드를 실패시킨다** — 에러 전파 줄 없이 python을 뒤에 붙이면 기존 Check-SharedBoundary 게이트가 무음으로 죽는다. UpdateLib.bat 실패가 게이트되지 않는 것은 기존 동작 그대로 보존. 전파 줄은 반드시 독립된 한 줄로 유지 — `&`/`&&`로 합치면 %errorlevel%이 파스 타임에 확장되어 가드가 무력화된다):

```xml
    <PreBuildEvent>
      <Command>call $(MSBuildThisFileDirectory)..\..\..\UpdateLib.bat
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$(MSBuildThisFileDirectory)..\..\..\Tools\Harness\Check-SharedBoundary.ps1"
if %errorlevel% neq 0 exit /b %errorlevel%
python "$(MSBuildThisFileDirectory)..\..\..\Tools\BuildSystem\sync_vcxproj_filters.py" --check</Command>
    </PreBuildEvent>
```

### 2-7. C:/Users/user/Desktop/Winters/.claude/gotchas.md

신규 규칙 박제.

기존 코드:

```text
Format: `YYYY-MM-DD - [Area] mistake -> prevention rule/check`.
```

아래에 추가:

```text

- 2026-07-25 - [Filters/CMake 뷰 드리프트] 수작업 필터 큐레이션과 CMake regex source_group 지도는 "동기 유지" 주석이 있어도 반드시 드리프트한다(07-15 수동 전수 동기화 후 10일 만에 재발 실측; 같은 트리에 수작업 뷰 4개) -> .vcxproj.filters는 Tools/BuildSystem/sync_vcxproj_filters.py로만 재생성하고 수동 편집하지 않으며(게이트=GameSim PreBuildEvent --check), CMake source_group은 TREE 미러만 사용하고 파일 단위 수작업 그룹 지도를 재도입하지 않는다. (2026-07-15 "필터는 NN.큐레이션" 결정을 본 계획으로 대체)
```

모순 항목 갱신 — 기존 코드:

```text
- 2026-05-28 - [Build ownership] CMake `WintersWorkspaceMap` is a browsing/source-group map, not the legacy Server/Client/Engine build source -> when adding compiled files to legacy targets, update the owning `.vcxproj` and `.vcxproj.filters`; touch CMake only for CMake-owned targets or workspace map/source-group behavior.
```

아래로 교체:

```text
- 2026-05-28 - [Build ownership] CMake `WintersWorkspaceMap` is a browsing/source-group map, not the legacy Server/Client/Engine build source -> when adding compiled files to legacy targets, update the owning `.vcxproj` and regenerate `.vcxproj.filters` via `Tools/BuildSystem/sync_vcxproj_filters.py`; touch CMake only for CMake-owned targets or workspace map/source-group behavior.
```

### 2-8. Phase D 문서 갱신 대상 (본문은 구현 시 작성)

- `.md/architecture/WINTERS_CODEBASE_COMPASS.md`: "필터/소스그룹 = 생성물, 물리 트리가 진실" 규칙 1절 추가.
- `.md/이력서/면접/16_COLLAB_TOOLING_BUILD.md`: `WintersEngineSourceGroup` regex 지도 서술(:62·:146)이 §2-5로 스테일 — 동결본 여부 확인 후 갱신 또는 사후 손실 로그 라우팅 (Goal Operating Lens의 동결 판정 준수).

## 3. 검증 — 예측을 먼저 쓴다

```text
예측:
- .filters는 MSBuild 컴파일 입력이 아니다 -> Phase B 이후 7 sln 프로젝트(Debug·Release) 빌드 산출물 불변, SimLab 골든 해시 불변.
  헤더/inl 등록 4건(Phase A)도 ClCompile 집합을 바꾸지 않으므로 오브젝트 파일 불변.
- sync 도구 멱등성: 2회째 실행 "filters up to date" 8/8, --check 0건.
- git diff 관측(Phase 0 baseline 대비): *.vcxproj는 ClInclude 4줄 + GameSim PreBuildEvent 2곳, *.vcxproj.filters는 전면 재생성, 그 외 소스 무변경.
- CMake: 재구성 후 WintersEngine 타깃 필터 트리 실측 - 비평 상충으로 예측 단정하지 않음(§2-5 주의). 기존 00.~11. regex 그룹은 소멸.
- 게이트 발화 확인 2종(둘 다 필수): ⓐ filters 고의 손상 -> GameSim 빌드 실패, ⓑ Shared 경계 고의 위반 + filters 클린 -> 빌드가 여전히 실패
  (ⓑ가 §2-6 에러 전파 줄의 회귀 게이트다).
- IDE 증분 빌드는 fast up-to-date check로 GameSim PreBuild 자체를 건너뛸 수 있다 -> 게이트 커버리지는 커맨드라인 전체 빌드 기준
  (Check-SharedBoundary 선례와 동일한 상속 속성).
- 깨뜨릴 수 있는 것과 게이트:
  · VS가 열린 채 filters 덮어쓰기 -> 리로드 충돌: 적용 전 devenv 종료 (수동 절차)
  · 병행 세션 vcxproj 충돌 -> Phase 0 선행 조건이 게이트 (2026-07-25 현재 병행 세션이 7개 파일 수정 중 - 커밋 대기 필수)
  · 신규 filters XML 오류는 sln 빌드로 못 잡는다(빌드 입력이 아님) -> VS 로드 1회 + --check 파서 왕복이 게이트
  · python 부재 환경에서 GameSim 빌드 실패 -> 레포 python 도구 관례상 수용, gotchas에 명시
  · 스키마 codegen 병렬 이슈는 이 변경과 무관하나 검증 빌드는 관례대로 /m:1 (gotcha 2026-07-16)
  · 필터 GUID 변경으로 인한 VS 동작 차이 -> 게이트 없음(필터 GUID는 표시 전용, 회귀 관측 수단 없음 - 그게 발견이다)

검증 명령 (VS Developer PowerShell 전제 - 레포 스크립트는 vswhere 해석을 쓰므로 bare msbuild는 개발자 셸에서만):
- python Tools/BuildSystem/sync_vcxproj_filters.py --check
- msbuild Winters.sln /m:1 /p:Configuration=Debug /p:Platform=x64
- msbuild Winters.sln /m:1 /p:Configuration=Release /p:Platform=x64
- msbuild Tools\Harness\ReplayClientSmoke.vcxproj /m:1 /p:Configuration=Debug /p:Platform=x64   (sln 밖 프로젝트 - sln 게이트가 못 봄)
- cmake --preset vs2022  (CMakePresets.json 실측: vs2022 존재 확정)

미검증:
- SimLab 골든 실행의 정확한 커맨드 라인(관례 스크립트 미발견) - 실행 주체·인자 확인 후 수행
- EldenRingClient/EldenRingEditor/LoLEditor CMake 타깃의 소스 목록 수동 중복(파일 추가 시 CMakeLists 갱신 필요) 자동화는 본 계획 범위 밖
  (EldenRingClient는 sln vcxproj와 CMake 타깃 이중 정의 - --check는 vcxproj 쪽만 커버)

확인 필요:
- 방향 A안(필터->물리 미러) 최종 확정 - ⑤ 대가(NN. 큐레이션 상실)를 사용자가 수용하는지 (B안=물리 이동은 ②-(b) 사유로 기각 기록)
- 죽은 코드 후보 처분(비대칭): Client\Private\Network\Backend\SnapshotApplier.cpp는 "삭제" 또는 "리네임/네임스페이스 후 등록"만 유효
  - 단순 등록은 Client\Public\Network\{Client,Backend}\SnapshotApplier.h의 상이한 전역 class CSnapshotApplier 정의로 ODR 위반.
  Scene_GameSelect.cpp는 삭제 vs 등록 양쪽 유효.
- Client\Bin\Resource\Texture\UI\DELETE\ 소스 4파일 삭제 여부 / Client\Bin\Shader\PostProcess.fx는 런타임 로드 셰이더로 추정되어
  정책 예외(Bin 스캔 제외)로 기록 - 의도 확인
- 빈 폴더 삭제: Shared\GameSim\Registries\{ChampionGameData,ChampionStats,SkillScaling}, Tools\WintersAssetConverter\Tools
- Engine\Private\Tools\AssetConverter\main.cpp -> Tools\WintersAssetConverter\Private\ 물리 이동 여부
  (이동 시 WintersAssetConverter.vcxproj 경로 + WintersEngine.cmake list(FILTER ...) 제거 + include 경로 검사 필요)
- Client\Private\GamePlay\System(3파일) vs Systems 통일 여부 (include 경로 수정 동반)
- WorkspaceMap 처분: 이미 TREE 미러라 존치하되, Engine 블록 중복·수동 예외 2파일(Timer_Manager.cpp·JobCounter.h) 정리는 §2-5 실측 후 결정
- sln 솔루션 아이템 큐레이션(04. Shared 하위 제3 트리, 05. Services, 06. Data)은 본 계획 자동화 범위 제외 - 존치 확인
- _Imported\ 프리픽스 네이밍 확정 (대안: Shared\... 그대로 노출)
- 16_COLLAB_TOOLING_BUILD.md 동결본 여부 (동결이면 사후 손실 로그로 라우팅)
- 새 파일(sync 도구)의 빌드 프로젝트 포함 불필요 판단 확인 (python 스크립트 - vcxproj 등록 대상 아님)
```

## 서브 에이전트 비평

- 비평 주체: 독립 서브 에이전트 4명 (read-only, 렌즈 = 도구 정확성 / 현업·빌드 관례 / 회귀 위험 / 단순성·형식), 2026-07-25 1차 패널.
- 결과: P0 0건 · P1 7건(중복 제거 5계열) · P2 15건.

P1 처분 (전건 수용):

| # | 지적 (렌즈) | 처분 | 계획 변경 |
|---|---|---|---|
| 1 | --check 게이트 미배선 — 선언만 있고 자동 호출 없음, 07-15 실패 모드 재현 (도구·단순성 2건 중복) | 수용 | §2-6 신설: GameSim PreBuildEvent에 Check-SharedBoundary.ps1 선례 패턴으로 배선, ⑤에 python 전제·습관 비용 추가 |
| 2 | "무수정 실측" 전제 거짓 — 병행 세션이 vcxproj/filters 7개 수정 중, 감사 원장 스테일 (관례·회귀 2건 중복) | 수용 | Phase 0 신설(커밋 대기→재감사→구멍 4건 잔존 재확인), git-diff 게이트를 baseline 대비로 재정의, ① 문구 갱신 |
| 3 | AIDebugEvidenceDecoder.h가 untracked — 등록 커밋 시 클린 체크아웃 파괴 + 자기 게이트 STALE (관례) | 수용 | §2-2에 git add 필수 명기 + Phase 0에 미추적-등록 파일 전수 검사 |
| 4 | Phase C 게이트 예측 오류 가능 — WorkspaceMap PREFIX 그룹과의 우선순위 (회귀; 단 도구 비평자의 최소 재현과 판정 상충) | 수용(수정) | §2-5 주의 신설: 예측 단정 제거, configure 후 양쪽 filters 실측으로 판정. WorkspaceMap 정리는 Phase E CONFIRM |
| 5 | Backend SnapshotApplier.cpp "등록" 선택지는 ODR 위반 경로 — 전역 CSnapshotApplier 이중 정의 (회귀) | 수용 | 확인 필요 항목을 비대칭 처분(삭제/리네임만 유효)으로 재작성 + 도구 allow 목록 주석에 명기 |

P2 처분 (15건 중 13건 수용, 2건 보류):

- 수용: XML escaping(quoteattr/escape), Windows 전용 가드, scan 루트 부재 fail-loud, SCAN_SKIP_DIRS 소문자 비교+문서화, ITEM_TAGS 실측 3종 축소, --project 플래그 제거(무일치 무음 통과 문제 동시 소멸), gotchas 2026-05-28 모순 항목 갱신(§2-7), PostProcess.fx 처분 기록(확인 필요), WorkspaceMap 처분 명시(확인 필요), sln 빌드 프로젝트 7개 정정+ReplayClientSmoke 개별 빌드 명령 추가(§3·감사 원장), msbuild 개발자 셸 전제 명기(§3), EldenRingClient 미검증 문구 정정(§3), 면접 문서 16_COLLAB_TOOLING_BUILD.md Phase D 편입(§2-8).
- 보류: WorkspaceMap Engine 블록 삭제(§2-5 실측 후 Phase E에서 판정 — P2이므로 구현 착수 비차단), 형식 이탈 중 "위에 추가" 표기(§2-7을 "Format 줄 아래에 추가"로 재작성해 해소 — 잔여 없음, 실질 수용).

재비평 (§0 통과선 "P0/P1 잔존 0"):

2차 델타 비평 (독립 서브 에이전트 1명, rev.2 처분·신설분 한정): 신규 P1 1건 + P2 3건.

| # | 지적 | 처분 | 계획 변경 |
|---|---|---|---|
| 6 | NEW P1: §2-6 python 줄 추가가 Check-SharedBoundary.ps1 실패를 마스킹 — PreBuildEvent는 마지막 명령 errorlevel만 게이트하므로 기존 Shared 경계 강제가 무음 사망 | 수용 | §2-6에 `if %errorlevel% neq 0 exit /b %errorlevel%` 전파 줄 삽입(UpdateLib.bat 마스킹은 기존 동작 보존), §3에 게이트 발화 2종 테스트(ⓐ filters 손상 ⓑ 경계 위반+filters 클린) 추가 |
| 7 | P2: IDE fast up-to-date check가 GameSim PreBuild 자체를 건너뛸 수 있음 — §3 예측이 IDE 증분 빌드 커버리지 과대 서술 | 수용 | §3에 커버리지 한계 1줄 명시(커맨드라인 전체 빌드 기준, Check-SharedBoundary 선례와 동일 상속 속성) |
| 8 | P2: SRC_EXT↔ITEM_TAGS 비대칭 — 미래 .natvis/.rc가 정식 태그로 등록돼도 UNREGISTERED로 오보고(fail-loud 방향은 옳으나 메시지가 오진 유도) | 수용 | §2-4 UNREGISTERED 메시지에 "or registered under a tag missing from ITEM_TAGS" 힌트 추가 |
| 9 | P2: §2-2가 위임한 등록-미추적 전수 검사가 Phase 0 목록에 누락 (현재 실측 4건: AIDebugEvidenceDecoder.h + 병행 세션 GameSim 헤더 3종) | 수용 | Phase 0 줄에 ?? 대조 검사·실측 4건 명시 |

3차 델타 비평 (독립 서브 에이전트 1명, #6~#9 수정분 한정): **P0/P1 잔존 0 — 통과** ("all four round-2 fixes correctly applied and technically sound; no new P0/P1"). 잔여 P2 2건 즉시 수용 반영: ① Phase 0 검사 대상을 실측 3건으로 정정(AIDebugEvidenceDecoder.h는 미등록 상태이므로 §2-2 등록 예정으로 재분류), ② §2-6에 전파 줄 독립 유지(& 결합 금지, %errorlevel% 파스 타임 확장) 주석 추가.

**게이트 판정: §0 통과선 "수용/보류 P0/P1 잔존 0" 충족 (2026-07-25, 3라운드·서브 에이전트 총 6명). 구현 착수 가능 — 단 Phase 0 선행 조건(병행 세션 커밋 대기)과 §3 확인 필요의 사용자 결정 항목이 먼저다.**
