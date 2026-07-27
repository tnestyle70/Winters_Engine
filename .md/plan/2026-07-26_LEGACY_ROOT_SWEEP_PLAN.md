# 2026-07-26 잔여 레거시·루트 직속 전수 처분 계획서

```text
Session - 핸드오프 34건 전수 처분: A군 실증 존치 2·삭제 1, B군 이동 2(DynamicCamera·Timer_Manager), C군 정주 기록
좌표: 없음 (2026-07-25 핸드오프 연속 작업) · 축: C8
관련: 2026-07-25_LEGACY_ROOT_SWEEP_HANDOFF.md · 2026-07-25_WAVE2_PHYSICAL_RESTRUCTURE_RESULT.md · 2026-07-25_GENERATE_PROJECTS_PLAN.md
```

## 1. 결정 기록

```text
① 문제·제약: 핸드오프 A군 4·B군 이동 후보·C군 정주 34건을 SimLab 서명(same-seed 74352FAEEFE73EE8 ·
   seed+1 217E665893198757 · FAIL 3건 세트) 불변 제약 안에서 처분. 순진하게 "전부 레거시 삭제"하면
   SmokeLog 소비자 14파일(호출 12·include-only 2) 102콜이 컴파일 붕괴 (실측).
② 순진한 해법의 실패: A군 일괄 삭제 — SmokeLog는 위 14파일이 live 사용(오늘 rg 전수), SchemaSmoke는
   .md/plan/sim/03_SCHEMA_FLATBUFFERS.md §8이 의도된 컴파일 타임 박제로 명시하고 5개 static_assert 중
   4개(Vec3 크기·CommandKind/EventKind 와이어 값 핀)가 레포 유일본.
③ 메커니즘: 참조 실증 3분기 — 존치 2(SmokeLog·SchemaSmoke, 사유 기록), 삭제 1(SharedGameSimSmoke:
   전 심볼 익명 네임스페이스·외부 소비자 0·유일 asserts 6건은 컴포넌트 헤더로 이관), 이동 2(git mv +
   include 8줄 재작성 + cmake 1줄), 등록 정리는 GenerateProjects.bat 재생성이 원자 처리.
④ 대조: UE는 dead code를 리뷰/모듈 단위로 지움. 여기선 vcxproj 소스 목록이 디스크 생성물(07-25 컷오버)
   이라 파일 삭제+재생성으로 등록 소멸이 자동 — 수동 vcxproj 편집 금지 규칙과 정합.
⑤ 대가: SharedGameSimSmoke의 "Sim2 API 강제 컴파일 체크" 즉시성 소실 — SimLab 런타임 커버리지가 상회.
   틀리게 되는 날 = SimLab이 sln 빌드에서 빠지는 날. (DeterministicTime 30Hz 핀 2건은 이관하지 않음 —
   SimLab 골든 해시가 동일 계약을 런타임 게이트)
```

처분 원장 (34건 전수 — 코드 변경은 §2, 나머지는 기록만):

```text
A-1 존치: Client/{Private,Public}/Dev/SmokeLog.{cpp,h} — 14파일 사용(DevSmoke::Log 102콜 12파일 +
    include-only 2: Scene_InGameRender.cpp:86·Scene_InGameMapNav.cpp:82). 소비자: Scene_InGame/
    Lifecycle/Input/Network/LocalSkills·Scene_Login·Scene_BanPick·Scene_CustomMode·InGameRosterSpawner·
    ClientNetwork·GameSessionClient·CommandSerializer. WINTERS_ERROR_HANDLING_POLICY.md:24가 스모크
    채널로 지정(no-op 재점화 정책은 별도 트랙).
A-2 존치: Client/Private/GamePlay/Smoke/SchemaSmoke.cpp — 링크 무기여가 설계 의도(전체 익명 NS),
    FlatBuffers 와이어 계약 컴파일 타임 핀 4건 유일본. 03_SCHEMA_FLATBUFFERS.md §8 "SchemaSmoke 박제".
A-3 삭제: Client/Private/GamePlay/Smoke/SharedGameSimSmoke.cpp — 외부 심볼 0(전체 익명 NS)·
    호출자 0(CompileSim2MilestonePaths 정의 1건이 유일 hit)·P8 레거시 테이블 삭제 계획(17_LEGACY_
    TABLE_DELETION_P8_PLAN.md:16)이 지우려는 CStatSystem 1-arg Execute 체인의 잔존 2콜러 중 1.
    유일 검증 6건(is_trivially_copyable/standard_layout × Stat/DamageRequest/SkillRank)은 §2로 이관.
B-1 이동: Client/{Private,Public}/DynamicCamera.{cpp,h} -> GameObject/Camera/ (신규 리프, 양측 미러).
    include 8줄 재작성(§2). generate_projects.py BORROWS/METADATA_RULES 해당 없음 (실측).
B-2 이동: Engine/Private/Timer_Manager.cpp -> Engine/Private/Core/ (페어 헤더 Public/Core와 정합).
    cmake/WintersWorkspaceMap.cmake:123 REMOVE_ITEM 경로 갱신(§2). 헤더 불이동 → SDK 퍼지 불요
    (UpdateLib.bat:39가 *_Manager.h를 SDK에서 원래 제거).
C   정주 확정(이동·삭제 금지, 기록만): Client/Server main.cpp · Client GameApp.{cpp,h} · Defines.h ·
    Engine_Defines/Enum/Function/Macro/Struct/Typedef.h · WintersCore.h · WintersPCH.h(+Private .cpp,
    vcxproj PCH 설정이 경로 참조) · GameInstance.cpp · WintersEngine.cpp · Framework/CEngineApp.{cpp,h} ·
    Platform/CInput.cpp · ClientShell 7종(물리 도메인 정주 완료) · Server Backend/ReplayUploadQueue.{cpp,h}.
```

