Session - dirty worktree를 보존하며 공개 main에서 개인·파생 산출물을 분리하고 범용 포트폴리오 진입점을 만든다.
좌표: 신규 좌표 후보 · 축: C4 수명은 선언된다, C8 검증이 병목
관련: 2026-07-21_SMILEGATE_SUBMITTED_REPO_NOTION_PEARL_ABYSS_HANDOFF.md, 2026-07-21_REPO_CLEANUP_NOTION_PEARLABYSS_HANDOVER.md

# Winters Public Repository Cleanup Plan

## 1. 결정 기록

① 문제·제약: 공개 main은 3,227파일·290.29MiB이며 README가 없고, 개인 이력서 57파일·면접 자료 69파일(`.md/interview` 68 + 외부 guide 1)·derived 루트 파일이 노출된다. PLAN 작성 시점 worktree는 tracked 248개와 untracked 287개(기존 286개 + 이 PLAN 1개)가 dirty이며 물리 트리는 63.553GiB다.
② 순진한 해법의 실패: 현재 브랜치에서 일괄 이동·삭제하면 origin/main 전용 GIF 11개·개인정보 PDF 1개와 7개 main-only 커밋의 판정 기회를 잃고, 9개 dev-only 커밋 및 다른 세션 변경을 섞는다. history rewrite는 복구와 병행 클론 정합성을 깨므로 금지한다.
③ 메커니즘: 현재 dirty 트리는 외부 archive에 복사·SHA-256 검증만 하고, 공개 변경안은 origin/main 기반 격리 worktree에서 작성한다. 사용자가 승인한 tracked 제거와 cleanup branch 비강제 push만 수행하고 `main`은 별도 최종 승인 전 변경하지 않는다.
④ 대조: dirty 브랜치 직접 정리, main/dev 즉시 merge, filter-repo를 검토했으나 각각 사용자 변경 혼입, 7↔9 분기 충돌, 비가역 이력 변경 때문에 이번 slice에서 제외한다.
⑤ 대가: 현재 Git history에는 개인 문서와 47.88MiB replay가 남고, 63.553GiB 로컬 생성물도 세션 종료 확인 전 유지된다. 별도 승인 뒤 current-tree 제거를 해도 과거 commit 노출은 남는다.
세션 예산: 저장소 전수 분류·격리 변경안 70%, 독립 비평·보존/개인정보/링크 검증 설계 30%. 외부 Notion과 지원 자산은 별도 세션 소유이며 이 PLAN 범위에서 수정하지 않는다. Smilegate 채용 페이지·폼·제출 상태에는 접근하지 않는다.

사용자 확정(2026-07-21): 공개 README는 한국어를 본문 언어로 하고 기술 키워드만 영어로 표기한다. `.md/plan`, `.md/TODO`, 설계·연구 문서는 공개 current tree에 유지한다. `.md/이력서`, `.md/interview`와 그 밖의 이력서·면접·개인정보 자산은 외부 개인 archive로 분리한다. 완성본은 cleanup branch로 먼저 제시하고, `main` 반영은 별도 최종 승인 뒤에만 한다.

## 2. 반영해야 하는 파일

### 감사 기준선

| 기준 | 실측 |
|---|---:|
| 현재 브랜치 / HEAD | codex/2026-07-16-replay-backend-worktree / 2aa67b0908857813c4d4753a9e0fbd0c099f924a |
| 공개 main / HEAD | origin/main / 44f805cf25e6826aab5c84187b194a4ced082c4f |
| 공통 merge-base / 분기 | a7d6032325c94074bf08702c6f4ccf1cb62b8394 / main-only 7, dev-only 9 |
| 현재 status | tracked changed 248, untracked files 287(PLAN 작성 전 286 + 본 PLAN) |
| 디스크 / Git HEAD | 150,634파일·63.553GiB / 3,422파일·135.25MiB |
| 공개 main | Public, 3,227파일·290.29MiB, README 없음 |
| 공개 main 개인 연락처 | 텍스트: 구 이메일 5파일, 대체 이메일 3파일, 전화번호 1파일(.md/이력서 + .md/interview/resume.md). PDF: docs/portfolio_link_sheet.pdf에 구 이메일·전화번호 각 1건 |
| 현재 docs/media | 3파일·139.07MiB; 2파일은 main과 blob 동일, winters_replay.gif는 local newer candidate |
| 공개 main docs | GIF 11개·159.82MiB + 개인정보·5인 오표기 PDF 1개·73,151 bytes |

### 전체 분류

아래 표는 Git에 추적된 공개 main뿐 아니라 현재 물리 트리의 ignored/untracked 항목까지 포함한다. 현재 dirty worktree 항목은 감사·archive 복사 후보로만 분류하며 이 세션에서 이동·삭제하지 않는다. 공개 current-tree 제거안은 반드시 origin/main 기반 격리 worktree에만 적용한다.

