Session - 바론 사망 애니메이션 종료 후 시각 제거와 장로·바론 처치 배지 atlas 복구 결과
좌표: 없음 · 축: C4 수명은 선언된다, C7 권위와 정합성
관련: 2026-07-23_BARON_DEATH_LIFETIME_OBJECTIVE_KILL_FEED_ATLAS_PLAN.md

## 1. 예측 vs 실측

- 적중: runtime asset inspection에서 바론 death clip은 5000 ticks / 1000 TPS = 5.0초였고, 코드가 이 duration을 `ModelRenderer`에서 읽어 final pose가 한 번 렌더된 다음 frame에만 manager 소유 visibility를 숨기도록 반영됐다.
- 적중: 512×512 objective atlas의 장로 `(284,164)-(352,232)`와 바론 `(436,240)-(504,308)` crop은 각각 68×68 alpha 경계와 4px 외곽 여백 검사를 통과했고, `HUD/`·`ux/lol/` 사본 SHA-256은 `D744C46692D93774A94C6C850EAA7B9BE12BB5C33F2BE73886713B984D0D02ED`로 일치했다.
- 빗나감: 최초 `Winters.sln /t:Client` 명령은 프로젝트 선택이 아니라 모든 프로젝트의 `Client` target을 요구해 MSB4057로 실패했다. Engine/Client `.vcxproj /t:Build` 직접 지정으로 수정했다.
- 빌드 실측: Engine Debug x64와 Client Debug x64가 모두 오류 0으로 성공했고, Shared boundary gate도 PASS했다. 실제 F5 처치 장면 캡처는 수행하지 않았다.

## 2. 판결

수정 반영 — death clip asset duration과 kill-feed atlas UV를 기존 presentation owner에 연결했고, 독립 재비평에서 수용/보류 P0/P1 0건을 확인했다. 서버 kill event·objective buff·점수·피해 권위는 변경하지 않았다.

## 3. ⑤ 갱신

asset 재생속도가 1.0이 아니게 되면 표시 수명도 같은 배율을 반영해야 하고, atlas 재배치 시 UV 골든도 갱신해야 한다. runtime Resource가 저장소 추적 밖에 있으므로 clean 배포 복원 provenance와 실제 16:9/F5 픽셀 결과는 후속 시각 smoke에서 확인한다.
