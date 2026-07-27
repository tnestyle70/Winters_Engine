Session - F4에서 저장한 이렐리아·이즈리얼·비에고 R 쿨다운 Release cook 결과
좌표: 없음 · 축: C7 권위와 정합성, C8 검증이 병목
관련: 2026-07-24_IRELIA_EZREAL_VIEGO_COOLDOWN_RELEASE_COOK_PLAN.md

## 1. 예측 vs 실측

- 적중: canonical·ServerPrivate·Shared 생성물에서 IRELIA R `20/20/20`, EZREAL R `10/10/10`, VIEGO R `20/20/20`이 일치했다.
- 적중: ChampionGameData hash `0xE4382D47`, LoL Definition Pack hash `0xC7D606AE`로 재생성됐고 두 `--check`가 통과했다.
- 적중: Server Release와 Client Release가 모두 빌드됐으며 산출물은 `Server/Bin/Release/WintersServer.exe`, `Client/Bin/Release/WintersGame.exe`다.
- 빗나감: 전체 `Test-F4BalanceContracts.py`는 쿨다운이 아니라 기존 `skill.yasuo.q.tornadoDamage` 기대값 `140` 대 실제값 `200` 불일치로 실패했다. 이번 범위에서는 수정하지 않았다.
- 보충: 솔루션 `/t:Server` 호출은 타깃 선택 오류로 컴파일 전에 실패해 각 `.vcxproj /t:Build` 호출로 교정했고 두 빌드는 성공했다.

## 2. 판결

수정 반영. 세 챔피언 R canonical 값, 두 생성 경로, Release Server/Client 소비까지 닫혔다. 독립 비평은 PASS(P0/P1 0)였다.

## 3. ⑤ 갱신

세 챔피언만 바뀌고 나머지 14명은 기존 R 값을 유지한다. 이즈리얼은 Q 적중 환급과 능력 가속/CDR 때문에 실제 잔여 쿨다운이 base 10초보다 짧아질 수 있다. 전체 F4 계약 게이트는 Yasuo Q 데이터/기대값 불일치를 별도 정리하기 전까지 완전 PASS가 아니다.