| 분류 | 존재 scope | 경로·범위 | 근거 / 처리 |
|---|---|---|---|
| KEEP | 현재 물리 트리 | .git | Git metadata. archive·cleanup·recursive 작업 대상이 아님 |
| KEEP | origin/main + HEAD | AGENTS.md, CLAUDE.md, CLAUDE_Legacy.md, .gitignore, .toolkit, .vscode, CMakeLists.txt, CMakePresets.json, Winters.sln, UpdateLib.bat | build·agent 계약 원본 |
| KEEP | HEAD/current only | .dockerignore, .github, infra, LoLEditor, 현재 HEAD의 README.md | 현재 개발 브랜치 자산. byte-identical 보존하며 origin/main cleanup에 암묵적으로 가져오지 않음. cleanup README만 별도 새 파일로 작성 |
| KEEP | origin/main + HEAD | Client source, Data, Engine source/External/ThirdPartyLib, EngineSDK/inc, Server, Services, Shaders, Shared source, Tools source와 Tools/Bin/flatc.exe, cmake, winters-skills | Runtime/source/build 원본 |
| KEEP | origin/main + HEAD | EldenRingClient·EldenRingEditor tracked source | Compass의 멀티클라이언트 방향. 공개 정체성은 확인 필요지만 이번 cleanup에서 보존 |
| KEEP | current ignored | Client/Bin/Resource 129,376파일·24,861.26MiB | 정상 F5의 유일한 runtime resource 경로; 현 위치 유지 |
| KEEP | origin/main + HEAD | .md/계획서작성규칙.md, .md/architecture, 작은 tracked .md/build 보고서, .md/collab, .md/EldenRing, .md/guide, .md/plan, .md/process, .md/roadmap | AGENTS read order·architecture·검증 소비자가 있는 운영/제품 문서 |
| KEEP | origin/main + HEAD | Plan 39파일·0.50MiB | .md/collab, .md/TODO, .md/plan 및 clone report의 직접 링크가 다수 존재. 링크 이관 전 삭제 금지 |
| KEEP | origin/main | docs/media GIF 11개·159.82MiB | 공개 README 미디어. origin/main media tree `a57325f655a3b0101d5a5008e2ce2a82a23d4754`와 blob 동일 보존 |
| MOVE_EXTERNAL | origin/main + current dirty | .md/이력서(main 57 / current 80파일), .md/interview(main 68 / current 102파일), .md/engines 5파일, .md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md 1파일, output 7파일·0.58MiB | 지원·면접 자산. `.md/engines/00_INDEX.md`와 guide의 제목·목적이 기술면접 대비를 직접 명시하므로 이력서 폴더 밖 면접 자료에 포함한다. guide의 surviving inbound reference는 0건이다. current 사본을 외부 archive에 보존하고 surviving consumer 6곳 수정 후 공개 main 제거안 작성 |
| MOVE_EXTERNAL | origin/main | docs/portfolio_link_sheet.pdf 73,151 bytes | PDF 추출·렌더 확인 결과 이름, 010-9758-5388, tnestyle70@gmail.com, 5인 오표기 포함. 공개 유지·README 링크 금지 |
| ARCHIVE_PRIVATE | current ignored + origin/main tracked 일부 | Replay의 완성 .wrpl 67개·17,019.08MiB, AITrace/LocalMatchHistory, Profiles 38파일·822.73MiB, .md/build/evidence 157파일·1,325.68MiB | 재현 원본이지만 공개 current tree에 둘 필요 없는 대용량 증거 |
| ARCHIVE_PRIVATE | origin/main + current | _scratch_unpack_selected_archive.ps1, elden_runtime_capture.png, winters_elven_showcase_capture.png, limgrave_*.txt, profiler.json | 일회성 추출기와 derived 캡처·로그. 소비자 0건을 확인했고 source는 기존 내용 대신 새 파일을 생성 |
| DELETE_GENERATED | current ignored | Replay/*.publishing.*.tmp 3개·5,909.71MiB | 완료되지 않은 replay publish 임시 파일. producer 정지 확인 전 삭제 금지 |
| DELETE_GENERATED | current ignored | .vs 5,493.26MiB, out 952.34MiB, .builds, .codex/verify 307.80MiB, tmp 25.73MiB, BreakPoint, imgui.ini, Winters.slnLaunch.user | IDE/build/verification/temp/user-state 재생성물 |
| DELETE_GENERATED | current ignored | Client/Bin의 Resource 제외 build 2,528.52MiB, Engine/Bin 1,472.69MiB, Server/Bin 1,062.00MiB, Shared/GameSim/Bin 701.64MiB | build 재생성물 |
| DELETE_GENERATED | current ignored | Tools/Bin의 flatc.exe 제외 build, Tools/Intermediate, Tools/Harness/Bin, Tools/WintersAssetConverter/Tools, EngineSDK/bin·lib, EldenRingClient/Bin, EldenRingEditor/Bin, LoLEditor/Bin | build 재생성물. EngineSDK/bin·lib는 UpdateLib.bat 재생성 + 소비 target build 게이트가 있는 별도 세션에서만 삭제 |
| DELETE_GENERATED | current ignored/untracked | .md/build/f4-ranked-*, release-replay-capture, replay-ui-layout, server-release-verify*, root build_*.log, .codex_simlab_ai.log, final_state.bin, 향후 limgrave_showcase_failures.txt | 명령으로 재생성 가능한 빌드·검증 산출물 |
| KEEP | origin/main + HEAD | .md/TODO, .md/archive, .md/GameDesign, .md/research, .md/논문, .md/문서, refactoring.md, TODO.md | 사용자가 면접·이력서·개인정보 자산만 외부 분리하고 PLAN/TODO/설계·연구 문서는 유지한다고 확정 |
| CONFIRM_NEEDED | current ignored | .claude hooks/commands/settings와 .claude/worktrees 10,937파일·104.17MiB, .codex/debug, .agents 빈 디렉터리 | gotchas.md만 공개 계약에 추가. 다른 세션 worktree·local state는 절대 건드리지 않음 |
| CONFIRM_NEEDED | current ignored | Tools/External/vgmstream 16파일·15.21MB | 로컬 외부 decode 도구. source/build 필수성·라이선스 확인 전 유지하고 공개 cleanup에는 포함하지 않음 |
| CONFIRM_NEEDED | 금지된 외부 상태 변경 | history rewrite, force push, 공개 main merge/push | 사용자 별도 최종 승인 전 금지. cleanup branch tracked 제거·commit·비강제 push는 2026-07-21 사용자 승인 범위 |

### 2-0. 실행 전 preflight와 dirty byte baseline

아래 명령은 비평 게이트 통과와 사용자 명시 승인 뒤에만 실행한다. 2-0부터 §3 검증까지의 PowerShell 블록은 변수·함수를 공유하는 하나의 연속 PowerShell 프로세스에서 순서대로 실행한다. 중단되면 부분 archive/worktree를 덮어쓰거나 이어 쓰지 않고 새 날짜·새 PLAN으로 재감사한다. 단, archive payload와 success marker 생성 전 실패했고 생성된 worktree·branch·archive 파일을 정확한 base/경로/목록으로 검증해 모두 제거한 뒤 세 좌표가 부재함을 확인한 경우에는 원인·수정·실측을 PLAN에 기록하고, 수정 delta가 독립 read-only 비평에서 P0/P1 0을 다시 통과한 뒤에만 동일 PLAN으로 재시도할 수 있다. archive/cleanup 경로와 branch가 하나라도 이미 존재하면 재사용하지 않고 중단한다. origin/main 이름이 이후 이동해도 감사한 정확한 commit `44f805cf25e6826aab5c84187b194a4ced082c4f`에서만 worktree를 만든다.

~~~powershell
$repo = 'C:\Users\user\Desktop\Winters'
$archiveRoot = 'C:\Users\user\Desktop\이력서\archive\Winters_Engine_repo_extract\2026-07-21'
$cleanupRoot = 'C:\Users\user\Desktop\Winters_cleanup_2026-07-21'
$cleanupBranch = 'codex/2026-07-21-public-repository-cleanup'
$baseCommit = '44f805cf25e6826aab5c84187b194a4ced082c4f'
$agentOwned = @(
    '.md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_PLAN.md',
    '.md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_RESULT.md'
)

if (Test-Path -LiteralPath $archiveRoot) { throw "archive collision: $archiveRoot" }
if (Test-Path -LiteralPath $cleanupRoot) { throw "worktree collision: $cleanupRoot" }
git -C $repo show-ref --verify --quiet "refs/heads/$cleanupBranch"
if ($LASTEXITCODE -eq 0) { throw "branch collision: $cleanupBranch" }
git -C $repo cat-file -e "$baseCommit^{commit}"
if ($LASTEXITCODE -ne 0) { throw "audited base commit missing: $baseCommit" }

New-Item -ItemType Directory -Path (Join-Path $archiveRoot 'manifest') -Force | Out-Null

function Get-DirtySnapshot([string]$repoRoot, [string[]]$allowPaths) {
    $changed = @(
        git -c core.quotepath=false -C $repoRoot diff --name-only --diff-filter=ACMRTUXB
        git -c core.quotepath=false -C $repoRoot diff --cached --name-only --diff-filter=ACMRTUXB
        git -c core.quotepath=false -C $repoRoot ls-files --others --exclude-standard
    ) | Where-Object { $_ -and ($_ -notin $allowPaths) } | Sort-Object -Unique
    $deleted = @(
        git -c core.quotepath=false -C $repoRoot diff --name-only --diff-filter=D
        git -c core.quotepath=false -C $repoRoot diff --cached --name-only --diff-filter=D
    ) | Where-Object { $_ -and ($_ -notin $allowPaths) } | Sort-Object -Unique
    $paths = @($changed + $deleted) | Sort-Object -Unique

    @($paths | ForEach-Object {
        $rel = $_
        $full = [System.IO.Path]::GetFullPath((Join-Path $repoRoot $rel))
        if (-not $full.StartsWith(([System.IO.Path]::GetFullPath($repoRoot) + '\'), [System.StringComparison]::OrdinalIgnoreCase)) {
            throw "dirty path escaped repository: $rel"
        }
        if (Test-Path -LiteralPath $full -PathType Leaf) {
            $item = Get-Item -LiteralPath $full -Force
            [ordered]@{ path = $rel.Replace('\','/'); state = 'file'; bytes = [int64]$item.Length; sha256 = (Get-FileHash -LiteralPath $full -Algorithm SHA256).Hash.ToLowerInvariant() }
        } else {
            [ordered]@{ path = $rel.Replace('\','/'); state = 'deleted'; bytes = 0; sha256 = $null }
        }
    })
}

$dirtyBefore = Get-DirtySnapshot $repo $agentOwned
$dirtyBefore | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $archiveRoot 'manifest\dirty-before.json') -Encoding UTF8
$worktreeDiffBefore = (git -C $repo diff --binary -- . ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_PLAN.md' ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_RESULT.md' | git hash-object --stdin).Trim()
$indexDiffBefore = (git -C $repo diff --cached --binary -- . ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_PLAN.md' ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_RESULT.md' | git hash-object --stdin).Trim()
@{
    worktree_diff_sha1 = $worktreeDiffBefore
    index_diff_sha1 = $indexDiffBefore
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $archiveRoot 'manifest\dirty-diff-before.json') -Encoding UTF8

git -C $repo worktree add -b $cleanupBranch $cleanupRoot $baseCommit
if ($LASTEXITCODE -ne 0) { throw 'git worktree add failed' }
if ((git -C $cleanupRoot rev-parse HEAD).Trim() -ne $baseCommit) { throw 'cleanup HEAD mismatch' }
if ((git -C $cleanupRoot branch --show-current).Trim() -ne $cleanupBranch) { throw 'cleanup branch mismatch' }
$python = 'C:\Users\user\.cache\codex-runtimes\codex-primary-runtime\dependencies\python\python.exe'
$linkBaselineLines = @(& $python (Join-Path $cleanupRoot '.toolkit\compass-validator\validator.py') --root $cleanupRoot --json)
$linkBaselineExit = $LASTEXITCODE
if ($linkBaselineExit -notin @(0, 1)) { throw "link baseline validator execution failed: $linkBaselineExit" }
$linkBaselineText = $linkBaselineLines -join [Environment]::NewLine
$linkBaselineJson = $linkBaselineText | ConvertFrom-Json
if ($null -eq $linkBaselineJson.all_md_broken_links) { throw 'link baseline JSON missing all_md_broken_links' }
$linkBaselineText | Set-Content -LiteralPath (Join-Path $archiveRoot 'manifest\links-before.json') -Encoding UTF8
@{
    exit_code = $linkBaselineExit
    json_parsed = $true
    existing_broken_link_count = @($linkBaselineJson.all_md_broken_links).Count
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $archiveRoot 'manifest\validator-before-status.json') -Encoding UTF8
~~~

### 2-1. C:/Users/user/Desktop/이력서/archive/Winters_Engine_repo_extract/2026-07-21/

현재 worktree에서 아래를 파일 단위로 복사한다. 원본은 삭제하거나 이동하지 않는다.

~~~text
.md/이력서/
.md/interview/
.md/engines/
.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md
output/
Replay/*.wrpl
Replay/AITrace/
Replay/LocalMatchHistory.jsonl
Profiles/
.md/build/evidence/
elden_runtime_capture.png
winters_elven_showcase_capture.png
limgrave_lineup_log.txt
limgrave_showcase_log.txt
limgrave_showcase_err_after_map_piece.txt
limgrave_showcase_log_after_map_piece.txt
limgrave_spawn_failed_assets.txt
profiler.json
_scratch_unpack_selected_archive.ps1
docs/media/winters_replay.gif
~~~

격리 worktree에서 제거할 origin/main 145파일은 Git blob 56,230,275 bytes지만 Windows checkout의 CRLF 정규화 뒤 실제 archive source는 56,268,520 bytes다. 이 물리 파일을 `origin-main/<relative_path>`로 전부 보존한다. docs/media/winters_replay.gif는 origin/main blob f35585e...와 다른 local blob d967efb...이므로 current-dirty 그룹의 local-newer-candidate로 별도 보존한다. 현재 물리 실측 대상은 current-dirty 561파일·20,161,838,408 bytes + origin-main 145파일·56,268,520 bytes = 706파일·20,218,106,928 bytes(18.829GiB)다. 동시 세션 변경 또는 audited base 불일치로 수치가 달라지면 실행하지 않고 이 PLAN을 재감사한다.

복사는 아래 manifest-driven 명령으로만 수행한다. source-before → copy → source-after → destination의 경로·바이트·SHA-256이 모두 동일할 때만 성공 marker를 만든다. source가 복사 중 바뀌거나 destination 충돌/복사 실패가 있으면 marker 없이 중단하며 후속 제거를 금지한다. source manifest 총 바이트 + 10GiB보다 C: 여유 공간이 작으면 시작하지 않고, 완료 뒤에도 최소 10GiB headroom을 요구한다.

~~~powershell
$manifestDir = Join-Path $archiveRoot 'manifest'
$payloadRoot = Join-Path $archiveRoot 'payload'
function Get-RelativePathUnderRoot([string]$rootPath, [string]$childPath) {
    $rootPrefix = [System.IO.Path]::GetFullPath($rootPath).TrimEnd('\') + '\'
    $childFull = [System.IO.Path]::GetFullPath($childPath)
    if (-not $childFull.StartsWith($rootPrefix, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "relative-path input escaped root: $childFull"
    }
    $childFull.Substring($rootPrefix.Length).Replace('\','/')
}
$localDirs = @('.md/이력서', '.md/interview', '.md/engines', 'output', 'Replay/AITrace', 'Profiles', '.md/build/evidence')
$localExact = @(
    'Replay/LocalMatchHistory.jsonl',
    'elden_runtime_capture.png',
    'winters_elven_showcase_capture.png',
    'limgrave_lineup_log.txt',
    'limgrave_showcase_log.txt',
    'limgrave_showcase_err_after_map_piece.txt',
    'limgrave_showcase_log_after_map_piece.txt',
    'limgrave_spawn_failed_assets.txt',
    'profiler.json',
    '_scratch_unpack_selected_archive.ps1',
    'docs/media/winters_replay.gif',
    '.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md'
)

$inputs = [System.Collections.Generic.List[object]]::new()
foreach ($relDir in $localDirs) {
    $dir = Join-Path $repo $relDir
    if (Test-Path -LiteralPath $dir -PathType Container) {
        Get-ChildItem -LiteralPath $dir -Recurse -File -Force | ForEach-Object {
            $rel = Get-RelativePathUnderRoot $repo $_.FullName
            $inputs.Add([pscustomobject]@{ source_path = $_.FullName; source_group = 'current-dirty'; relative_path = $rel })
        }
    }
}
Get-ChildItem -LiteralPath (Join-Path $repo 'Replay') -File -Filter '*.wrpl' | ForEach-Object {
    $rel = Get-RelativePathUnderRoot $repo $_.FullName
    $inputs.Add([pscustomobject]@{ source_path = $_.FullName; source_group = 'current-dirty'; relative_path = $rel })
}
foreach ($rel in $localExact) {
    $full = Join-Path $repo $rel
    if (Test-Path -LiteralPath $full -PathType Leaf) {
        $inputs.Add([pscustomobject]@{ source_path = $full; source_group = 'current-dirty'; relative_path = $rel.Replace('\','/') })
    }
}
$publicRemovalSpec = @(
    '.md/이력서', '.md/interview', '.md/engines', 'Replay', 'Profiles',
    '.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md',
    'docs/portfolio_link_sheet.pdf', '_scratch_unpack_selected_archive.ps1',
    'elden_runtime_capture.png', 'winters_elven_showcase_capture.png',
    'limgrave_lineup_log.txt', 'limgrave_showcase_log.txt',
    'limgrave_showcase_err_after_map_piece.txt', 'limgrave_showcase_log_after_map_piece.txt',
    'limgrave_spawn_failed_assets.txt', 'profiler.json'
)
$publicFiles = @(git -c core.quotepath=false -C $cleanupRoot ls-files -- $publicRemovalSpec)
if ($publicFiles.Count -ne 145) { throw "origin/main removal inventory drift: $($publicFiles.Count), expected 145" }
foreach ($rel in $publicFiles) {
    $full = Join-Path $cleanupRoot $rel
    if (-not (Test-Path -LiteralPath $full -PathType Leaf)) { throw "origin/main archive source missing: $rel" }
    $inputs.Add([pscustomobject]@{ source_path = $full; source_group = 'origin-main'; relative_path = $rel.Replace('\','/') })
}
$inputs = @($inputs | Sort-Object source_group, relative_path -Unique)
foreach ($input in $inputs) {
    $sourceFull = [System.IO.Path]::GetFullPath($input.source_path)
    $expectedRoot = if ($input.source_group -eq 'current-dirty') { $repo } else { $cleanupRoot }
    $expectedPrefix = [System.IO.Path]::GetFullPath($expectedRoot) + '\'
    if (-not $sourceFull.StartsWith($expectedPrefix, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "archive source escaped expected root: $sourceFull"
    }
}

function Get-ArchiveManifest([object[]]$inputRows) {
    @($inputRows | ForEach-Object {
        $item = Get-Item -LiteralPath $_.source_path -Force
        [pscustomobject][ordered]@{
            source_group = $_.source_group
            relative_path = $_.relative_path
            bytes = [int64]$item.Length
            sha256 = (Get-FileHash -LiteralPath $item.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
        }
    })
}

$sourceBefore = Get-ArchiveManifest $inputs
$archiveBytes = [int64](($sourceBefore | Measure-Object bytes -Sum).Sum)
if ($sourceBefore.Count -ne 706 -or $archiveBytes -ne 20218106928) {
    throw "archive inventory drift: $($sourceBefore.Count) files / $archiveBytes bytes; re-audit PLAN"
}
$freeBefore = [int64](Get-PSDrive -Name C).Free
if ($freeBefore -lt ($archiveBytes + 10GB)) { throw "insufficient free space: $freeBefore for $archiveBytes + 10GiB" }
$sourceBefore | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $manifestDir 'source-before.json') -Encoding UTF8

foreach ($input in $inputs) {
    $dest = [System.IO.Path]::GetFullPath((Join-Path $payloadRoot (Join-Path $input.source_group $input.relative_path)))
    $payloadFull = [System.IO.Path]::GetFullPath($payloadRoot) + '\'
    if (-not $dest.StartsWith($payloadFull, [System.StringComparison]::OrdinalIgnoreCase)) { throw "archive path escaped payload: $dest" }
    if (Test-Path -LiteralPath $dest) { throw "archive destination collision: $dest" }
    New-Item -ItemType Directory -Path (Split-Path -Parent $dest) -Force | Out-Null
    Copy-Item -LiteralPath $input.source_path -Destination $dest -ErrorAction Stop
}

$sourceAfter = Get-ArchiveManifest $inputs
$destinationInputs = @($inputs | ForEach-Object {
    [pscustomobject]@{
        source_path = Join-Path $payloadRoot (Join-Path $_.source_group $_.relative_path)
        source_group = $_.source_group
        relative_path = $_.relative_path
    }
})
$destination = Get-ArchiveManifest $destinationInputs
$sourceAfter | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $manifestDir 'source-after.json') -Encoding UTF8
$destination | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath (Join-Path $manifestDir 'destination.json') -Encoding UTF8

$beforeJson = $sourceBefore | ConvertTo-Json -Depth 4 -Compress
if ($beforeJson -ne ($sourceAfter | ConvertTo-Json -Depth 4 -Compress)) { throw 'source changed during archive copy' }
if ($beforeJson -ne ($destination | ConvertTo-Json -Depth 4 -Compress)) { throw 'archive hash/size/path mismatch' }
if ([int64](Get-PSDrive -Name C).Free -lt 10GB) { throw 'archive completed below 10GiB free-space headroom' }
Set-Content -LiteralPath (Join-Path $manifestDir 'ARCHIVE_VERIFIED.txt') -Value "verified $baseCommit" -Encoding ASCII
~~~

### 2-2. C:/Users/user/Desktop/Winters_cleanup_2026-07-21/

origin/main에서 codex/2026-07-21-public-repository-cleanup 브랜치로 만드는 격리 worktree다. 현재 C:/Users/user/Desktop/Winters worktree에서는 PLAN/RESULT 외 파일을 수정하지 않는다.

tracked 대량 제거 후보는 아래와 같다. 비평 게이트 뒤에도 사용자 명시 승인 전 git rm 또는 동등한 삭제를 실행하지 않는다.

~~~text
.md/이력서/**
.md/interview/**
.md/engines/**
.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md
Replay/**
Profiles/**
docs/portfolio_link_sheet.pdf
_scratch_unpack_selected_archive.ps1
elden_runtime_capture.png
winters_elven_showcase_capture.png
limgrave_lineup_log.txt
limgrave_showcase_log.txt
limgrave_showcase_err_after_map_piece.txt
limgrave_showcase_log_after_map_piece.txt
limgrave_spawn_failed_assets.txt
profiler.json
~~~

### 2-3. 제거 대상의 surviving consumer 6건

`.md/이력서`, `.md/interview`, `.md/engines` 제거 전에 아래 5개 파일의 직접 참조 6건을 공개 저장소 내부 의미로 교체한다. 제거 대상 내부의 상호 참조는 파일과 함께 사라진다.

`C:/Users/user/Desktop/Winters_cleanup_2026-07-21/.md/plan/ai/00_AI_PLAN_INDEX.md`

기존 코드:

~~~markdown
채용 연계: `.md/이력서/AI연구직_지원작전.md` (RL/모방학습 게임 AI 공고 매핑 + 제출 순서).
~~~

아래로 교체:

~~~markdown
외부 지원 일정과 공고 매핑은 저장소 밖 지원 자산에서 관리한다. 이 인덱스는 공개 가능한 AI 구현·검증 계획만 소유한다.
~~~

`C:/Users/user/Desktop/Winters_cleanup_2026-07-21/.md/plan/ai/17_NYPC_BATTLEFIELD_VS_LOL_BOT_GAP_ANALYSIS.md`

기존 코드:

~~~markdown
| 채용 서사/지원 순서 | `.md/이력서/AI연구직_지원작전.md` |
~~~

아래로 교체:

~~~markdown
| 공개 환전물 | 구현 근거·리그 리포트·재현 가능한 기술 글 |
~~~

`C:/Users/user/Desktop/Winters_cleanup_2026-07-21/.md/plan/ai/18_EXTREME_BOT_MASTER_PLAN.md`

기존 코드:

~~~markdown
- **순서 역전**: "봇 완성 후 지원"이 아니라 **1차 지원 제출은 M0 구간에 병행하며 M0의 게이트다** (`.md/이력서/AI연구직_지원작전.md` §4). 불합격은 패배 로그 시트에 수확.
~~~

아래로 교체:

~~~markdown
- **순서 역전**: "봇 완성 후 공개"가 아니라 M0부터 구현 근거·리그 리포트·재현 절차를 공개 환전물로 병행한다. 외부 지원 일정은 저장소 밖 지원 자산에서 관리한다.
~~~

`C:/Users/user/Desktop/Winters_cleanup_2026-07-21/.md/guide/ML_MATH_FOUNDATIONS_GUIDE.md`

기존 코드:

~~~markdown
운영 규칙 (GOAL_OPERATING_DOCTRINE): **모듈 환전 게이트** — 각 모듈은 (a) 실행 코드 1개, (b) `.md/interview/` 면접 문답 후보 3개+, (c) Winters 적용 연결 1개를 산출해야 다음 모듈 진입. 외부 마감 = RL 직무 기술면접 (이 수학이 출제 범위다). 주간 30% 천장 예산은 이 트랙이 아니라 제출·공개물에 쓴다.
~~~

아래로 교체:

~~~markdown
운영 규칙 (GOAL_OPERATING_DOCTRINE): **모듈 환전 게이트** — 각 모듈은 (a) 실행 코드 1개, (b) 공개 기술 문답 후보 3개+, (c) Winters 적용 연결 1개를 산출해야 다음 모듈 진입. 외부 마감 = RL 직무 기술면접 (이 수학이 출제 범위다). 주간 30% 천장 예산은 이 트랙이 아니라 제출·공개물에 쓴다.
~~~

`C:/Users/user/Desktop/Winters_cleanup_2026-07-21/.md/process/GOAL_OPERATING_DOCTRINE.md`

기존 코드:

~~~markdown
| **Winters Engine** | 채용 담당자가 3분 안에 보는 공개물 (데모 영상·플레이어블·기술 글) | P0~P2 무한 정비, 150챔프 스케일, Phase 7F 절단 — 전부 "닫는 일"인 무한 광산 | 5:5 봇 매치 데모 영상 촬영·공개. 서버 권위 넷코드 해부 기술 글 공개(외부 피드백 노출). P0는 데모 안정성에 직결되는 것(minidump)만 | 3엔진 정독 종합 → `.md/interview/` 면접 자산 + 블로그 글감으로 환전 후 다음 감사 금지 |
~~~

아래로 교체:

~~~markdown
| **Winters Engine** | 채용 담당자가 3분 안에 보는 공개물 (데모 영상·플레이어블·기술 글) | P0~P2 무한 정비, 150챔프 스케일, Phase 7F 절단 — 전부 "닫는 일"인 무한 광산 | 5:5 봇 매치 데모 영상 촬영·공개. 서버 권위 넷코드 해부 기술 글 공개(외부 피드백 노출). P0는 데모 안정성에 직결되는 것(minidump)만 | 3엔진 정독 종합 → 공개 기술 글·모의 답변으로 환전 후 다음 감사 금지 |
~~~

기존 코드:

~~~markdown
관련: `.md/interview/INDEX.md`, 메모리 `user_ceiling_floor_doctrine.md`, `user_career_goal.md`.
~~~

아래로 교체:

~~~markdown
관련 메모리: `user_ceiling_floor_doctrine.md`, `user_career_goal.md`.
~~~

### 2-4. C:/Users/user/Desktop/Winters_cleanup_2026-07-21/.gitignore

기존 코드:

~~~gitignore
# Agent local state
.claude/
.codex/
.worktree-backups/
~~~

아래로 교체:

~~~gitignore
# Agent local state
.claude/*
!.claude/gotchas.md
.codex/
.worktree-backups/
~~~

기존 코드:

~~~gitignore
# Local service secrets
Services/.env
~~~

아래에 추가:

~~~gitignore
# Private runtime evidence and local exports
/.md/이력서/
/.md/interview/
/.md/engines/
/.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md
/Replay/
/Profiles/
/tmp/
/profiler.json
/BreakPoint/
/final_state.bin
/output/
/docs/portfolio_link_sheet.pdf
/limgrave_lineup_log.txt
/limgrave_showcase_log*.txt
/limgrave_spawn_failed_assets.txt
/limgrave_showcase_failures.txt
/elden_runtime_capture.png
/winters_elven_showcase_capture.png

# Local verification output below the documentation tree
/.md/build/f4-ranked-*/
/.md/build/release-replay-capture/
/.md/build/replay-ui-layout/
/.md/build/server-release-verify*/
~~~