## 2. 반영해야 하는 코드

### 2-0. 파일 이동·삭제 명령 (레포 루트, PowerShell, 순서 고정)

```text
git rm Client/Private/GamePlay/Smoke/SharedGameSimSmoke.cpp
New-Item -ItemType Directory -Force Client/Public/GameObject/Camera
New-Item -ItemType Directory -Force Client/Private/GameObject/Camera
git mv Client/Public/DynamicCamera.h  Client/Public/GameObject/Camera/DynamicCamera.h
git mv Client/Private/DynamicCamera.cpp Client/Private/GameObject/Camera/DynamicCamera.cpp
git mv Engine/Private/Timer_Manager.cpp Engine/Private/Core/Timer_Manager.cpp
```

### 2-1. C:/Users/user/Desktop/Winters/Shared/GameSim/Components/StatComponent.h

기존 코드:

```cpp
#include <cstddef>
```

아래에 추가:

```cpp
#include <type_traits>
```

기존 코드:

```cpp
static_assert(offsetof(StatComponent, bDirty) == 144u);
```

아래에 추가:

```cpp
static_assert(std::is_trivially_copyable_v<StatComponent>);
static_assert(std::is_standard_layout_v<StatComponent>);
```

### 2-2. C:/Users/user/Desktop/Winters/Shared/GameSim/Components/DamageRequestComponent.h

기존 코드:

```cpp
#include "Shared/GameSim/Definitions/DamageTypes.h"
```

아래에 추가:

```cpp

#include <type_traits>
```

기존 코드:

```cpp
using DamageRequestComponent = DamageRequest;
```

아래에 추가:

```cpp

static_assert(std::is_trivially_copyable_v<DamageRequest>);
static_assert(std::is_standard_layout_v<DamageRequest>);
```

### 2-3. C:/Users/user/Desktop/Winters/Shared/GameSim/Components/SkillRankComponent.h

기존 코드:

```cpp
#include "WintersTypes.h"
```

아래에 추가:

```cpp

#include <type_traits>
```

기존 코드:

```cpp
    u8_t pointsAvailable = 0;
};
```

아래에 추가:

```cpp

static_assert(std::is_trivially_copyable_v<SkillRankComponent>);
static_assert(std::is_standard_layout_v<SkillRankComponent>);
```

### 2-4. include 재작성 8줄 — 전 파일 동일 치환

아래로 교체 (각 파일에서 유일 출현):

```cpp
#include "DynamicCamera.h"
```

교체본:

```cpp
#include "GameObject/Camera/DynamicCamera.h"
```

대상 (실측 라인):

```text
Client/Private/GameObject/Camera/DynamicCamera.cpp:3   (이동 후 자기 헤더 — Public 루트 상대 관례,
                                                        FxSystem.cpp:1 선례)
Client/Private/GameObject/FX/FxMeshSystem.cpp:6
Client/Private/GamePlay/Systems/Input/InputSystem.cpp:10
Client/Private/GameObject/FX/FxBeamSystem.cpp:11
Client/Private/UI/DebugDraw/DebugDrawSystem.cpp:13
Client/Private/GameObject/FX/FxSystem.cpp:19
Client/Public/Scene/InGame/Scene_InGame.h:3
Client/Public/Scene/Editor/Scene_Editor.h:4
```

전방 선언·사용처(InputSystem.h:13 등 CDynamicCamera 언급 전부)는 경로 무관 — 무변경.

### 2-5. C:/Users/user/Desktop/Winters/cmake/WintersWorkspaceMap.cmake

아래로 교체 (122–125행 블록):

```cmake
list(REMOVE_ITEM WINTERS_MAP_ENGINE_TREE_FILES
    "${WINTERS_ENGINE_DIR}/Private/Timer_Manager.cpp"
    "${WINTERS_ENGINE_DIR}/Public/Core/JobCounter.h"
)
```

교체본:

```cmake
list(REMOVE_ITEM WINTERS_MAP_ENGINE_TREE_FILES
    "${WINTERS_ENGINE_DIR}/Private/Core/Timer_Manager.cpp"
    "${WINTERS_ENGINE_DIR}/Public/Core/JobCounter.h"
)
```

