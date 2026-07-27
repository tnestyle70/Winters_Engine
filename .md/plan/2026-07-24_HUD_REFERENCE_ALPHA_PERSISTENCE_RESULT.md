1. 예측 vs 실측

- 적중: `hud_irelia_layout.json`의 `reference.alpha`는 JSON 파싱 결과 `0.00`이었다. 저장 실패가 아니라 load 뒤 `CUI_Manager`의 `0.10` 기본값이 panel을 덮는 문제였고, panel load값을 manager에 hydrate하도록 수정했다.
- 적중: slider 변경 시 panel에 즉시 동기화하고 `Save All` 직전에도 다시 동기화해, `Save Layout`과 `Save All`이 모두 최신 alpha를 serialize하는 경계를 만들었다.
- 적중: panel/manager fallback 기본값도 `0.f`로 변경했다.
- 자동 검증: `git diff --check` 통과. Engine Release `/m:1` 빌드 경고 0·오류 0. Client Release build와 full rebuild 모두 오류 0; full rebuild 경고 136개는 기존 EngineSDK DLL interface `C4251/C4275`이며 이번 변경 파일의 신규 경고는 없었다.
- 배포 확인: `Engine/Bin/Release`, `EngineSDK/bin/Release`, `Client/Bin/Release`의 `WintersEngine.dll`이 같은 크기와 빌드 시각으로 갱신됐고 `Client/Bin/Release/WintersGame.exe`도 재링크됐다.
- 미검증: 실제 로그인 인게임에서 `F8 > UI Manager > HUD`를 열어 0.00 표시·재시작 복원을 확인하는 시각 QA와 성공/실패 캡처는 수행하지 않았다. 계획한 두 artifact는 생성하지 않았으며 `UNVERIFIED`다.

2. 판결

- 수정 반영. JSON 재작성만으로는 해결되지 않던 owner hydration 단절을 최소 3파일 경계 동기화로 닫았고, 다른 세션의 UI/HUD 변경은 수정하지 않았다.

3. ⑤ 갱신

- manager/panel 두 복사본을 유지하는 비용은 남지만 load·edit·save 경계가 명시됐다. 향후 HUD layout 전체의 draft owner가 늘어나거나 panel 밖에서 alpha를 쓰는 두 번째 편집 경로가 생기면 공통 draft 객체로 통합해야 한다.