### 2-5. C:/Users/user/Desktop/Winters_cleanup_2026-07-21/.claude/gotchas.md

새 파일: 현재 worktree의 반복 실수 규칙을 복사하되, 공개 main에 없는 dev-only 문서 링크 2건은 링크 없는 검증 규칙으로 바꾼 아래 전체 내용을 사용한다.

~~~markdown
# Gotchas

Mistake-prevention log shared by `CLAUDE.md` and `AGENTS.md`. Add an entry only when a recurring failure pattern emerges; do not record one-off incidents or facts that `rg`/build files can answer directly.

Format: `YYYY-MM-DD - [Area] mistake -> prevention rule/check`.

- 2026-07-20 - [Release local launch] Release build 성공과 authenticated game-server 실행 성공은 별개다. VS가 Server를 인자 없이 실행하면 기본 TCP 9000이 MinIO와 충돌하고 Backend ticket의 UDP/session 계약도 불일치하며, 중복 서버가 bind 실패 전에 기존 capacity를 정리할 수도 있다 -> local Release는 추적되는 VS 프로필과 capture launcher 모두 `winters-local-game-session` + UDP + 동일 개발용 인증 환경을 사용하고, Backend reconciliation 전 authenticated UDP 단일 인스턴스 guard를 획득하며, 검증 시 TCP 9000=MinIO와 UDP 9000=WintersServer가 동시에 존재하는지 확인한다.

- 2026-07-20 - [Custom lobby vs replay ACL] Account별 Replay 지급 요구를 인원 수 기반 matchmaking 요구로 해석하면, 원래 즉시 입장하던 Custom Lobby 앞에 불필요한 assembly window/Redis queue가 생겨 Release 진입을 지연·분할한다 -> 고정 로컬 서버의 Custom Lobby는 첫 계정부터 즉시 동일한 open lobby ticket을 발급하고 host Start가 roster를 닫는다. Replay는 matchmaking이 아니라 경기 종료 artifact의 실제 인증 참가자 명단으로 `match_participants`와 account ACL을 만든다. 촬영 인원 수(1..10)는 검증 파라미터일 뿐 매치 생성 조건이 아니며, 이 경로에서 Redis `matchmaking:*` key, 시간창, cancel/poll UX를 추가하지 않는다.

