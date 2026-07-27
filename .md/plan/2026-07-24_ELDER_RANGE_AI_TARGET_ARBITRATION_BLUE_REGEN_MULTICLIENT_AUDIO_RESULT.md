Session - 2026-07-24 Elder range, Champion AI arbitration, Blue regen, multi-client audio, Lee Sin E split

# 구현 결과

## 1. 완료 범위

- Champion AI의 Farm/Champion Attack 충돌을 명령 단위로 정리했다.
  - Irelia/Fiora/Yone/Sylas의 관측 경로는 공격 사거리 밖에서도 동일 대상
    `AttackChase`를 유지한다.
  - 이미 실행 중인 같은 chase를 매 decision마다 재발행하지 않는다.
  - 콤보의 기본 공격 step은 실제 `ActionState`/`CombatAction` 종료 뒤에만
    commit한다.
  - respawn 또는 target destroy 때 pending 기본 공격 상태를 제거한다.
  - 챔피언별 Farm Priority는 유지하고 Irelia Champion Scan만 7m에서 9m로
    변경했다.
- 장로 드래곤 authored 기본 공격 사거리를 5.0m로 변경했다.
- Blue buff 마나 재생을 고정값이 아닌 최대 마나의 10%/초로 변경했다.
- LoL 클라이언트만 foreground PID 음소거 정책에 opt-in했다.
  - 포커스된 WintersGame 한 개만 들린다.
  - OBS/CMD/다른 프로세스가 foreground이면 모든 WintersGame이 mute된다.
  - Engine 기본값은 opt-out이라 다른 제품 실행 파일에는 자동 적용되지 않는다.
- Lee Sin E1/E2를 authoritative `ActionState.stage`로 구분하고 서로 다른 WAV를
  재생하도록 변경했다.
- 3인 Release 진입을 첫 authoritative snapshot까지 loading으로 유지했다.
  - 3명의 locked human이 모두 Ready일 때만 InGame으로 전환한다.
  - 최초 시간차 Ready와 disconnected slot 한 개의 재접속 범위를 지원한다.
  - 첫 snapshot, authoritative local entity/transform/renderer/camera가 준비되기
    전에는 이전 위치 roster를 노출하지 않는다.

## 2. 소유권 경계

- AI 판단은 `Shared/GameSim`, 명령 수용과 chase 생성은 server-authoritative
  command executor가 소유한다.
- Blue/Dragon 값은 ServerPrivate definition과 generated pack이 정본이다.
- 사운드 선택은 replicated action stage를 소비하는 Client visual path만 담당한다.
- foreground 판정과 FMOD master mute는 Engine의 generic opt-in API이며,
  opt-in 여부는 LoL `GameApp`이 결정한다.
- Ready/재접속 판정은 Server lobby authority, 최초 화면 공개 barrier는 Client가
  각각 담당한다.

## 3. 검증 결과

- 독립 비평 게이트: 최종 P0 0 / P1 0, accepted/held P0/P1 0.
- `Winters.sln`, Release x64, `/m:1`: PASS, 오류 0.
- `Build-LoLDefinitionPack.py --check`: PASS, pack `0x68DE7B4D`.
- `SimLab.exe --ai-live-tuning-only`: PASS.
  - `ChampionAI/MeleeRange`: PASS.
  - `ChampionAI/Arbitration`: PASS.
  - Irelia/Fiora/Yone/Sylas overlap, active cooldown skip, Sylas farm chase를 포함한다.
- `SimLab.exe --objective-buffs-only`: PASS.
  - Dragon 5.0m와 최대 마나 800 기준 Blue 80 mana/s를 확인했다.
- `RunGameRoomBotMatchSoak.ps1 -TickCount 1 -Runs 1 -Configuration Release
  -SkipServerBuild`: PASS.
  - `THREE_HUMAN_LOADING_BARRIER status=PASS`
  - `ready_2=loading ready_3=ingame disconnect=loading reconnect_ready=ingame`
- Lee Sin E1/E2 mapping과 두 WAV의 runtime resource 존재: PASS.
- `Engine/Include/GameInstance.h`와 `EngineSDK/inc/GameInstance.h` SHA-256 일치: PASS.
- 대상 파일 `git diff --check`: PASS. 줄바꿈 변환 경고만 존재한다.

`Tools/LoLData/Test-F4BalanceContracts.py` 전체 실행에는 이 작업과 무관한 기존
Yasuo Q tornado 계약(`expected=140`, `actual=200`) 실패가 남아 있다. 이번
요구 범위를 벗어나므로 수정하지 않았고, Blue의 이름/단위/data/runtime/SimLab
계약은 별도로 모두 통과했다.

## 4. 실행 및 사용자 확인

- Docker auth/matchmaking/profile/replay health를 확인한다.
- 서버는 숨김/background 프로세스로 띄우지 않고 사용자가 볼 수 있는 CMD
  창 한 개에서만 실행한다.
- Release `WintersGame.exe` 세 개를 실행하고 서버 1개, 클라이언트 3개,
  UDP 9000 소유 PID가 서버 PID와 같은지 확인한다.
- 최종 체감 확인 항목:
  - 근접 챔피언이 미니언과 적 챔피언 overlap에서 멈추거나 맴돌지 않는지
  - Sylas가 스킬 cooldown 중 farm chase를 유지하는지
  - 장로가 5m 부근에서 공격하는지
  - Blue가 최대 마나의 10%/초로 회복되는지
  - 세 클라이언트 중 foreground 한 개만 들리고 OBS/CMD 포커스에서는 모두
    음소거되는지
  - Lee Sin E1/E2가 서로 다른 음원으로 들리는지
  - 세 클라이언트가 시간차 Ready여도 이전 넥서스 포탑 위치를 먼저 노출하지
    않고 첫 snapshot 뒤 각 우물 5각형 슬롯에서 시작하는지

## 5. 핸드오프

자동 계약과 Release 빌드는 닫혔다. 애니메이션 접점, 실제 전투 체감, Windows
foreground 전환은 사용자의 3클라이언트 영상 검증을 최종 증거로 삼는다.
치명적 회귀가 아니면 후속 체감 조정은 별도 세션으로 분리한다.

## 6. Release 실행 측정

- 최초 실행에서 `cmd /d /s /k` 인용 조합이 visible batch를 실행하지 못하는
  것을 확인했다. 실패한 빈 CMD를 종료하고 launcher를
  `cmd /d /k call "<batch>" "<session>"`으로 수정했다.
- 수정 후 capture launcher: PASS.
  - capture:
    `.md/build/release-replay-capture/85c8afc5-e2f9-4dc3-895a-9c98d772a2b3`
  - visible server CMD: PID 66376
  - `WintersServer.exe`: 1개, PID 49516
  - `WintersGame.exe`: 3개, PID 25272 / 25456 / 65720
  - UDP 9000 owner: PID 49516, server PID 일치
  - auth/matchmaking/profile/replay health 8081/8083/8084/8087: 모두 HTTP 200
- hidden/background `WintersServer.exe`는 생성하지 않았다. 서버는 현재 visible
  CMD에서 실행 중이며 해당 창에서 `q` 입력으로 정상 종료할 수 있다.
