# 2026-07-25 잔여 레거시·루트 직속 전수 처분 인수인계서 (차기 세션용)

```text
Session - Wave 1·2 + GenerateProjects 컷오버 완료 상태에서, 남은 루트 직속·필터 이질·레거시 의심 파일 34건을 전수 처분한다
좌표: 없음 (직전 세션 연속 작업) · 축: C8
관련: 2026-07-25_GENERATE_PROJECTS_PLAN.md(직전 완료) · 2026-07-25_WAVE2_PHYSICAL_RESTRUCTURE_RESULT.md · 2026-07-25_FOLDER_FILTERS_CMAKE_AUDIT.md
```

## 0. 이어받는 상태 (전부 미커밋 — 커밋 금지 아님, 단 병행 세션 정리 후 권장)

- **완료**: 물리 227건 재배치·include 807 재작성·filters 8개 미러·`GenerateProjects.bat` 컷오버(vcxproj 소스 목록 = 디스크 생성물)·GameSim PreBuild 게이트(`generate_projects.py --check`). 4구성 빌드 그린, LoLEditor 그린.
- **SimLab 기준 서명**: same-seed `74352FAEEFE73EE8` · seed+1 `217E665893198757` · **FAIL 3건(ChampionAI 콤보·YoneE·YasuoQ3)은 병행 세션 미커밋 GameSim 수정 귀책** — 이 서명(해시+FAIL 세트)이 변하지 않아야 한다.
- **병행 세션 주의**: 이 브랜치에 다른 세션의 미커밋 GameSim/리플레이 작업이 얹혀 있다. vcxproj/filters는 현재 이 세션 산출물이 최신. `.git\index.lock`이 남아 있으면 mtime 확인 후 스테일만 제거.
- 도구 정본: `Tools/BuildSystem/{generate_projects, sync_vcxproj_filters, rewrite_includes, apply_wave2_leg, gen_wave2_move_map}.py`

## 1. 처분 대상 34건 (실측 완료 — 3분기: 삭제/이동/정주 확정)

### A. 레거시 의심 — 참조 0 실증 후 삭제, 참조 있으면 정주 사유 기록 (사용자 "솔직히 다 레거시 같은데")

```text
Client\Private\Dev\SmokeLog.cpp + Client\Public\Dev\SmokeLog.h          (Dev 도메인 전체가 이 2파일)
Client\Private\GamePlay\Smoke\SchemaSmoke.cpp                            (구 필터 03. GamePlay\05. Smoke)
Client\Private\GamePlay\Smoke\SharedGameSimSmoke.cpp
```

판정법: 심볼·include·스크립트 참조 grep → 0이면 삭제(vcxproj는 재생성이 알아서 제거) / 참조가 살아 있으면(예: 스모크 하네스가 링크) 어디서 쓰는지 명시하고 존치. **Smoke 2종은 컴파일되고 있으므로 링커 심볼 소비자 확인 필수** — 함수가 어디서 불리는지까지 추적.

### B. 이동 후보 — 도메인 폴더로 하강 (Wave 2에서 R2 보호로 보류된 것들)

```text
Client\Private\DynamicCamera.cpp + Public\DynamicCamera.h    -> 제안: GameObject\Camera\ (구 필터 02. GameObject\00. DynamicCamera)
Client\Public\ClientShell\ClientShellTypes.h 등 ClientShell 7 -> 물리 이미 ClientShell\ 도메인 - 정주 확정이 맞음 (구 필터 "10. Shell" 이름 차이였을 뿐)
Server\Private\Backend\ReplayUploadQueue.{cpp,h}              -> 물리 Backend\ 정주 확정 (구 필터 Game\Replay는 논리 그룹)
Engine\Private\Timer_Manager.cpp                              -> 제안: Private\Core\ (페어 Public\Core\Timer_Manager.h와 정합)
                                                                 ⚠이동 시 cmake/WintersWorkspaceMap.cmake:123의 REMOVE_ITEM 경로도 갱신
```

### C. 정주 확정 — 이동 금지, 처분 기록만 (루트가 관례이거나 계약)

```text
Client/Server의 main.cpp, Client GameApp.{cpp,h}, Defines.h            (진입점·전역 정의 - 루트 관례)
Engine_Defines/Enum/Function/Macro/Struct/Typedef.h, WintersCore.h,
WintersPCH.h(+Private WintersPCH.cpp - vcxproj PCH 설정이 경로 참조), GameInstance.cpp, WintersEngine.cpp
Engine Framework\CEngineApp.{cpp,h}, Platform\CInput.cpp               (이미 도메인 폴더 정주)
```