- 2026-07-20 - [WFX palette ownership] 공통 gameplay shield 작업이 champion-specific WFX까지 일괄 흰색으로 정규화하면 이후 요구 팔레트와 충돌한다(LeeSin W1·Riven E) -> gameplay amount/lifetime과 presentation palette 결정을 분리하고, 보호 팔레트 변경은 최신 명시 요구와 `python Tools/LoLData/Test-WfxTintRegression.py`를 함께 갱신한다.

- 2026-07-19 - [ImGui tool UX] “본질만”을 필수 기능 삭제로 오해하고 내부 운영 잡음은 남겼다 -> 기능 범위는 보존하고 화면·행동만 단순화하며, 계획과 실제 화면은 현재 공개 branch에 존재하는 ImGui tool design gate로 검증한다.

- 2026-07-18 - [Basic attack timing] visual `castFrame`/`recoveryFrame` are cooked animation ticks, not 30Hz GameSim frames; dividing them by 30 made every marker-authored BA impact 33-50ms early when the selected `.wanim` TPS was 24 -> resolve the same animation substring the runtime loads, read TPS from its `WANM` header, and gate `basicAttackWindupSec == castFrame / TPS / animationPlaybackSpeed`.

- 2026-07-18 - [Dual codegen] 스킬 데이터 생성기가 둘이다: `champions.json`→`build_champion_game_data.py`→`ChampionGameData.generated.cpp`(클라 SkillRegistry 병합이 읽음)와 `SkillGameplayDefs.json`→`Build-LoLDefinitionPack.py`→LoL 팩(서버가 읽음). 한쪽 JSON만 고치고 재생성하면 다른 쪽 소비자는 그대로다(이즈리얼 E 역주행 수정 실패 원인) -> 스킬 데이터 수정 시 두 파이프라인의 소비자를 먼저 확인하고 해당 생성기를 각각 재실행+전 구성 재빌드한다; targetMode는 스키마가 per-stage를 표현할 때까지 등록 코드 권위(SkillRegistry.cpp ApplyAuthoredGameplayData가 의도적으로 미병합).
- 2026-07-18 - [Data cutover] removing a Shared registry's compiled defaults can leave Client UI empty even while ServerPrivate data is correct, and hand-maintained Debug reload/tuner maps can silently lag new enum values -> generate an explicit ClientPublic presentation/local-smoke projection, keep purchase/gameplay validation server-authoritative, and parity-check generated item counts/prices plus every reload/tuner parameter name against the canonical source/enum.

- 2026-07-17 - [Profiling] Debug(/Od) 캡처로 병목 순위를 확정하면 Release에서 뒤집힌다(Map::Render 28ms→상위권 소멸, 실제 1위는 애니 포즈 평가였음이 실측 판결; 과거 17.8→9ms·9.54ms 수치도 전부 Debug) -> 병목 판정·이력서 수치는 최적화 빌드(Release+WINTERS_PROFILING)+동일 재현 시나리오 실측으로만 하고, 단일 런 % 발화 금지(런 간 ±18% 실측 — 3×3 중앙값). 원장 링크는 실제 공개 branch에 존재할 때만 건다.
- 2026-07-17 - [HUD XP arc] fill/track 마스크 IoU만 통과시키고 서로 다른 프레임/XP 목적지 변환과 실제 load/save 파일명을 확인하지 않아 5회 이상 위치 수정이 회귀했다 -> atlas child rect는 parent frame의 source→destination X/Y 배율을 각각 상속해 계산하고, authored fill은 Progress mask로 reveal한 뒤 frame/border를 마지막에 합성하며, HUD 튜너 저장 경로와 런타임 로드 경로가 같은 파일인지 정적 확인한다.
- 2026-07-17 - [Scheduler co-batch] DescribeAccess를 정직하게 선언해도 phase가 다르면 배치는 영원히 1이고, 반대로 phase만 합치면 UnknownWritesAll 기본값이 배치를 쪼갠다(리플레이 모드 5시스템 = phase 0/1/4/5/9 각 1개가 MaxBatchSize=1의 1차 원인) -> co-batch 후보는 ①같은 phase ②양쪽 concrete 선언 ③타입 겹침 없음에 더해, 코드로 강제 안 되는 계약 3개를 검증한다: ForEach/Has 가드 없는 `GetComponent`/`RemoveComponent`는 `GetOrCreateStore` lazy-insert 레이스, Execute는 워커에서 돌 수 있으므로 D3D/ImGui/메인스레드 전제 금지, phase 경계는 SpatialIndex 같은 비-ECS 자원의 유일한 보호막이라 producer/consumer phase는 합치지 않는다. 판정 근거는 `Scheduler::*` 카운터+rawEvents threadId 실측으로만.
- 2026-07-17 - [Loading cursor] 로딩 커서 정책이 "네이티브 응답성(S004)"과 "LoL 커서 연속성(2026-07-13 EZREAL 리버설)" 사이를 기록 없이 왕복하며 반복 재수정됐다 -> 두 요구는 상충이 아니다: `SetLoadingCursorMode` on/off 수명은 유지하고 네이티브 클래스 커서 이미지를 `CWin32Window::SetCursorImageFromFile`(hover_precise.png, 32px, 핫스팟 0,0)로 교체해 동시 충족한다; 커서 정책을 바꾸기 전에 S004 RESULT와 2026-07-13 EZREAL 리포트의 반대 요구를 먼저 확인하고 두 문서를 함께 갱신한다.

- 2026-07-16 - [Replicated projectile yaw] WFX rotation edits were reported fixed four times while `EventApplier::EnsureProjectilePresentation` kept overwriting them -> compare against a known-good projectile (Kalista), set the final `ProjectileVisualCatalog::fYawOffset`, keep WFX rotation aligned only for local/non-replicated playback, and never claim success from WFX diffs or builds without an in-game direction check.
- 2026-07-16 - [Visual timing cutover] making `ChampionVisualDefs.json` authoritative while cast/recovery frames are still default zero erases working registration timings -> materialize every existing champion/slot/stage timing before enabling the override, and make codegen reject missing or invalid playback/cast/recovery fields.
- 2026-07-16 - [Parallel schema build] Client/Server aggregate builds can invoke the shared FlatBuffers generator concurrently under MSBuild `/m`, producing intermittent `flatc` usage/errors unrelated to source compilation -> verify schema-owning aggregate builds with `/m:1` until the codegen target itself is serialized.

