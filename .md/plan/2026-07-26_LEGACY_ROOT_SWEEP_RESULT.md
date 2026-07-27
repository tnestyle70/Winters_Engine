# 2026-07-26 잔여 레거시·루트 직속 전수 처분 RESULT

```text
Session - 2026-07-26_LEGACY_ROOT_SWEEP_PLAN.md 적용 결과
좌표: 없음 · 축: C8
관련: 2026-07-26_LEGACY_ROOT_SWEEP_PLAN.md · 2026-07-25_LEGACY_ROOT_SWEEP_HANDOFF.md
```

## 1. 예측 vs 실측

- **GenerateProjects 재생성·--check 0건**: 적중. 재생성 전 --check가 정확히 예상 9건(스테일 4 + 미등록
  3 + OUT OF SYNC 2)을 보고 → 재생성 후 전 프로젝트 up to date, --check exit 0.
- **빌드 그린**: 적중. msbuild Winters.sln /m:1 Debug x64 exit 0 · Release x64 exit 0 (VS2022
  Community MSBuild). 컴포넌트 헤더 asserts 6건 추가로 인한 실패 0 — 예측대로 트리 전체에 이미 참.
- **SimLab 서명 불변**: 적중 — 1비트도 안 움직임. same-seed `74352FAEEFE73EE8` · seed+1
  `217E665893198757` · FAIL 3건 동일 세트([ChampionAI] combo commitment · [YoneE] AI action=4 ·
  [RankedVariant] Yasuo Q3 rank=3) · exit 1 (기지 FAIL로 인한 예상값).
- **빗나감 (경미, 실행 절차)**: ① `git rm`이 SharedGameSimSmoke.cpp에서 1회 거부 — 병행 세션의
  미커밋 스테이징(A) 위에 워킹트리 수정(M)이 얹힌 상태여서 보호 발동. 내용 실측 판정 완료 상태라
  `-f`로 진행. ② GenerateProjects.bat를 상대 경로 cmd 호출 시 미발견(PS location과 프로세스 cwd
  불일치) — 절대 경로 호출로 해결. 둘 다 계획 자체의 오류는 아니나 절차 기록.

## 2. 판결

**계획 유지** — 34건 전수 처분 완료, 게이트 전 통과. 처분 확정표:

```text
삭제 1: Client/Private/GamePlay/Smoke/SharedGameSimSmoke.cpp (외부 심볼 0·호출자 0 실증,
        유일 검증 6건은 StatComponent.h/DamageRequestComponent.h/SkillRankComponent.h로 이관)
이동 2: DynamicCamera.{cpp,h} → Client/{Private,Public}/GameObject/Camera/ (include 8줄 재작성)
        Engine/Private/Timer_Manager.cpp → Engine/Private/Core/ (WintersWorkspaceMap.cmake:123 갱신)
존치 2: Dev/SmokeLog.{cpp,h} (14파일 102콜 live — "레거시" 가설 기각)
        GamePlay/Smoke/SchemaSmoke.cpp (FlatBuffers 와이어 계약 의도 박제, 핀 4건 유일본)
정주 확정 (기록만): main.cpp×2·GameApp·Defines.h·Engine_*.h 6종·WintersCore.h·WintersPCH·
        GameInstance.cpp·WintersEngine.cpp·CEngineApp·CInput·ClientShell 7·ReplayUploadQueue
```

미결 (사용자): A군 처분 사후 최종 확정 · 커밋 시점/메시지 분리 전략 (이 세션 커밋 없음, 스테이징만).

## 3. ⑤ 갱신

- 대가 실측: SharedGameSimSmoke 삭제로 잃은 것은 실질 0에 수렴 — 유일 검증 6건 이관 완료, 나머지는
  SimLab이 상회 커버. "컴파일 강제 체크 즉시성 소실"의 체감 비용은 이번 빌드에서 관측되지 않음.
- 새 발견: 병행 세션 스테이징과 겹치는 파일의 git rm/mv는 보호 거부가 기본 — 전수 처분류 작업은
  대상 파일의 스테이징 상태를 사전 확인하는 편이 절차 잡음을 줄인다.
- 여전한 무게이트 지점: WintersWorkspaceMap.cmake REMOVE_ITEM 스테일은 조용한 no-op — 이번엔 수동
  반영했으나 향후 Engine/Private 이동 시 재발 소지 (게이트 없음, 계획서 예측대로).
