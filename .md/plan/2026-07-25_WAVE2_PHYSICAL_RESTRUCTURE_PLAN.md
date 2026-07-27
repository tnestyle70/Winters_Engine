# 2026-07-25 Wave 2 물리 대공사 계획서 — Engine/Client/Server 도메인 서브폴더 재구조화

```text
Session - 플랫 더미(pile) 폴더의 소스를 구 필터 큐레이션 유래 도메인 서브폴더로 물리 이동하고 include/vcxproj/filters를 기계 동기
좌표: 신규 좌표 후보 · 축: C8 검증이 병목
관련: 2026-07-25_FOLDER_FILTERS_CMAKE_MIRROR_PLAN.md (Wave 1, 적용 완료) · 감사 원장 2026-07-25_FOLDER_FILTERS_CMAKE_AUDIT.md
```

## 1. 결정 기록

```text
① 문제·제약: Wave 1로 필터=물리 미러가 됐지만 물리 트리 자체가 플랫 더미다 — Server\Private\Game 27파일·Client\Private\Scene 23·
   Client\Private\UI 17·Engine\Private\Renderer 16이 한 폴더에 평면 적재. GameSim(Systems\Damage\{h,cpp} 도메인 폴더)만 현업형.
   기계 생성 이동 후보 334건 (Engine 143·Client 131·Server 60).
② 순진한 해법의 실패: (a) 구 필터 경로를 문자 그대로 물리화 — 검수 실측 3결함: Session\Session\Session.h 자기중첩,
   Backend\Game\Replay 오재부모화(도메인 미발견 시 전체 경로 append 버그), 번호폴더 아티팩트(Timer\Manager 등).
   (b) 한 번에 334건 이동 — include 재작성 실패 시 원인 분리 불가.
③ 메커니즘: 이동 맵을 보정 규칙으로 재생성 → 프로젝트당 {git mv 일괄 + include 재작성 + vcxproj 경로 재작성 + filters 재생성 + Debug 빌드}를
   한 게이트로 묶어 Server → Client → Engine 순 진행. 상세 규칙은 §2.
④ 대조: UE/GameSim 관례 = 도메인 폴더에 h+cpp 페어 콜로케이션(폴더당 2~5파일 정상). 클래스당 폴더·자기중첩은 관례 밖 — 큐레이션
   번호폴더의 아티팩트로 판정하고 물리화에서 제거.
⑤ 대가: 334파일 git 히스토리가 rename으로 남고(follow 가능) 병행 세션·열린 VS와의 충돌 면적이 이동 기간 동안 최대화된다.
   include 재작성은 문자열 치환이라 주석/문서 내 경로 언급도 함께 바뀔 수 있다(치환 대상을 #include 라인으로 한정해 완화).
   틀리게 되는 때: 헤더 경로를 런타임 문자열로 참조하는 코드가 있을 때(리플렉션/도구 스크립트) — grep 게이트로 검출.
```

## 2. 이동 맵 보정 규칙 (gen_move_map.py v2)

원 규칙(v1): 물리 dir이 도메인 루트 1단뿐인 파일만, 구 필터 경로의 번호 제거 잔여 리프로 하강. v2 보정:

```text
R1. 연속 중복 세그먼트 붕괴: 타깃 경로에서 인접 세그먼트가 동명(대소문자 무시)이면 하나로 (Session\Session\Session.h -> Session\Session.h).
R2. 도메인 미발견 시 이동 제외: 파일의 물리 도메인 루트가 구 필터 경로 안에서 발견되지 않으면 skip하고 수동 검토 목록으로 (Backend 오재부모화 방지).
R3. 이동 제외 존 (include 계약 보호):
    - Engine\Include\*  (SDK 진입 헤더 — 경로가 곧 계약)
    - Engine\Public\ECS 루트 파일 + Engine\Public\Core 루트 파일 (Public\ECS·Public\Core\* 가 include-dir 루트라 bare include 존재
      + Shared/GameSim/Core/Ecs 어댑터·Check-SharedBoundary가 "ECS/..." 경로를 규칙으로 삼음 — Phase 7F 경계 접촉 금지)
    - Engine\Public\Sound (include dir 루트)
    - WintersPCH.h·Engine_*.h 루트 파일
R4. 노이즈 리프 흡수: 리프 세그먼트가 {Manager, Core}뿐이고 그 결과 폴더가 1파일이면 부모로 흡수 (Timer\Manager\Timer_Manager.h -> Timer\).
R5. h/cpp 페어 동행: 같은 베이스네임의 Private cpp와 Public h는 같은 리프 이름으로 이동 (페어 분리 금지).
```

