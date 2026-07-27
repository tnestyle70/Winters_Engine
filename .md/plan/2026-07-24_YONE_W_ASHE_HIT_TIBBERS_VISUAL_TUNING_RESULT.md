# 2026-07-24 요네 W · 애쉬 시각 방향 후속 RESULT

관련 계획: `2026-07-24_YONE_W_ASHE_HIT_TIBBERS_VISUAL_TUNING_PLAN.md` §9

```text
1. 예측 vs 실측:
- 1.4 rad가 아니라 PI rad를 현재 표시 보정에 더해야 정확히 180도 반전된다는 예측 → 적중.
- 애쉬 R의 실제 Release 소유 지점이 WFX rotation이 아니라 ProjectileVisualCatalog의 fYawOffset이라는 예측 → 코드 경로 확인 및 반영. kAsheCrystalArrowVisual만 -PI/2에서 +PI/2로 변경했다.
- 요네 W는 gameplay cast direction을 바꾸지 않고 SpawnSpiritCleave의 visual forward만 -PI/2에서 +PI/2로 변경하면 된다는 예측 → 반영. 사용자가 저장한 w_spirit_cleave.wfx 크기 값은 수정하지 않았다.
- 독립 비평 ai_authority_critic → PASS, P0/P1 없음. 애쉬 legacy SpawnRCrystalArrowMesh 호출처와 요네 병렬 시각 경로가 없음을 확인했다.

2. 검증:
- 변경된 두 Client 번역 단위 Release x64 컴파일 PASS.
- 격리 Client Release x64 링크 PASS:
  .md/build/yaw-rotation-client/bin/WintersGame.exe
- 실행 중인 바이너리 잠금을 피한 뒤 검증 산출물을 Client/Bin/Release/WintersGame.exe와 PDB에 배포했다.
- 배포 전후 EXE SHA-256 일치:
  02A5372B4F7BD19515A5C7907C9336BF18B38A3B722366A0E127F383382187C1
- git diff --check PASS. CRLF 변환 예고 외 오류 없음.
- 최초 전체 project-reference 빌드는 이번 변경과 무관한 Shared/Schemas LobbyCommand flatc 코드젠 오류로 중단됐다. 기존 Release GameSim 라이브러리를 사용해 Client 변경분의 컴파일·링크를 별도로 닫았다.

3. 판결:
- 코드/Release 빌드 반영 완료.
- 애쉬 R 위치·속도·충돌 판정 및 요네 W 서버 판정은 변경하지 않았다.
- 실제 화면에서 “변경 전 대비 정확히 반 바퀴”인지에 대한 최종 시각 판정은 사용자 Release 플레이 확인 대기.
```
