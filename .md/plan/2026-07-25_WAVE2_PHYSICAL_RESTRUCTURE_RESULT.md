# 2026-07-25 Wave 1+2 RESULT (물리 미러 통일 + 물리 대공사)

## 1. 예측 vs 실측

- 적중: 이동·재작성은 산출물 불변 — 3레그 전부 sln Debug 그린, Release x64 그린, ReplayClientSmoke·WintersLoLEditor 그린, **SimLab 서명 비트 동일**(same-seed 74352FAEEFE73EE8·seed+1 217E665893198757·FAIL 3건 세트까지 이동 전과 일치 = 병행 세션 귀책분 그대로 보존).
- 적중: 게이트 발화 — Engine 레그에서 `--check`가 Client.vcxproj의 `EngineSDK\inc\FX\FxLifeCycle.h` 스테일 등록(1차 비평 P1이 예고한 SDK-형태 차입 등록)을 빌드 실패로 잡아냄. 수정 1줄 후 그린.
- 빗나감: v1 이동 맵의 타깃 23%가 결함(자기중첩·오재부모화) — 비평 게이트가 실행 전에 잡음. v2 재생성으로 334→227건.
- 빗나감(경미): R7 흡수 판정의 `lstrip("c")` 다중 제거로 C-프리픽스 클래스(CCamera)는 폴더 유지, 비프리픽스(Animation)는 흡수되는 비대칭 — 양쪽 다 유효 레이아웃이라 존치. 재발 시 gen_wave2_move_map.py의 R7 비교를 단일 문자 제거로 교정할 것.

## 2. 판결

**계획 유지 (v2 그대로 완주).** 실행 합계: 이동 227(Server 45·Client 111·Engine 71) + include 재작성 807 + vcxproj 패치 3 + 스크립트 패치 7 + EngineSDK 퍼지 재생성. 구경로 grep 잔존 0. `--check` 최종 OK.

## 3. ⑤ 갱신

- 대가 실측: NN. 큐레이션 상실은 발생. 물리 트리가 곧 뷰가 됐고, Engine ECS·Core·Sound(동결존)는 여전히 플랫 — 재배치는 include 계약(Shared 어댑터·bare include) 정리와 함께 별도 후속으로만.
- 새로 확인된 "언제 틀리나": SDK-경로 형태의 차입 ClInclude(vcxproj가 EngineSDK\inc\*를 직접 등록)는 이동 맵 기반 패처의 사각 — 이번엔 1건뿐이었고 게이트가 잡았지만, 향후 이동 작업 시 EngineSDK 경로 등록을 먼저 grep할 것.