- 2026-05-13 - [LLM docs] Root guidance files are for behavior, not code inventory -> do not paste code-discoverable facts; keep rules concise and split/link before 100 lines.
- 2026-05-14 - [Render lab] client-only render/load filtering can leave server bots and events active -> check server smoke roster defaults before adding any visual isolation path.
- 2026-05-14 - [Plan handoff] implementing before a requested plan/code preview breaks the user's direct-apply workflow -> show the plan/code first; if implementation started accidentally, revert only your own fresh edits before continuing.
- 2026-05-14 - [C++ headers] public headers leaking `using std::...` pollutes includers -> qualify STL names with `std::` in headers; keep using declarations local to `.cpp` or block scope only.
- 2026-05-18 - [Plan authoring] champion/server-authority implementation plans written as behavior summaries hide missing code and project wiring -> for `/plan-rules`, use existing anchors plus replacement/addition code blocks for each affected h/cpp/vcxproj section, and mark uncertain spots as `CONFIRM_NEEDED` instead of prose-only TODOs.
- 2026-05-18 - [Plan authoring] no-op replacement anchors in `/plan-rules` plans are hallucination-prone -> never write "replace X with X"; anchor on the full existing block and say "add below" after the block.
- 2026-05-18 - [Codex UI rendering] long inline C++ snippets with `::`, parentheses, or commas can wrap as if text is broken -> put exact C++ expressions/signatures in fenced code blocks instead of long inline code.
- 2026-05-19 - [Plan authoring] `/plan-rules` new-file sections summarized implementation as incomplete placeholders instead of full source -> every new-file entry must include the complete intended file body in a fenced code block, or be marked `CONFIRM_NEEDED` until the missing context is inspected.
- 2026-05-20 - [Champion yaw] scattered per-call `+PI` fixes split server-authoritative facing by champion -> route champion body yaw through `ResolveChampionVisualYawFromDirection`/`GetDefaultChampionVisualYawOffset`; do not assume all champion body meshes use +Z forward, and keep projectile/FX mesh offsets separate from body-facing correction.
- 2026-05-20 - [Champion assets] fixed `.wmesh` files and raw Riot champion exports can have different body forward axes -> do not force every champion visual yaw offset to the same value; verify the specific champion mesh, then store the body-facing correction in `GetDefaultChampionVisualYawOffset`.
- 2026-05-20 - [Click movement] raw click intent and navgrid path waypoints are different decisions -> direct walkable, segment-clear clicks should keep the raw target for movement/facing; only blocked targets should pathfind, and a first waypoint that opposes raw click intent must not drive the initial yaw.
- 2026-05-20 - [Local yaw prediction] server authority does not require an acked snapshot to overwrite local click presentation -> SnapshotApplier must remember the Hello local net id and protect predicted local move yaw until server yaw actually catches up or an action lock takes over; do not clear yaw protection just because `lastAckedCommandSeq` advanced.
- 2026-05-20 - [Movement actors] champion and minion facing conventions are not automatically interchangeable -> before a global yaw change, compare champion MoveSystem/CommandExecutor, client prediction, SnapshotApplier, and minion `FaceMoveDirection`; legacy minions can intentionally face with a negated movement direction.
- 2026-05-20 - [Server yaw storage] normalizing body yaw at every server move tick can re-cross the +PI/-PI boundary during rapid right-clicks -> store champion body yaw with `ResolveChampionVisualYawNear` against the current yaw in CommandExecutor and MoveSystem, then normalize only for wire/log delta comparisons.
- 2026-05-20 - [Move raw intent] sending a client-corrected move target as the command erases the player's raw click intent before the server can resolve movement -> keep raw click XZ in the Move command and let server nav resolve the target; use corrected/safe height only to avoid bad surface Y.
- 2026-05-20 - [Champion body yaw offset] body yaw offset is per champion asset family, not a one-off Sylas rule -> fixed body meshes (`Irelia`, `Yasuo`, `Viego`) use `0.f`; raw Riot FBX body meshes use `+PI`; reserve projectile/FX 180-degree corrections for their own paths.
- 2026-05-20 - [Move coalescing] rapid right-clicks should not execute every stale Move as a visible steering turn -> while commands are still pending, replace an older pending Move from the same session with the newest Move and let non-move commands remain authoritative.
- 2026-05-21 - [Champion yaw ownership] Transform body yaw is continuous state, not a canonical wire value -> use `ResolveChampionVisualYawNear`/`MakeChampionVisualYawNear` at every Transform yaw write; reserve `NormalizeChampionVisualYaw` and `ResolveChampionVisualYawFromDirection` for wire values, logs, deltas, and comparisons.
- 2026-05-22 - [Network movement] client `CNavigationSystem` can overwrite snapshot-applied champion yaw between `SnapshotApply` and `SyncFromECS` -> in server-authoritative gameplay, do not run client NavAgent/Velocity movement systems for replicated champions; if movement becomes step-like after disabling them, fix snapshot interpolation/prediction instead of re-enabling local navigation.
- 2026-05-26 - [Collaborative code] fallback and FX routing scattered across one-off call sites becomes hard to review -> centralize fallback policy in named catalogs/helpers, keep cue and asset names discoverable, and make the normal path readable before adding special cases.
- 2026-05-28 - [Build ownership] CMake `WintersWorkspaceMap` is a browsing/source-group map, not the legacy Server/Client/Engine build source -> when adding compiled files to legacy targets, update the owning `.vcxproj` and `.vcxproj.filters`; touch CMake only for CMake-owned targets or workspace map/source-group behavior.
- 2026-05-28 - [C++ logging] routine gameplay/server trace logs make reviews and runtime noisy -> do not add command, tick, snapshot, yaw, or broadcast logs during refactors; only use OutputDebugString/Winters debug wrappers for explicitly requested debugging, then remove temporary trace blocks after use.
- 2026-05-29 - [Debug pipeline] tuning gameplay/render symptoms without visible probes hides the root cause -> first add or use debug UI overlays, bounded OutputDebugString traces, and visual capture around the authoritative path; expose cells, next path/waypoint, correction direction, and stuck/resolve reason for movement bugs.
- 2026-07-09 - [Error handling] sprintf_s-formatted failure diagnostics that are never emitted (dead diagnostics) are worse than no log -> failure-path traces must emit bounded output or be deleted; only routine traces are gate/remove targets. See `.md/architecture/WINTERS_ERROR_HANDLING_POLICY.md`.
- 2026-07-09 - [Async lifetime] discarding the std::future returned by std::async(launch::async, ...) makes the call synchronously blocking (dtor waits) -> async wrappers must own the future's lifetime, and fix raw `this` capture in the same change (CHttpClient: the accidental blocking is the only reason raw this is currently safe).
- 2026-07-09 - [Dependency boundary] putting EngineSDK/inc on a non-Engine project's include path makes the layer rule uncompilable-to-enforce -> check boundary rules at the vcxproj include-path level; Shared's direct ECS/* includes stay recorded as violations until the Phase 7F adapter completes (`WINTERS_DEPENDENCY_MAP.md`).
- 2026-07-09 - [Authoritative packets] dropping FlatBuffers verify failures with a bare return makes schema drift look identical to network stall (silent world freeze) -> replication-boundary verify failures require a bounded trace/counter.
- 2026-07-14 - [Practice wire enums] adding `ePracticeOperation` only to GameSim leaves C++ raw casts apparently working while FlatBuffers/Go contracts remain stale -> append the same numeric value in `Shared/Schemas/Command.fbs`, run schema codegen, and keep the runtime `Count` versus generated `MAX` compile-time checks aligned.
- 2026-07-09 - [Debug output gate] Engine_Defines.h macro-remaps OutputDebugStringA to a gated wrapper (WINTERS_ENABLE_NON_AI_DEBUG_STRING default 0 = silent; only Engine/Client Debug configs define =1, Server/GameSim do not) -> Server failure logs use std::cerr; Shared sim diagnostics use WintersOutputAIDebugStringA via Shared/GameSim/Core/Debug/SimDebugOutput.h, never raw OutputDebugStringA.
- 2026-07-09 - [Shared ECS access] direct #include "ECS/..." in Shared/GameSim bypasses the Phase 7F adapter and re-couples sim code to Engine headers -> go through Shared/GameSim/Core/Ecs/* (or Core/World/World.h); Check-SharedBoundary.ps1 fails the GameSim build on direct includes.
- 2026-07-10 - [Claude hooks] implementation-handoff-pretool-guard가 서브에이전트 컨텍스트에서 부모 transcript의 마지막 항목(Stop 훅 피드백의 "handoff" 문구)을 사용자 프롬프트로 오인해 Edit/Write를 전면 거부 -> 훅의 apply/handoff 의도 판정은 실제 사용자 메시지에만 걸고 훅 피드백·서브에이전트 컨텍스트는 판정 입력에서 제외; 오탐으로 우회했다면 우회 방식과 범위를 결과 보고에 명시.
- 2026-07-12 - [Champion AI] 새 utility를 진행 중 combo/dive보다 먼저 재평가하거나 서버가 거절할 CC 상태의 명령을 emit 즉시 성공 처리하면 연계 단계가 끊기거나 건너뛴다 -> `hard safety -> active commitment -> new utility` 순서를 지키고 Move/BA/Skill/Flash emit 전에 공용 `CanMove/CanAttack/CanCast`를 검사하며 SimLab에서 stun/airborne 단계 불변을 고정한다.
- 2026-07-15 - [구조물 자산] 다중 서브메시 wmesh(파괴 단계 변형 세트)를 visibilityStates 없이 쓰면 동위치 중첩 서브메시가 전부 렌더되어 카메라 이동 시 Z-fighting 울렁거림이 난다(포탑 8서브메시 사례 — 텍스처 색차 가설은 픽셀 실측으로 기각, 팀 비대칭 체감은 관측 편향) -> 구조물/오브젝트 wmesh 추가 시 서브메시 2개 이상이면 AABB 중첩을 덤프로 확인하고 `ObjectVisualDefs.json` visibilityStates로 alive/destroyed를 분리 등록한다; 울렁거림 증상은 텍스처보다 중첩 지오메트리부터 의심하고 F5 Model&Anim Lab Solo로 서브메시를 격리 확인한다.
- 2026-07-15 - [Map foliage cook] GLB mesh 정점만 저장하고 노드 transform·materials.bin 재질 연결을 버리면 LevelProp foliage가 원점에 흰색으로 겹치며, 같은 시각 mesh를 surface sampling에 쓰면 복구 후 보행 높이도 오염된다 -> Map11은 map 전용 pretransform + `VertexDeform` diffuse remap으로 시각 WMesh를 만들고, foliage 제외 surface WMesh를 별도로 만든 뒤 `Tools/audit_map11_foliage.py`를 통과시킨다; billboard/crossed-card는 대체 경로로 재도입하지 않는다.
- 2026-07-15 - [Map foliage color] `SRU_Brush` diffuse를 최종 authored color로 간주하면 genuine foliage도 unlit에서 회색으로 남는다 -> Riot material switch를 확인하고 Map11 `GrassTint_SRX`를 map-space에서 stylized lighting/AO보다 먼저 복구한다; 이를 SSAO 문제로 단정하거나 raw diffuse를 반환하지 않는다.
- 2026-07-15 - [Projectile yaw] WFX `rotation.y`만 바꾸면 replicated projectile은 spawn 직후 snapshot 갱신에서 변경을 잃을 수 있다 -> 마지막 transform writer를 추적한다; `EventApplier::EnsureProjectilePresentation`이 snapshot yaw를 소유하므로 BA/W/R은 `ProjectileVisualDesc::fYawOffset`을 수정하고 WFX rotation은 initial/non-replicated FX와 일치시킨다.
~~~

### 2-6. C:/Users/user/Desktop/Winters_cleanup_2026-07-21/README.md

새 파일:

~~~~markdown
# Winters Engine

Winters는 C++20으로 만든 서버 권위 멀티플레이 게임 엔진 프로젝트입니다. 현재 기본 제품 경로는 DirectX 11 기반 LoL형 5:5 클라이언트이며, 입력은 GameCommand로 서버에 전달되고 30Hz GameSim의 결과만 Snapshot/Event로 클라이언트에 반영됩니다.

[범용 포트폴리오](https://shy-scorpio-3d0.notion.site/39cb8c3c75e280b597c0fd2f7aaacc43) · [플레이 영상 1](https://www.youtube.com/watch?v=cg4Zo1Rj9Ts) · [플레이 영상 2](https://www.youtube.com/watch?v=E9UqNx91d1A)

![Winters Ezreal combat](docs/media/winters_ezreal_combat.gif)

## 핵심 구조

~~~text
Client Input
→ GameCommand
→ Server GameSim
→ Snapshot / Event
→ Client prediction, interpolation, animation, FX, UI
~~~

- Shared/GameSim: Engine과 렌더러에 의존하지 않는 결정론 gameplay contract
- Server: 이동, 피해, 쿨다운, 투사체, 경제, 승패와 bot command validation의 권위
- Client: 입력, 약한 예측, 보간, 렌더링, 애니메이션, FX, UI와 디버그 도구
- Engine: ECS, RHI, renderer, resource, JobSystem, UI runtime
- Services: 계정·프로필·상점·매치·리플레이를 잇는 Go 로컬 백엔드

## 검증된 범위

- 10개 봇과 미니언·구조물·투사체·Snapshot/Event/Replay를 포함한 GameRoom을 54,000 tick씩 두 번 실행해 replay/world/final-state hash 일치를 확인했습니다.
- 같은 검증에서 p99 tick은 3.440ms와 3.551ms로 30Hz 예산 33.333ms 안이었고, 첫 실행의 deadline miss 6건도 결과에 보존했습니다.
- 성능 수치는 Release 캡처의 구성·시나리오·scope 경계 안에서만 기록하며, 한 scope의 개선을 전체 프레임 개선으로 확대하지 않습니다.

## 현재 한계

- DX11이 기본 경로입니다. DX12는 같은 RHI 경계 뒤의 실험 backend이며 production parity가 아닙니다.
- 기본 전송은 TCP입니다. UDP IOCP는 localhost 수직 슬라이스이며 AEAD·혼잡 제어·WAN soak 전에는 완료로 표현하지 않습니다.
- Client/Bin/Resource의 대용량 렌더링/runtime asset corpus는 저장소에 포함하지 않습니다. Practice용 authored config JSON 2개만 추적하며, source clone만으로 동일 화면을 재현하려면 별도 resource 복원이 필요합니다.
- Go/PostgreSQL/Redis 서비스는 로컬 학습 범위이며 상용 트래픽 운영 경험으로 표현하지 않습니다.

## 문서 지도

- [아키텍처 Compass](.md/architecture/WINTERS_CODEBASE_COMPASS.md)
- [에이전트 작업 규칙](AGENTS.md)
- [반복 실수 방지 로그](.claude/gotchas.md)

## 에셋 고지

이 저장소는 학습·포트폴리오 목적의 비상업 프로젝트입니다. 서드파티 게임 에셋은 Git에 포함하지 않으며, 공개 미디어는 결과 설명용으로만 제공합니다.
~~~~

### 2-6a. C:/Users/user/Desktop/Winters_cleanup_2026-07-21/Tools/VerifyPullRepro.ps1

공개 clone 경계를 검증하는 기존 스크립트는 `Client/Bin/Resource` 아래 tracked 파일이 0개라고 가정하지만, `.gitignore`는 작은 authored Practice config 2개를 의도적으로 opt-in한다. 전체 금지 검사를 아래 exact-set 계약으로 교체해 그 2개는 반드시 추적하고 다른 runtime resource는 전부 거부한다.

기존 코드:

~~~powershell
    $trackedRuntimeResources = git ls-files -- Client/Bin/Resource
    if ($trackedRuntimeResources) {
        throw "Client/Bin/Resource has tracked files; runtime assets must stay local-only."
    }
~~~

아래로 교체:

~~~powershell
    $expectedTrackedRuntimeResources = @(
        "Client/Bin/Resource/Config/Practice/attack_speed_tuning.json",
        "Client/Bin/Resource/Config/Practice/practice_balance_overrides.json"
    ) | Sort-Object
    $trackedRuntimeResources = @(git ls-files -- Client/Bin/Resource) | Sort-Object
    $runtimeResourceDrift = @(Compare-Object -ReferenceObject $expectedTrackedRuntimeResources -DifferenceObject $trackedRuntimeResources)
    if ($runtimeResourceDrift.Count -ne 0) {
        throw "Client/Bin/Resource tracked exact-set drift: $($runtimeResourceDrift | Out-String)"
    }
~~~

### 2-7. 승인 후 tracked 제거 적용

2-3~2-6a의 명시된 문서·도구 수정/추가를 적용한 뒤, archive marker와 격리 worktree 좌표를 다시 검증한다. 사용자 명시 승인 없이는 아래 블록을 실행하지 않는다. 승인 뒤에도 `git rm -r`이나 filesystem recursive delete를 쓰지 않고, audited base에서 계산한 145개 tracked 파일을 파일 단위로 제거한다.

~~~powershell
$marker = Join-Path $archiveRoot 'manifest\ARCHIVE_VERIFIED.txt'
if (-not (Test-Path -LiteralPath $marker -PathType Leaf)) { throw 'verified archive marker missing' }
if ((Get-Content -LiteralPath $marker -Raw).Trim() -ne "verified $baseCommit") { throw 'archive marker/base mismatch' }
if ((git -C $cleanupRoot branch --show-current).Trim() -ne $cleanupBranch) { throw 'cleanup branch changed' }

$publicRemovalSpec = @(
    '.md/이력서', '.md/interview', '.md/engines', 'Replay', 'Profiles',
    '.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md',
    'docs/portfolio_link_sheet.pdf', '_scratch_unpack_selected_archive.ps1',
    'elden_runtime_capture.png', 'winters_elven_showcase_capture.png',
    'limgrave_lineup_log.txt', 'limgrave_showcase_log.txt',
    'limgrave_showcase_err_after_map_piece.txt', 'limgrave_showcase_log_after_map_piece.txt',
    'limgrave_spawn_failed_assets.txt', 'profiler.json'
)
$removeFiles = @(git -c core.quotepath=false -C $cleanupRoot ls-files -- $publicRemovalSpec)
if ($removeFiles.Count -ne 145) { throw "tracked removal drift: $($removeFiles.Count), expected 145" }
$cleanupPrefix = [System.IO.Path]::GetFullPath($cleanupRoot) + '\'
foreach ($rel in $removeFiles) {
    $full = [System.IO.Path]::GetFullPath((Join-Path $cleanupRoot $rel))
    if (-not $full.StartsWith($cleanupPrefix, [System.StringComparison]::OrdinalIgnoreCase)) { throw "removal escaped cleanup worktree: $rel" }
    git -C $cleanupRoot rm -- $rel
    if ($LASTEXITCODE -ne 0) { throw "git rm failed: $rel" }
}
~~~

### 2-8. 로컬 DELETE_GENERATED 후보

이번 slice에서는 삭제하지 않는다. 현재 worktree 및 .claude/worktrees를 사용하는 다른 세션이 없다는 사용자 확인을 받은 뒤, 해석된 절대 경로가 C:/Users/user/Desktop/Winters 아래이고 Client/Bin/Resource 및 Tools/Bin/flatc.exe가 제외됐음을 검증하는 별도 실행 목록으로 처리한다.

Replay/*.publishing.*.tmp 3개는 생성 중 프로세스가 없고 LastWriteTime이 고정됐음을 확인한 뒤에만 삭제한다. recursive delete는 각 확정 경로를 LiteralPath로 전달하며 repository root, 사용자 홈, Desktop 전체를 대상으로 하지 않는다.

## 3. 검증

예측:

- 현재 dirty worktree는 이 PLAN/RESULT를 제외한 preflight manifest의 경로·존재 상태·bytes·SHA-256과 tracked worktree/index diff hash가 byte-identical하다.
- archive는 current-dirty 561 + origin-main 145 = 706파일·20,218,106,928 physical bytes이며 source-before/source-after/destination SHA-256 전수가 일치한다. 완료 뒤 C: free space는 10GiB 이상이다.
- 격리 cleanup worktree는 origin/main의 GIF 11개를 blob-identical하게 보존하고 개인정보·5인 오표기 PDF를 제거하며 README.md와 .claude/gotchas.md를 추가한다.
- 사용자 승인 뒤 current-tree 제거안을 적용하면 145개 audited tracked 파일만 삭제된다. .md/이력서, .md/interview, .md/engines, .md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md, Replay, Profiles, root derived 후보는 tracked 0이고 Plan 39파일은 유지된다.
- tnestyle70@gmail.com, cidcid8564@gmail.com, tnestyle702@naver.com, 010-9758-5388은 current tree 0건이다. tracked PDF도 0건이며 generic email은 test/local/third-party allowlist만 남는다.
- Engine/Client/Server/Shared source와 build 파일은 바뀌지 않는다. 공개 clone 계약의 모순을 고치는 Tools/VerifyPullRepro.ps1 1건만 도구 변경으로 허용하고, 별도 change-whitelist·문서 링크·PII·PDF·media blob·ignore 게이트를 모두 통과한다.
- 검증된 cleanup commit만 `codex/2026-07-21-public-repository-cleanup` remote branch에 비강제 push되며 remote branch SHA는 local commit과 같고, remote `main`은 audited base `44f805c...`에서 변하지 않는다.
- 외부 Notion, Notion용 바탕화면 MD, 포트폴리오 문구와 Smilegate 채용 페이지·폼·제출 상태에는 접근하거나 수정하지 않는다.

검증 명령:

~~~powershell
# 1. original dirty worktree preservation
$dirtyAfter = Get-DirtySnapshot $repo $agentOwned
$dirtyBeforeJson = (Get-Content -LiteralPath (Join-Path $archiveRoot 'manifest\dirty-before.json') -Raw | ConvertFrom-Json) | ConvertTo-Json -Depth 4 -Compress
$dirtyAfterJson = $dirtyAfter | ConvertTo-Json -Depth 4 -Compress
if ($dirtyBeforeJson -ne $dirtyAfterJson) { throw 'original dirty path/state/size/hash drift' }
$diffBefore = Get-Content -LiteralPath (Join-Path $archiveRoot 'manifest\dirty-diff-before.json') -Raw | ConvertFrom-Json
$worktreeDiffAfter = (git -C $repo diff --binary -- . ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_PLAN.md' ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_RESULT.md' | git hash-object --stdin).Trim()
$indexDiffAfter = (git -C $repo diff --cached --binary -- . ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_PLAN.md' ':(exclude).md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_RESULT.md' | git hash-object --stdin).Trim()
if ($diffBefore.worktree_diff_sha1 -ne $worktreeDiffAfter -or $diffBefore.index_diff_sha1 -ne $indexDiffAfter) {
    throw 'original tracked worktree/index diff drift'
}
# 기존 dirty에는 cleanup과 무관한 trailing whitespace가 이미 있으므로 absolute diff-check=0을 요구하지 않는다.
# 위 path/state/bytes/SHA-256 및 worktree/index diff before/after 동일성이 보존 판정이다.

# 2. archive marker, cardinality, bytes, and free-space headroom
$marker = Join-Path $archiveRoot 'manifest\ARCHIVE_VERIFIED.txt'
if ((Get-Content -LiteralPath $marker -Raw).Trim() -ne "verified $baseCommit") { throw 'archive marker mismatch' }
$archived = Get-Content -LiteralPath (Join-Path $archiveRoot 'manifest\destination.json') -Raw | ConvertFrom-Json
if ($archived.Count -ne 706 -or [int64](($archived | Measure-Object bytes -Sum).Sum) -ne 20218106928) {
    throw 'verified archive cardinality/bytes mismatch'
}
if ([int64](Get-PSDrive -Name C).Free -lt 10GB) { throw 'free-space headroom below 10GiB' }

# 3. cleanup branch change whitelist; one audited verification tool change is allowed
if ((git -C $cleanupRoot branch --show-current).Trim() -ne $cleanupBranch) { throw 'cleanup branch mismatch' }
$allowedPrefixes = @('.md/이력서/', '.md/interview/', '.md/engines/', 'Replay/', 'Profiles/')
$allowedExact = @(
    '.gitignore', 'README.md', '.claude/gotchas.md', 'Tools/VerifyPullRepro.ps1',
    '.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md',
    '.md/plan/ai/00_AI_PLAN_INDEX.md',
    '.md/plan/ai/17_NYPC_BATTLEFIELD_VS_LOL_BOT_GAP_ANALYSIS.md',
    '.md/plan/ai/18_EXTREME_BOT_MASTER_PLAN.md',
    '.md/guide/ML_MATH_FOUNDATIONS_GUIDE.md',
    '.md/process/GOAL_OPERATING_DOCTRINE.md',
    'docs/portfolio_link_sheet.pdf', '_scratch_unpack_selected_archive.ps1',
    'elden_runtime_capture.png', 'winters_elven_showcase_capture.png',
    'limgrave_lineup_log.txt', 'limgrave_showcase_log.txt',
    'limgrave_showcase_err_after_map_piece.txt', 'limgrave_showcase_log_after_map_piece.txt',
    'limgrave_spawn_failed_assets.txt', 'profiler.json'
)
$changes = @(git -c core.quotepath=false -C $cleanupRoot diff --name-status $baseCommit --)
$deleteCount = 0
foreach ($line in $changes) {
    $parts = $line -split "`t"
    if ($parts[0] -notin @('A','M','D')) { throw "unexpected change kind: $line" }
    if ($parts[0] -eq 'D') { $deleteCount++ }
    foreach ($path in $parts[1..($parts.Count - 1)]) {
        $normalized = $path.Replace('\','/')
        $allowed = ($normalized -in $allowedExact) -or (@($allowedPrefixes | Where-Object { $normalized.StartsWith($_, [System.StringComparison]::Ordinal) }).Count -gt 0)
        if (-not $allowed) { throw "change escaped whitelist: $line" }
    }
}
if ($deleteCount -ne 145) { throw "unexpected deletion count: $deleteCount" }
$untracked = @(git -c core.quotepath=false -C $cleanupRoot ls-files --others --exclude-standard)
foreach ($path in $untracked) {
    if ($path.Replace('\','/') -notin @('README.md','.claude/gotchas.md')) { throw "unexpected cleanup untracked file: $path" }
}
foreach ($required in @('README.md','.claude/gotchas.md')) {
    if (-not (Test-Path -LiteralPath (Join-Path $cleanupRoot $required) -PathType Leaf)) { throw "required public file missing: $required" }
}
git -C $cleanupRoot diff --check
if ($LASTEXITCODE -ne 0) { throw 'cleanup diff check failed' }

# 4. removed roots, surviving Plan, and exact public media blobs
$remainingRemoved = @(git -C $cleanupRoot ls-files -- '.md/이력서' '.md/interview' '.md/engines' '.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md' 'Replay' 'Profiles' 'docs/portfolio_link_sheet.pdf' '_scratch_unpack_selected_archive.ps1' 'elden_runtime_capture.png' 'winters_elven_showcase_capture.png' 'limgrave_*.txt' 'profiler.json')
if ($remainingRemoved.Count -ne 0) { throw "tracked removal incomplete: $($remainingRemoved -join ', ')" }
if (@(git -C $cleanupRoot ls-files -- Plan).Count -ne 39) { throw 'Plan consumer documents were not preserved' }
if (@(git -C $cleanupRoot ls-files -- docs/media).Count -ne 11) { throw 'public GIF count changed' }
git -C $cleanupRoot diff --exit-code $baseCommit -- docs/media
if ($LASTEXITCODE -ne 0) { throw 'public GIF blob/path drift' }
if (@(git -C $cleanupRoot ls-files -- '*.pdf').Count -ne 0) { throw 'tracked PDF remains; binary PII review required' }

# 5. personal PII zero + generic email allowlist + high-signal secret scan
$personalPattern = 'tnestyle70@gmail\.com|cidcid8564@gmail\.com|tnestyle702@naver\.com|010[- ]?9758[- ]?5388'
$personalHits = @(git -C $cleanupRoot grep -n -I -E $personalPattern -- . 2>$null)
if ($personalHits.Count -ne 0) { throw "personal PII remains: $($personalHits -join '; ')" }
$newPublicText = ((Get-Content -LiteralPath (Join-Path $cleanupRoot 'README.md') -Raw) + "`n" + (Get-Content -LiteralPath (Join-Path $cleanupRoot '.claude\gotchas.md') -Raw))
if ($newPublicText -match $personalPattern) { throw 'personal PII remains in new public files' }
$phoneHits = @(git -C $cleanupRoot grep -n -I -E '(^|[^0-9A-Za-z.])01[016789][- ]?[0-9]{3,4}[- ]?[0-9]{4}([^0-9A-Za-z.]|$)' -- . 2>$null)
if ($phoneHits.Count -ne 0) { throw "mobile-number candidate remains: $($phoneHits -join '; ')" }
$emailPattern = '[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}'
$emailHits = @(git -C $cleanupRoot grep -n -I -E $emailPattern -- . 2>$null)
$emailViolations = @($emailHits | Where-Object {
    $line = $_
    $vendor = $line.StartsWith('Engine/External/') -or $line.StartsWith('Client/Public/Network/Backend/json.hpp:') -or $line.StartsWith('Server/Private/Data/ThirdParty/json.hpp:')
    $knownTest = $line -match 'test@test\.com|a@test\.com|b@test\.com|a@b\.com|dev@winters\.local'
    -not ($vendor -or $knownTest)
})
if ($emailViolations.Count -ne 0) { throw "unreviewed email remains: $($emailViolations -join '; ')" }
if ($newPublicText -match $emailPattern) { throw 'email address remains in new public files' }
$secretPattern = 'AKIA[0-9A-Z]{16}|ASIA[0-9A-Z]{16}|ghp_[A-Za-z0-9]{36}|github_pat_[A-Za-z0-9_]{20,}|-----BEGIN (RSA |EC |OPENSSH )?PRIVATE KEY-----'
$secretHits = @(git -C $cleanupRoot grep -n -I -E $secretPattern -- . 2>$null)
if ($secretHits.Count -ne 0) { throw "high-signal secret candidate remains: $($secretHits -join '; ')" }
if ($newPublicText -match $secretPattern) { throw 'high-signal secret candidate remains in new public files' }
$sensitiveFiles = @(git -C $cleanupRoot ls-files -- '.env' '*.env' '*.pem' '*.key' '*.p12' '*.pfx' 'id_rsa' 'id_ed25519')
if ($sensitiveFiles.Count -ne 0) { throw "tracked credential-like file remains: $($sensitiveFiles -join ', ')" }

# 6. no new broken Markdown links and no references to removed roots
$linkAfterLines = @(& $python (Join-Path $cleanupRoot '.toolkit\compass-validator\validator.py') --root $cleanupRoot --json)
$linkAfterExit = $LASTEXITCODE
if ($linkAfterExit -notin @(0, 1)) { throw "link after validator execution failed: $linkAfterExit" }
$linkAfterText = $linkAfterLines -join [Environment]::NewLine
$linkAfterJson = $linkAfterText | ConvertFrom-Json
if ($null -eq $linkAfterJson.all_md_broken_links) { throw 'link after JSON missing all_md_broken_links' }
$linkAfterPath = Join-Path $archiveRoot 'manifest\links-after.json'
$linkAfterText | Set-Content -LiteralPath $linkAfterPath -Encoding UTF8
@{
    exit_code = $linkAfterExit
    json_parsed = $true
    existing_broken_link_count = @($linkAfterJson.all_md_broken_links).Count
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $archiveRoot 'manifest\validator-after-status.json') -Encoding UTF8
$linksBefore = Get-Content -LiteralPath (Join-Path $archiveRoot 'manifest\links-before.json') -Raw | ConvertFrom-Json
$linksAfter = Get-Content -LiteralPath $linkAfterPath -Raw | ConvertFrom-Json
$beforeKeys = @($linksBefore.all_md_broken_links | ForEach-Object { "$($_.file)|$($_.link)" })
$afterKeys = @($linksAfter.all_md_broken_links | ForEach-Object { "$($_.file)|$($_.link)" })
$newBroken = @($afterKeys | Where-Object { $_ -notin $beforeKeys })
if ($newBroken.Count -ne 0) { throw "new broken Markdown links: $($newBroken -join '; ')" }
$removedRefPattern = '\.md/(이력서|interview|engines)/|\.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS\.md|docs/portfolio_link_sheet\.pdf'
$removedRefs = @(git -C $cleanupRoot grep -n -I -E $removedRefPattern -- . ':(exclude).gitignore' 2>$null)
if ($removedRefs.Count -ne 0) { throw "surviving references to removed assets: $($removedRefs -join '; ')" }

# 7. ignore contract and clone contract
$mustIgnore = @(
    '.md/이력서/sample.md', '.md/interview/sample.md', '.md/engines/sample.md',
    '.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md',
    'Replay/sample.wrpl', 'Replay/AITrace/sample.jsonl', 'Profiles/sample.json', 'tmp/sample.tmp',
    'profiler.json', 'BreakPoint/sample.xml', 'final_state.bin', 'output/sample.pdf',
    'docs/portfolio_link_sheet.pdf', 'limgrave_showcase_failures.txt', '.md/build/release-replay-capture/sample.bin'
)
foreach ($path in $mustIgnore) {
    git -C $cleanupRoot check-ignore -q --no-index -- $path
    if ($LASTEXITCODE -ne 0) { throw "expected ignored path is exposed: $path" }
}
foreach ($path in @('Tools/Bin/flatc.exe','Client/Bin/Resource/Config/Practice/attack_speed_tuning.json','Client/Bin/Resource/Config/Practice/practice_balance_overrides.json')) {
    git -C $cleanupRoot check-ignore -q --no-index -- $path
    if ($LASTEXITCODE -eq 0) { throw "required clone/runtime input became ignored: $path" }
}
powershell -ExecutionPolicy Bypass -File (Join-Path $cleanupRoot 'Tools\VerifyPullRepro.ps1') -RequireTracked
if ($LASTEXITCODE -ne 0) { throw 'VerifyPullRepro failed' }
~~~

### 3-1. cleanup branch commit·비강제 push·remote 검증

위 §3 게이트가 모두 통과한 같은 PowerShell 프로세스에서만 실행한다. 2-7의 파일 단위 `git rm`이 145개 삭제를 이미 stage하므로 여기서는 남아 있는 문서·ignore·README·clone 검증 도구 1건만 explicit add한다. 이후 unstaged 0과 staged deletion 145를 각각 검증한다. remote cleanup branch가 이미 있거나 remote main이 audited base에서 이동했으면 중단한다. `main` merge/push 명령은 이 PLAN에 포함하지 않으며 사용자 최종 승인 뒤 별도 단계로만 수행한다.

~~~powershell
$stageSpec = @(
    '.gitignore', 'README.md', '.claude/gotchas.md', 'Tools/VerifyPullRepro.ps1',
    '.md/plan/ai/00_AI_PLAN_INDEX.md',
    '.md/plan/ai/17_NYPC_BATTLEFIELD_VS_LOL_BOT_GAP_ANALYSIS.md',
    '.md/plan/ai/18_EXTREME_BOT_MASTER_PLAN.md',
    '.md/guide/ML_MATH_FOUNDATIONS_GUIDE.md',
    '.md/process/GOAL_OPERATING_DOCTRINE.md'
)
git -C $cleanupRoot add -A -- $stageSpec
if ($LASTEXITCODE -ne 0) { throw 'cleanup explicit staging failed' }
if (@(git -C $cleanupRoot diff --name-only).Count -ne 0) { throw 'unstaged cleanup change remains' }
git -C $cleanupRoot diff --cached --check
if ($LASTEXITCODE -ne 0) { throw 'staged cleanup diff check failed' }
$stagedDeleteCount = @((git -c core.quotepath=false -C $cleanupRoot diff --cached --name-status) | Where-Object { $_.StartsWith("D`t") }).Count
if ($stagedDeleteCount -ne 145) { throw "staged deletion count drift: $stagedDeleteCount" }

$remoteMainBeforeLine = @(git -C $cleanupRoot ls-remote --heads origin 'refs/heads/main')
if ($LASTEXITCODE -ne 0 -or $remoteMainBeforeLine.Count -ne 1) { throw 'remote main lookup failed' }
$remoteMainBefore = ($remoteMainBeforeLine[0] -split '\s+')[0]
if ($remoteMainBefore -ne $baseCommit) { throw "remote main moved from audited base: $remoteMainBefore" }
$remoteCleanupBefore = @(git -C $cleanupRoot ls-remote --heads origin "refs/heads/$cleanupBranch")
if ($LASTEXITCODE -ne 0) { throw 'remote cleanup branch lookup failed' }
if ($remoteCleanupBefore.Count -ne 0) { throw 'remote cleanup branch already exists' }

git -C $cleanupRoot commit -m 'docs: publish Winters engine portfolio overview'
if ($LASTEXITCODE -ne 0) { throw 'cleanup commit failed' }
$cleanupCommit = (git -C $cleanupRoot rev-parse HEAD).Trim()
if ($cleanupCommit -eq $baseCommit) { throw 'cleanup commit did not advance HEAD' }
if (@(git -C $cleanupRoot status --porcelain).Count -ne 0) { throw 'cleanup worktree dirty after commit' }

git -C $cleanupRoot push origin "HEAD:refs/heads/$cleanupBranch"
if ($LASTEXITCODE -ne 0) { throw 'non-force cleanup branch push failed' }
$remoteCleanupAfterLine = @(git -C $cleanupRoot ls-remote --heads origin "refs/heads/$cleanupBranch")
if ($LASTEXITCODE -ne 0 -or $remoteCleanupAfterLine.Count -ne 1) { throw 'remote cleanup branch verification failed' }
$remoteCleanupAfter = ($remoteCleanupAfterLine[0] -split '\s+')[0]
if ($remoteCleanupAfter -ne $cleanupCommit) { throw 'remote cleanup branch SHA mismatch' }
$remoteMainAfterLine = @(git -C $cleanupRoot ls-remote --heads origin 'refs/heads/main')
if ($LASTEXITCODE -ne 0 -or $remoteMainAfterLine.Count -ne 1) { throw 'remote main post-push lookup failed' }
$remoteMainAfter = ($remoteMainAfterLine[0] -split '\s+')[0]
if ($remoteMainAfter -ne $remoteMainBefore) { throw 'remote main changed during cleanup branch push' }
@{
    cleanup_commit = $cleanupCommit
    remote_cleanup_sha = $remoteCleanupAfter
    remote_main_before = $remoteMainBefore
    remote_main_after = $remoteMainAfter
    force_push = $false
    main_updated = $false
} | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $archiveRoot 'manifest\publish-status.json') -Encoding UTF8
~~~

미검증:

- archive 복사·검증, 격리 worktree/branch 생성, 145파일 cleanup current-tree 제거와 cleanup branch commit/push는 완료했다. public main은 반영하지 않았다.
- Git history에 남은 개인 문서 제거. history rewrite와 force push 금지 때문에 current tree 정리 뒤에도 과거 commit에는 남는다.
- 공개 main push·기본 branch 반영은 미실행이다. cleanup branch는 `cc273ce30eae1cf44f49fd69da8bc9338214809f`로 비강제 push했고, `main`은 사용자 최종 승인 전 변경하지 않는다.
- local-newer winters_replay.gif가 공개 main 버전보다 실제로 나은지 시각 판정.
- 63.553GiB 로컬 생성물 삭제 뒤 전체 build/smoke. 이번 slice에서는 삭제하지 않는다.

확인 필요:

- 사용자 확정: 이력서·면접·개인정보와 그 밖의 지원 자산을 archive한 뒤 audited tracked 제거안을 cleanup branch에 적용한다.
- 사용자 확정: `.md/plan`, `.md/TODO`, 설계·연구 문서와 EldenRingClient/EldenRingEditor/LoLEditor는 이번 cleanup에서 유지한다.
- 사용자 확정: 한국어 중심 README 완성본을 cleanup branch에 commit·push해 먼저 제시한다. force push와 history rewrite는 금지하며 `main` 반영은 별도 최종 승인을 기다린다.
- local-newer winters_replay.gif는 이번 cleanup에서 교체하지 않고 archive candidate로만 보존한다. 공개 GIF 11개는 audited origin/main blob을 유지한다.
- 로컬 DELETE_GENERATED 후보의 실제 삭제는 이번 cleanup branch 범위 밖이며 별도 사용자 확인이 필요하다.

## 서브 에이전트 비평

- 1차 read-only 비평: FAIL, P0 0 / P1 8 / P2 4.
- 1차 disposition:

| 심각도 | 지적 | 처분 | 반영 |
|---|---|---|---|
| P1 | 공개 PDF의 이름·전화·구 이메일·5인 오표기 | 수용 | PDF를 MOVE_EXTERNAL/145-file 제거 목록에 넣고 README 링크 삭제, tracked PDF 0 게이트 추가 |
| P1 | origin/main에 없는 .gitignore anchor와 Replay/Profiles/tmp 재노출 | 수용 | origin/main 실제 마지막 anchor 아래 완전한 ignore 블록 추가, 대표 path check-ignore 게이트 추가 |
| P1 | Plan 및 제거 대상 문서의 surviving inbound links | 수용 | Plan 39파일 KEEP, interview+engines를 함께 archive, surviving consumer 6건 exact 교체 |
| P1 | README/gotchas의 dev-only 링크, fence, AWS topology 불일치 | 수용 | dev-only 원장 링크 제거, 4-tilde 외부 fence, AWS 문구 제거 |
| P1 | dirty byte-identical 검증 부재 | 수용 | PLAN/RESULT 제외 path/state/bytes/SHA-256 + worktree/index diff hash before/after 게이트 추가 |
| P1 | archive/worktree 절차가 실행 불가능 | 수용 | collision/base/branch preflight, 706-file manifest copy, source 재해시, marker, 10GiB headroom 고정 |
| P1 | docs 파일 나열만으로 blob 보존 주장 | 수용 | PDF 분리 후 GIF 11개에 대해 base diff 0 + media count 11 게이트 추가 |
| P1 | 전체 scope 분류 누락·혼재 | 수용 | current physical/HEAD/origin-main scope 열과 모든 root·.md top-level 항목 추가 |
| P2 | limgrave_showcase_failures.txt 누락 | 수용 | generated/ignore 목록에 추가 |
| P2 | free-space 감소량 예측 부정확 | 수용 | exact 감소 주장을 폐기하고 archive bytes + 완료 후 10GiB headroom으로 교체 |
| P2 | EngineSDK/bin·lib 재생성/consumer gate 부재 | 수용 | 별도 삭제 세션에서 UpdateLib.bat + 소비 target build 필수로 고정 |
| P2 | VerifyPullRepro의 제한된 범위 | 수용 | change whitelist·link·PII·PDF·secret·media blob·ignore 게이트 별도 추가 |
| delta P1 | 원본 dirty에 기존 trailing whitespace가 있어 absolute diff-check가 확정 실패 | 수용 | 원본 absolute diff-check 삭제, byte manifest + worktree/index diff before/after 동일성으로 판정. cleanup worktree diff-check는 유지 |

- 최종 delta read-only 재비평: PASS, P0 0 / P1 0 / P2 1.
- 잔존 P2 disposition: validator/native helper의 preflight fail-fast 보강은 수용한 후속 운영 개선이다. 현재 지정 Python·validator의 존재와 실행은 실제 확인됐고, 최종 JSON/link gate가 실패를 잡으므로 이번 plan-review 통과를 막지 않는다. 실행 세션 RESULT에는 helper exit/JSON parse 결과를 반드시 기록한다.
- 실행 preflight 실측: validator는 유효 JSON과 기존 broken-link 기준선을 출력했지만 기존 링크 때문에 exit 1을 반환했다. archive payload 복사와 tracked 제거 전에 자동 중단됐고, 생성된 clean worktree/branch와 manifest 2파일은 검증 후 제거했다.
- 실행 delta 수용: baseline validator는 exit 0/1을 허용하되 JSON parse와 `all_md_broken_links` 필드를 필수로 검증하고, exit/count를 manifest에 기록한다. 실행 오류 exit 2 이상은 즉시 중단한다.
- 사용자 범위 delta: 한국어 중심 README, PLAN/TODO/설계·연구 KEEP, 이력서 폴더 밖 면접 자료와 개인정보 자산 MOVE_EXTERNAL, cleanup branch 선공개 후 main 별도 승인을 확정했다.
- 사용자 범위 delta 1차 재비평: FAIL, P0 0 / P1 3 / P2 1.

| 심각도 | 지적 | 처분 | 반영 |
|---|---|---|---|
| P1 | `.md/guide/WINTERS_ENGINE_INTERVIEW_SESSIONS.md` 누락 | 수용 | current+origin 이중 archive와 tracked 제거에 추가, 제거 145파일 및 706파일 게이트로 갱신. 당시 Git blob 기반 bytes는 후속 Windows checkout 실측으로 교정 |
| P1 | final validator의 exit/schema/status 검증 누락 | 수용 | before와 같은 exit 0/1 허용·2+ 중단·JSON 필드 assert·status manifest를 after에도 추가 |
| P1 | cleanup branch stage/commit/push/remote 검증 부재 | 수용 | explicit stage allowlist, commit, remote branch 부재, non-force push, branch SHA 일치, main SHA 불변 게이트 추가 |
| P2 | verified rollback 뒤 동일 PLAN 재시도와 일반 금지 규칙 모순 | 수용 | payload/marker 전 실패 + 생성 좌표 전수 제거·부재 검증 시 1회 재시도 예외 명문화 |

- 사용자 범위 delta 2차 재비평: FAIL, 기존 P1/P2 처분은 확인됐으나 새 P1 1건.

| 심각도 | 지적 | 처분 | 반영 |
|---|---|---|---|
| P1 | Windows PowerShell 5.1에 `[System.IO.Path]::GetRelativePath`가 없어 manifest 생성 불가 | 수용 | 절대 root prefix를 검증한 뒤 `Substring`으로 상대경로를 만드는 `Get-RelativePathUnderRoot`로 두 호출 교체, 실제 PS5.1에서 561/145/706 및 bytes 재산출 |

- 사용자 범위 delta 3차 재비평: PASS, P0 0 / P1 0 / P2 1(non-blocking). 실제 Windows PowerShell Desktop 5.1 / CLR4에서 contained path 변환과 sibling escape 거부, GetRelativePath 잔존 0, 561/145/706 inventory를 확인했다. 당시 origin bytes는 Git blob 크기였으며 후속 Windows checkout 실측으로 교정했다.
- 잔존 P2 disposition: 일부 native git helper의 개별 exit-code fail-fast를 더 세분화할 수 있으나 현재 명령의 실제 실행 성공과 manifest/diff/count/remote SHA 게이트가 실패를 검출하므로 이번 실행을 막지 않는다. RESULT에 각 주요 helper/validator/push exit와 산출물 parse 결과를 기록한다.
- 실행 preflight 2차 실측: `Get-ArchiveManifest`의 `[ordered]` dictionary 706행 생성까지 성공했지만 PowerShell 5.1 `Measure-Object bytes`가 dictionary key를 property로 읽지 못해 payload 전 중단됐다. manifest 4파일과 clean worktree/branch를 정확히 검증·제거해 archive/worktree/branch 잔재 0을 확인했다.
- 실행 delta 2차 수용: manifest 각 행을 `[pscustomobject][ordered]`로 고정해 `bytes` property와 JSON key order를 동시에 보장한다. pre-payload 재시도는 원인 기록·좌표 전수 제거·독립 delta 비평 P0/P1 0을 매회 요구하도록 일반화했다.
- manifest object 수정 delta 재비평: PASS, P0 0 / P1 0 / P2 1(non-blocking). 실제 PS5.1에서 PSCustomObject·`Measure-Object bytes`·ordered JSON·source/destination 재측정 속성 유지와 로컬/remote 잔재 0을 확인했다.
- 실행 preflight 3차 실측: 706파일 수는 일치했지만 물리 source 합계가 Git blob 기반 예측보다 38,245 bytes 커서 payload 전 중단됐다. current 561파일은 20,161,838,408 bytes로 안정됐고, origin/main 145파일은 Git blob 56,230,275 bytes가 Windows checkout CRLF 정규화 뒤 56,268,520 physical bytes가 됨을 격리 worktree에서 전수 합산했다. manifest 4파일과 clean worktree/branch 제거 뒤 잔재 0을 확인했다.
- 실행 delta 3차 수용: archive 계약은 복사할 물리 source 기준 706파일·20,218,106,928 bytes로 고정하고, Git blob bytes와 checkout expansion 38,245 bytes를 별도 근거로 기록한다.
- Windows checkout physical-byte 수정 delta 재비평: PASS, P0 0 / P1 0 / P2 1(non-blocking). blob/checkout/expansion과 모든 archive·free-space·destination 게이트의 physical bytes 일치를 확인했다.
- 실행 검증 1차 실측: 제거 대상 surviving reference 검사가 `.gitignore`의 private-path 차단 규칙 5건을 실제 문서 참조로 오인해 중단됐다. `git grep -- . ':(exclude).gitignore'`를 같은 tree에서 시험해 실제 content hit 0을 확인하고 PLAN에 반영했다.
- 실행 검증 delta 재비평: FAIL, P0 0 / P1 2 / P2 1(non-blocking). `.gitignore` 제외 수정은 통과했으나 clone contract와 공개 설명의 tracked Practice config 2개 모순을 발견했다.

| 심각도 | 지적 | 처분 | 반영 |
|---|---|---|---|
| P1 | `Tools/VerifyPullRepro.ps1 -RequireTracked`가 `Client/Bin/Resource` tracked 0개를 요구해 의도적으로 추적한 Practice config 2개에서 확정 실패 | 수용 | 2개 exact-set을 반드시 요구하고 그 외 runtime resource는 거부하는 계약으로 교체, tool 파일을 change/stage allowlist에 추가 |
| P1 | README와 링크된 clone report가 runtime resource 전부 제외로 표현해 실제 2개 config와 모순 | 수용 | README를 대용량 asset corpus 제외 + authored config JSON 2개 예외로 명시하고, stale dated clone report 링크는 공개 README에서 제거 |

- exact-set/README delta 독립 재비평: PASS, P0 0 / P1 0 / P2 2(non-blocking). exact-set을 메모리상 적용한 `VerifyPullRepro.ps1 -RequireTracked` PASS, 두 JSON non-ignored/일반 runtime asset ignored, README 설명·stale report 링크 제거, change/stage allowlist, remote main/cleanup branch 상태를 확인했다.
- 잔존 P2 disposition: 2-7 선행 절 표기를 `2-3~2-6a`로 교정했다. native Git helper별 exit-code 세분화는 기존 manifest/count/diff/remote SHA 게이트가 실패를 검출하므로 후속 운영 개선으로 유지한다.
- 실행 publish 1차 실측: 145개 삭제는 2-7의 파일 단위 `git rm`으로 이미 stage됐지만, publish `git add -A`가 현재 tree에 없는 삭제 root pathspec을 다시 받아 fatal로 중단됐다. HEAD는 audited base, remote cleanup branch 0, commit/push 0을 확인했다.
- 실행 publish delta 수용: `$stageSpec`은 실제 남아 있는 수정/추가 9개만 explicit add하고, 삭제는 기존 staged 145개 count gate로 독립 확인한다.
- publish stage delta 독립 재비평: PASS, P0 0 / P1 0 / P2 2(non-blocking). staged deletion 145, unstaged tracked 7 + untracked 2가 stageSpec 9개와 정확히 일치하고 dry-run add·diff-check·VerifyPullRepro·local/remote 좌표를 확인했다.
- 잔존 P2 disposition: 미검증 절의 실행 상태를 실제 완료 상태로 교정했다. native Git helper별 fail-fast 세분화는 후속 운영 개선으로 유지한다.
- 실행 publish 2차 실측: explicit stage는 9개와 145 deletion을 정확히 만들었지만 staged `diff --check`가 `.claude/gotchas.md`의 EOF blank line 1건을 검출해 commit/push 전에 중단됐다. HEAD base와 remote cleanup branch 0을 재확인했다.
- 실행 publish delta 2차 수용: PLAN의 gotchas 새 파일 본문과 실제 파일에서 마지막 불필요한 빈 줄 1개를 제거한다.
- EOF whitespace delta 독립 재비평: PASS, P0 0 / P1 0 / P2 1(non-blocking). PLAN/actual gotchas 64줄·19,337 bytes·SHA-256 일치, EOF newline 1개, working-tree/HEAD diff-check PASS와 재-stage 대상 1개를 확인했다.
- 상태: 독립 비평 게이트 PASS. 수용 또는 보류 P0/P1 잔존 0.
- 최종 실행: 전체 §3 게이트를 재실행한 같은 프로세스에서 commit `cc273ce30eae1cf44f49fd69da8bc9338214809f` 생성·비강제 push, remote cleanup SHA 일치, remote main `44f805cf25e6826aab5c84187b194a4ced082c4f` 불변, cleanup worktree clean을 확인했다.
- 통과선: 수용 또는 보류 P0/P1 잔존 0.