## 3. 파이프라인 (프로젝트당 1게이트, Server → Client → Engine)

```text
P1. gen_move_map.py v2 재생성 → 이동 맵 TSV를 계획 산출물로 저장, 수동 검토 목록 0건 확인
P2. git mv 일괄 (스크립트 생성 배치)
P3. include 재작성 도구: 각 프로젝트의 실제 AdditionalIncludeDirectories를 모델로,
    #include "<root-relative>" 라인이 이동 헤더와 일치할 때만 신경로로 치환. 대상 = 레포 전체 *.h/*.cpp/*.inl (EngineSDK 제외 — 재생성물).
P4. vcxproj Include= 경로 재작성 (자기 프로젝트 + 차입 프로젝트: WintersAssetConverter·SimLab·ReplayClientSmoke)
P5. python Tools/BuildSystem/sync_vcxproj_filters.py (미러 재생성) + --check 0건
P6. msbuild Winters.sln /m:1 Debug x64 그린 → 다음 프로젝트
P7. (전 프로젝트 후) Release x64 + SimLab 결정론 + cmake --preset vs2022 + 스크립트 경로 참조 grep
    (UpdateLib.bat·Check-SharedBoundary.ps1·Tools\*.ps1·*.py에서 이동 경로 문자열 검색 0건)
```

## 4. 검증 — 예측

```text
예측:
- 이동은 컴파일 산출물 불변(코드 내용 무변경) -> Debug/Release 빌드 그린, SimLab 골든 해시 불변.
- 실패한다면 P3 include 재작성 누락이 최다 원인일 것 — 컴파일 에러 파일명이 곧 누락 지점 (게이트가 원인을 직접 가리킴).
- UpdateLib.bat *_Manager.h 퍼지 정책은 경로 무관(재귀 와일드카드)이라 이동에 불변.
- 깨뜨릴 수 있는 것: 헤더 경로 런타임 문자열 참조(P7 grep 게이트) · 병행 세션 파일 충돌(이동 직전 git status 재확인) ·
  열린 VS의 구경로 캐시(리로드 안내).
미검증: 인게임 스모크(코드 무변경이므로 빌드+SimLab로 갈음 — 인게임 게이트는 다음 정식 플레이 시).
확인 필요: R3 제외 존의 최종 목록(1차 실행에서 grep으로 bare include 실측 후 확정) · Engine ECS/Core 재배치는 별도 후속(범위 밖 선언).
```

## 서브 에이전트 비평

1차 패널 (독립 2명, 2026-07-25): **P0 2 · P1 7 · P2 8 — 실행 착수 금지, 계획 개정 필요.** 전문 = 세션 산출물(워크플로 wf_63dd9f5c). 핵심 확정 결함:

- **P0-1**: Server\Private\Game 형제 bare include 16회(`#include "GameRoomInternal.h"` 등)는 P3 스펙(root-relative 매칭)으로 재작성 불가 — MSVC quote-include 의미론(포함 파일 디렉터리 우선) 해소기를 도구에 넣거나 상호 include 형제 co-locate 규칙(R6) 필요. "이동 후 해소 불가 include 0건" 정적 검출을 실행 전 산출물로.
- **P0-2**: R2의 "수동 검토 목록 0건" 게이트는 정의상 달성 불가(Backend·ClientShell·루트 직속 28건 실측) — 3분기 처분(무이동 확정/신규 도메인 허용 목록/오재부모화 무이동)으로 재정의.
- **P1 요지**: EngineSDK 비퍼지 xcopy가 재작성 누락을 은폐(Engine 레그 전 `WINTERS_SDK_PURGE=1` + SDK 패리티 검사 필수) · CMake 소비자(LoLEditor/EldenRing) include 루트 미모델 · ReplayClientSmoke/LoLEditor 미컴파일 게이트 · R3×R5 페어 분리 충돌(동결은 페어 단위) · leaf==basename 76건 처분 미구현 · 신규 도구 본문 미기재(계획서 규칙 위반) · 구 큐레이션 pin 부재(Wave 1 커밋 전 스냅샷 정본화 필요).

