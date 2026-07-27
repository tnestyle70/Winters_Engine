# 2026-07-25 WintersGenerateProjects 계획서 — vcxproj 소스 목록의 디스크 생성 (UE GenerateProjectFiles 축소 재현)

```text
Session - vcxproj의 ClCompile/ClInclude/None ItemGroup을 물리 트리 스캔으로 생성해 "파일 등록" 개념을 제거
좌표: 신규 좌표 후보 · 축: C8 검증이 병목
관련: 2026-07-25_FOLDER_FILTERS_CMAKE_MIRROR_PLAN.md (Wave 1) · 2026-07-25_WAVE2_PHYSICAL_RESTRUCTURE_RESULT.md (Wave 2 완주)
```

## 1. 결정 기록

```text
① 문제·제약: 필터는 생성물이 됐지만 vcxproj 소스 목록은 여전히 수기 등록이다. 등록 구멍 4건이 실측됐고(오늘 수복),
   --check 게이트는 사후 검출만 한다 — 등록이라는 수작업 자체가 남아 있는 한 구멍은 계속 생긴다.
② 순진한 해법의 실패: (a) CMake로 전면 이관 — 레거시 8 vcxproj의 빌드 설정(빌드 이벤트·SDK 배포 체인·프로젝트별 옵션)을
   전부 CMake로 재기술해야 하고 컴파스의 "vcxproj=레거시 빌드 정본" 규칙과 충돌. (b) file glob를 vcxproj에 직접(<ClCompile Include="..\Private\**\*.cpp">)
   — MSBuild 와일드카드는 VS IDE에서 파일 추가 시 전개·파괴되는 함정이 알려져 있고 per-file 메타데이터(lua PCH 제외 등)를 못 싣는다.
③ 메커니즘: 기존 sync 도구를 승격 — 프로젝트별 {스캔 루트, 차입 목록, per-file 메타데이터 규칙}으로 vcxproj의 소스 ItemGroup만
   재생성(나머지 섹션은 바이트 보존), 이어서 filters 재생성. 진입점 = 레포 루트 GenerateProjects.bat. 상세는 §2 계약.
④ 대조: UE UBT는 컴파일 설정까지 Build.cs에서 소유하고 vcxproj는 UBT 호출 셸이다 — Winters는 실컴파일 vcxproj를 유지하고
   목록만 생성(설정은 수기 템플릿 존치). premake/Sharpmake의 "설정은 스크립트, 목록은 glob" 분할과 동형.
⑤ 대가: per-file 메타데이터가 도구의 규칙 테이블로 이동 — VS에서 파일 우클릭으로 개별 설정을 바꾸면 다음 생성 때 사라진다
   (규칙 테이블에 넣어야 지속). 스캔 루트 밖 차입은 여전히 명시 목록. 틀리게 되는 때: per-file 설정이 흔해지는 프로젝트가 되면
   규칙 테이블이 제2의 수기 지도로 퇴화한다 — 현재 실측 특례는 소수(lua PCH 제외·tracy·구 ExcludedFromBuild)라 성립.
```

## 2. 반영해야 하는 코드 — 도구 계약 (본문 = Tools/BuildSystem/generate_projects.py, Wave 2 선례의 파일-정본 방식)

```text
C1. 생성 대상 = 소스 ItemGroup만: 기존 vcxproj에서 ClCompile/ClInclude/None을 포함한 ItemGroup 블록들을 식별해 그 자리에
    재생성 블록을 삽입하고, 그 외 전 섹션(PropertyGroup·ItemDefinitionGroup·빌드 이벤트·ProjectConfigurations)은 바이트 보존.
C2. 목록 원천 = 디스크 스캔: sync_vcxproj_filters.py의 PROJECTS 테이블 재사용(스캔 루트·SKIP_DIRS) + 차입 목록(borrows) 신설
    (WintersAssetConverter의 Engine 차입 14, SimLab의 Server Generated 1, ReplayClientSmoke의 Client 3, Client/Server의 Shared\Network,
    Client의 EngineSDK FxLifeCycle.h 등 — 부트스트랩 단계에서 현 vcxproj와 디스크 스캔의 차집합으로 기계 추출).
C3. per-file 메타데이터 = 규칙 테이블: (패턴 -> XML 메타데이터 블록). 부트스트랩 단계에서 현 vcxproj의 메타데이터 보유 아이템을
    전수 추출해 테이블 초기값으로 삼는다 (lua *.c -> PCH NotUsing+ForcedIncludeFiles 공백, TracyClientImpl 등).
C4. 확장자 매핑: .cpp/.c/.cc -> ClCompile, .h/.hpp/.inl -> ClInclude, 그 외 SRC_EXT -> None. 정렬 = 태그별 경로 소문자 사전순(결정론).
C5. 멱등·무변경 무기록: 생성 결과가 기존과 동일하면 쓰지 않는다 (타임스탬프 불변 -> MSBuild 증분 빌드 무영향).
C6. 게이트 승격: --check 모드는 "vcxproj 소스 목록 == 스캔+차입+규칙 재생성 결과"의 불일치를 실패로 보고 (기존 UNREGISTERED/STALE 대체).
    GameSim PreBuildEvent 배선은 그대로 재사용.
C7. 진입점: GenerateProjects.bat (루트) = python Tools/BuildSystem/generate_projects.py && sync_vcxproj_filters.py 순차 호출.
C8. 부트스트랩 검증(스위치 온 전 필수): 프로젝트별로 "현 vcxproj에서 규칙 추출 -> 재생성 -> 아이템 집합·메타데이터 diff 0" 라운드트립을
    통과한 프로젝트만 생성 모드로 전환. 순서 = Server -> GameSim -> Client -> EldenRingClient -> SimLab/ReplayClientSmoke/AssetConverter -> Engine.
```