전체 원장: `.md/plan/2026-07-25_wave2_curation_snapshot/dispositions.tsv` (R2a 12 + R2b 18행).

## 2. 필수 파이프라인 (이 세션에서 실증된 순서 그대로)

```text
1) dated 계획서 작성 -> 서브 에이전트 비평 §0 게이트 (P0/P1 잔존 0까지) - .md/계획서작성규칙.md
2) 삭제: 참조 grep 실증 -> 파일 삭제 -> GenerateProjects.bat (등록 자동 소멸)
3) 이동: git mv -> include 참조 재작성(rewrite_includes.py 참고 - 소량이면 수동 grep 치환)
   -> ⚠generate_projects.py의 BORROWS/METADATA_RULES에 옮긴 경로가 있으면 테이블 갱신(예: SkillDispatchSystem 메타데이터 패턴)
   -> GenerateProjects.bat
4) 게이트: python Tools/BuildSystem/generate_projects.py --check 0건
   -> msbuild Winters.sln /m:1 Debug·Release x64 (VS Developer 셸) -> SimLab 서명 대조(§0 기준)
5) 문서: 처분 결과를 본 문서 밑에 추기, RESULT 규칙 준수
```

## 3. 이 세션에서 실증된 함정 (재발 방지)

- PreBuildEvent 멀티라인은 **마지막 명령 errorlevel만** 게이트 — 명령 추가 시 `if %errorlevel% neq 0 exit /b %errorlevel%` 독립 줄 필수 (gotchas 2026-07-25).
- **빈 XML 요소는 기능이다**: lua 아이템의 빈 `<ForcedIncludeFiles>`=PCH 상속 해제. per-file 설정은 `METADATA_RULES`가 유일 권위 — VS 속성창 편집은 재생성 시 소멸.
- Engine Public 헤더를 옮기면 `WINTERS_SDK_PURGE=1`로 UpdateLib 재실행 필수 — 아니면 EngineSDK 스테일 사본이 재작성 누락을 은폐(거짓 그린).
- Engine의 `Public\ECS·Core·Sound` 도메인은 include-루트 계약이라 **동결** — 이번 스윕에서도 건드리지 않는다.
- devenv 열려 있으면 vcxproj 재생성 후 Reload 안내. git index.lock은 mtime으로 스테일 판정 후에만 제거.

## 4. 확인 필요 (사용자 결정)

- A군 4파일의 삭제/존치 최종 확정 (참조 실증 결과 제시 후)
- B군 DynamicCamera 타깃 폴더명 (GameObject\Camera vs Camera 단독 도메인)
- 커밋 시점·메시지 분리 전략 (이 세션 산출물 + 병행 세션 작업이 워킹트리에 혼재)

## 5. 처분 결과 (2026-07-26 실행 완료 — 추기)

본 인수인계서는 **집행 완료**되었다. 계획/결과 정본: `2026-07-26_LEGACY_ROOT_SWEEP_PLAN.md`(비평
게이트 2라운드, P0/P1 잔존 0) · `2026-07-26_LEGACY_ROOT_SWEEP_RESULT.md`.

- A군: **"솔직히 다 레거시" 가설은 4건 중 1건만 참**. SmokeLog 존치(14파일 102콜 live),
  SchemaSmoke 존치(FlatBuffers 와이어 핀 4건 유일본 — 03_SCHEMA_FLATBUFFERS.md §8 의도 박제),
  SharedGameSimSmoke **삭제**(외부 심볼 0·호출자 0, 유일 검증 6건은 컴포넌트 헤더 3곳으로 이관).
- B군: DynamicCamera → `GameObject/Camera/` 이동(include 8줄 재작성), Timer_Manager.cpp →
  `Private/Core/` 이동(WintersWorkspaceMap.cmake:123 갱신). ClientShell·ReplayUploadQueue는
  §1-B 판정대로 정주 확정.
- C군: 전 항목 정주 확정 기록.
- 게이트: GenerateProjects 재생성·`--check` 0건 · sln Debug/Release x64 그린(/m:1) · **SimLab 서명
  비트 동일**(`74352FAEEFE73EE8` / `217E665893198757` / FAIL 3건 동일 세트).
- 미결(사용자): A군 사후 최종 확정 · 커밋 전략(세션 커밋 없음 — git 스테이징 상태로 인계).
```