**판정: 개정판(v2) 작성 → 델타 재비평 P0/P1 잔존 0 → 그 후에만 Server 레그 착수.**

## v2 개정 (2026-07-25, 1차 비평 전건 처분 — 사용자 실행 승인 후)

비평 17건 처분: P0 2·P1 7 전건 수용, P2 8 중 7 수용·1(devenv 종료 강제) 부분 수용(열림 허용 + 리로드 안내, vcxproj 재작성 직전 재확인).

```text
R2-v2 (3분기 확정): (a) 물리 도메인이 구 필터 경로에 없는 파일 = 무이동 확정 (Backend·ClientShell·Framework\CEngineApp·Platform\CInput 등)
      (b) 프로젝트 루트 직속 파일(main.cpp·GameApp·Defines·WintersCore.h 등 28건) = 전부 무이동 (신규 도메인 창설 금지 — 단순성 우선)
      (c) 게이트 문구 = "전 항목 처분 기록 완료" (0건 조건 폐기)
R5-v2 (페어 동결 우선): R3 동결 헤더의 짝 cpp도 동결 (CInput·CTimer·CTransform·Timer_Manager·JobSystem·WintersPCH·World·
      SpatialIndex·ConcealmentVolumeIndex·SystemScheduler·CommandBuffer/CCommandBuffer 예외테이블). 필터 갈린 페어 = Public h 경로가 정본.
R7 (페어 폴더 허용): leaf==basename이라도 h+cpp 페어(2파일+)가 그 폴더에 모이면 허용 — GameSim Systems\Recall 관례.
      결과 폴더가 1파일뿐이면 부모로 흡수. §1④ 정정: "자기중첩만 제거, 페어 폴더는 exemplar 관례로 허용".
R8 (FX 이원화 방지): Engine 구 필터 '03. Renderer\04. FX' 유래의 Renderer\FX\* 중간 세그먼트는 제거하고 물리 소속(Renderer\ 또는 FX\)을 따른다.
P3-v2 (include 재작성기 알고리즘): 이동 전 트리에서 각 #include "X"를 MSVC quote 의미론 [includer 디렉터리 → 프로젝트 include 루트 순]으로
      실해소 → 해소 대상이 이동 파일이면: 이동 후에도 같은 방식으로 해소되면 무변경, 아니면 include 루트 중 하나에서 해소되는
      최단 경로(레포루트 상대 포함)로 재작성. include 루트 모델 = 실측: Engine{Private,Public,Public\ECS,+Components,+Systems,Public\Sound,Include}
      Client/Server/GameSim/SimLab{레포루트,자기Public,Shared,EngineSDK\inc(≡Engine\Public 미러+Engine\Include 평면)}
      + CMake 타깃(LoLEditor·EldenRing*: 레포루트·자기Public·Engine\Public 직결). <> 형식·백슬래시 include도 스캔(실측 후 처리).
      실행 전 정적 게이트: "이동 후 해소 불가 include 0건".
P5.5 (Engine 레그 전용): WINTERS_SDK_PURGE=1 UpdateLib.bat 재실행 → EngineSDK\inc ↔ Engine\Public+Include 트리 패리티(구경로 잔존 0건) → 빌드.
P6-v2: 각 레그 게이트에 추가 — Client 레그: ReplayClientSmoke.vcxproj msbuild · P7: WintersLoLEditor cmake --build + Release /m:1 명시.
P7-v2 grep: 레포 전체 재귀(.git·out·EngineSDK 제외) *.ps1/*.py/*.bat/*.cmake/CMakeLists.txt에서 이동 맵 old 경로 전 행 0건.
골든 베이스라인: 이동 직전 SimLab 실측 = same-seed hash 74352FAEEFE73EE8 · seed+1 217E665893198757 · FAIL 3건(ChampionAI/YoneE/RankedVariant,
      병행 세션 귀책) — 이동 후 동일 서명(해시 2종 + 동일 FAIL 세트) 요구. 큐레이션 스냅샷 정본 = .md/plan/2026-07-25_wave2_curation_snapshot/.
도구 정본 = Tools/BuildSystem/{gen_wave2_move_map.py, rewrite_includes.py} (본문이 곧 §2 — 알고리즘은 위 P3-v2가 계약).
```