주의: REMOVE_ITEM은 경로 불일치 시 조용한 no-op — 게이트 없음, 이 1줄이 유일 방어.

## 3. 검증 — 예측을 먼저 쓴다

```text
예측:
- GenerateProjects.bat 후 Client.vcxproj에서 SharedGameSimSmoke 등록 소멸, DynamicCamera 2파일 경로
  갱신·Engine.vcxproj Timer_Manager가 Private\Core로, filters 자동 미러. 수동 편집 0.
- python Tools/BuildSystem/generate_projects.py --check = 0건.
- msbuild Winters.sln /m:1 Debug x64·Release x64 그린 (component 헤더 asserts는 컴파일 타임 전용 —
  트리 전체에 이미 참인 성질만 박음).
- SimLab (Tools/Bin/Debug/SimLab.exe, 레포 루트, 인자 없음=1800틱 seed42):
  same-seed 74352FAEEFE73EE8 · seed+1 217E665893198757 · FAIL 3건 동일 세트([SimLab][ChampionAI]
  콤보·[SimLab][YoneE]·[SimLab][RankedVariant] "Yasuo Q3") · exit 1 유지. 이 스윕은 클라 배선·빌드
  등록만 접촉, GameSim 수치 무접촉 → 해시 1비트도 안 움직인다.
- 깨뜨릴 수 있는 것: DynamicCamera 미발견 include — rg 전수로 8건 확정, 게이트=빌드.
  cmake 스테일은 빌드 게이트 없음(워크스페이스 맵 전용) → §2-5 수동 반영이 유일 방어. 그게 발견이다.

검증 명령:
- GenerateProjects.bat
- python Tools/BuildSystem/generate_projects.py --check
- vswhere → VsDevCmd -arch=x64 → msbuild Winters.sln /m:1 /p:Configuration=Debug /p:Platform=x64
  → 동일 Release
- Tools\Bin\Debug\SimLab.exe (레포 루트 cwd) → 해시 2줄+FAIL 태그 대조

미검증:
- LoLEditor/EldenRing CMake 타깃 재구성(WintersWorkspaceMap은 IDE 브라우징 전용 — 빌드 무영향 실측).
- DevSmoke 재점화 정책(존치 A-1의 후속) — 이 계획 범위 밖.

확인 필요:
- A군 처분 최종 확정 (핸드오프 §4 사용자 결정 항목): 본 계획은 핸드오프의 사전 합의된 판정법("참조 0
  실증 시 삭제 / 참조 존재 시 존치+사유")을 그대로 적용해 실행하되, git 스테이징 상태로 남겨 되돌림
  가능. 사용자 최종 확정은 RESULT 보고 후 접수.
- 커밋 시점·메시지 분리 전략 (핸드오프 §4): 이 세션은 커밋하지 않는다. git rm/mv로 인덱스 스테이징만
  발생하며, 병행 세션 미커밋 작업과의 분리 커밋 전략은 사용자 결정 대기.
- B-1 타깃 폴더명: 핸드오프 제안 GameObject/Camera 그대로 적용 (실행 지시에 포함된 것으로 처리,
  RESULT에 명기).
```

Bot AI 경계: 이 계획은 GameCommand 생산·게임플레이 진실 어느 쪽도 접촉하지 않는다.

## 서브 에이전트 비평

- 비평 주체: 독립 read-only 서브 에이전트 1회차 (2026-07-26) — 26개 주장 실측 대조, P0 0건.
- P1-1 (§2-1~2-3 앵커 블록이 전부 "아래에 추가" 라벨 — 규칙 §2 형식 위반, SkillRankComponent.h에
  스트레이 `};` 주입 가능): **수용** → 기존 코드/아래에 추가 형식으로 전면 재라벨.
- P1-2 (확인 필요 "없음"이 핸드오프 §4 사용자 결정 3항목과 모순): **수용** → A군 최종 확정·커밋 전략을
  확인 필요로 복원(실행은 스테이징까지, 커밋 없음), B-1 폴더명 자기결정 근거 명기.
- P2-1 (SmokeLog 실측 수치 불일치 13파일/78콜 → 14파일/102콜): **수용** → §1 ①·원장 A-1 수정.
- P2-2 (§1 ⑤ 4줄로 규칙 상한 초과): **수용** → 3줄로 압축.
- P2-3 (mkdir 콤마 구문 셸 의존): **수용** → PowerShell 명시 + New-Item 2줄로 교체.
- 재비평 2회차 (델타, 2026-07-26): 6개 앵커 블록 byte-for-byte 재대조(전부 유일·무탭 확인), 확인 필요
  3항목 복원 확인, A-1 수치(14파일/102콜) 재실측 일치, ⑤ 3줄·①~⑤ 14줄 확인. 신규 P0/P1 0건.
  P2 1건(비평 섹션에 2회차 판정을 선기록 — 규칙 §0 위반): **수용** → 본 줄을 실제 2회차 기록으로 교체.
  판정: **P0/P1 잔존 0 — 게이트 통과, 구현 개시.**