## 3. 검증 — 예측

```text
예측:
- 라운드트립(C8) 후 git diff = vcxproj 무변경(집합 동일·서식만 정규화될 수 있음 — 서식 변화는 1회성 정규화로 허용, 이후 멱등).
- 스위치 온 후: 새 파일을 스캔 루트에 만들면 GenerateProjects.bat 한 번으로 등록+필터 완료, 잊으면 GameSim PreBuild가 빌드 실패.
- 4구성 빌드 그린 + SimLab 서명 불변(74352FAEEFE73EE8·FAIL 3건 세트 — 병행 세션 귀책분 포함 동일).
- 깨뜨릴 수 있는 것: per-file 메타데이터 누락 추출(C8 diff가 게이트) · ExcludedFromBuild 같은 조건부 메타데이터의 XML 재현 오차(동일 게이트) ·
  VS 열림 상태 리로드(기존 절차).
검증 명령: python Tools/BuildSystem/generate_projects.py --check · msbuild Winters.sln /m:1 Debug/Release x64 · SimLab.exe 서명 대조
미검증: .sln(수기 유지)과 CMake 측(현행 유지)은 본 계획 범위 밖.
확인 필요: 규칙 테이블을 도구 내 상수로 둘지 별도 JSON으로 뺄지(초안=도구 내 상수, 단순성 우선).
```

## 서브 에이전트 비평

1차 (독립 1명): P0 0 · P1 2 · P2 6 — **전건 수용**, 처분:

| # | 지적 | 처분 반영 |
|---|---|---|
| P1-1 | 게이트 배선 자기모순(새 스크립트인데 "배선 재사용") | (a)안 채택: generate_projects.py --check가 **자체 목록 검사 + filters 검사를 모두 수행**(sync 모듈 임포트), PreBuildEvent 마지막 줄을 generate_projects.py --check로 교체 — 단일 최종 명령이라 errorlevel 마스킹 없음 |
| P1-2 | 빈 요소 메타데이터가 기능 수행(lua .c의 빈 ForcedIncludeFiles=상속 해제)·Condition 속성·PCH Create 누락 | 메타데이터 모델 = (이름, Condition 속성, 원문 텍스트·빈 문자열 구분)의 순서 목록. C8 검증은 이미터와 **별도 파서 경로**의 의미 diff. 규칙 테이블에 WintersPCH.cpp=Create 명시 |
| P2-1 | 차입 실측 정정 | Engine 40(imgui 8+lua 32)·Client 2·Server 1·GameSim 0·AssetConverter 13·SimLab 1·ReplayClientSmoke 4(자기 소스 포함)·EldenRingClient 1(CMakeLists None). Engine\External은 스캔 루트 금지(imgui 예제 대량) |
| P2-2 | 단계 전환 중 게이트 혼재 위험 | **원자적 컷오버 채택**: 8개 전부 오프라인 라운드트립(C8) → 검증 0 확인 → 생성+배선 플립을 한 번에 |
| P2-3 | 주석 정책 부재 | 소스 ItemGroup 내부/사이 주석은 1회성 정규화에서 소멸, [Phase T] 제외 사유는 규칙 테이블의 파이썬 주석으로 이관 |
| P2-4 | FxLifeCycle 차입이 untracked SDK 산출물 | 차입을 추적 원본 `..\..\Engine\Public\FX\Asset\FxLifeCycle.h`로 리포인트(특례 제거). --check는 차입 실존 검사 수행(BORROW TARGET MISSING 진단) |
| P2-5 | apply_wave2_leg와 차입 테이블 충돌 | --check의 BORROW TARGET MISSING이 fail-loud 커버. 후속 이동 작업 시 차입 테이블 갱신 규칙을 본 계획에 명시 |
| P2-6 | "vcxproj 무변경" 예측 비현실(첫 생성=대규모 재정렬 diff) | §3 예측 정정: 첫 생성 = 8개 vcxproj 전면 재정렬 1회성 diff(집합 동일은 C8 의미 diff로 증명), 이후 멱등. 컷오버는 병행 vcxproj 편집이 없는 시점에 |

2차 델타 (구현물 검증, 독립 1명): **P0/P1 잔존 0 — 통과.** 실측 확인: P1-1 배선(단일 최종 명령+가드 보존) 정확, P1-2 빈 요소 보존(재생성 Engine lua 아이템 = 컷오버 전과 바이트 동일), 8개 vcxproj 유효 XML + 비소스 섹션 전부 생존, 신규 파일 E2E 성립(등록 잊으면 GameSim PreBuild가 Client 컴파일 전에 실패), 의미 diff = 의도 델타뿐(메타데이터 회귀 0·누락 0). P2 3건 처분: ① EOL 민감 비교 → 즉시 수용(load()에 filters 도구와 동일한 CRLF 정규화 반영), ② 게이트 범위(GameSim 미참조 프로젝트 단독 빌드 우회) → 수용-존치(sln·CI가 커버, Engine 단독 반복이 잦아지면 Engine PreBuild에 미러), ③ VS 개별 파일 설정이 재생성에서 소멸 → 설계 의도(METADATA_RULES가 유일 권위, 독스트링 명시)로 존치.

**게이트 판정: §0 통과선 충족. 컷오버 완료 상태 — GenerateProjects.bat 가동 중.**
