# 2026-07-24 아이템 체력 동기화 + 우물 오각형 스폰 + 근접 AI 공격 계약 RESULT

관련 계획: `2026-07-24_ITEM_HEALTH_FOUNTAIN_PENTAGON_MELEE_AI_PLAN.md`

```text
1. 예측 vs 실측:
- LoL definition pack과 champion generated data `--check`가 통과할 것 → 적중. hash `0xEAE3D842`(17 champions/85 skills/1 summoner spell), champion hash `0x6820D4E0`.
- Release x64 전체 솔루션 `/m:1` 빌드가 완료될 것 → 적중. Engine/GameSim/Server/Client/SimLab/Elden 포함 오류 0, 기존 C4251/C4275와 SimLab PDB LNK4020을 합쳐 경고 340.
- `SimLab --item-move-speed-only`에서 구매 경로와 full/wounded/dead 체력 불변식이 통과할 것 → 적중. `[ItemCoreStats] PASS: ... + health invariants`, exit 0. full은 max 증가분만큼 current 증가, wounded는 missing 125 보존, dead는 current 0 유지와 Champion mirror 일치를 확인했다.
- `SimLab --ai-live-tuning-only`에서 Fiora/Sylas/Yone의 중심거리 1.60 BA가 생성·수락될 것 → 적중. 세 챔피언 모두 raw 1.50 < 1.60 <= effective 3.00 경계에서 BA 1개, combo step 3→4, executor Accepted; 기존 tuning/evidence probe도 함께 PASS, exit 0.
- 우물 오각형 10점이 `Stage1.navgrid`에서 반경 0.75 walkable일 것 → 적중. navgrid 파일 헤더/bitset과 `CNavGrid::IsAreaWalkable`의 circle-AABB 규칙을 같은 방식으로 읽은 결과:
  Blue slot0 (10.032,-0.802) true | slot1 (7.590,3.216) true | slot2 (3.013,2.135) true | slot3 (2.628,-2.552) true | slot4 (6.966,-4.367) true
  Red  slot0 (199.160,-0.264) true | slot1 (201.831,-4.134) true | slot2 (206.337,-2.790) true | slot3 (206.451,1.911) true | slot4 (202.015,3.472) true
- `git diff --check`는 관련 9개 소스 파일에서 오류 없이 통과했다. LF→CRLF working-copy 경고만 관측됐다.
- 독립 구현 비평 `/root/implementation_critic` → PASS. P0 0, P1 0, 비차단 P2 1(Map11 고정 우물 중심/반지름은 다른 맵 지원 시 StageData로 승격). 비평 에이전트가 두 Release SimLab 명령과 `git diff --check`를 독립 재실행해 모두 exit 0을 확인했다.
- Release 실행 검증 완료: `WintersServer.exe` 1개(PID 41308), `WintersGame.exe` 3개(PID 37664/33724/34376), UDP 9000 소유자 PID 41308, auth/matchmaking/profile/replay health 4개 모두 HTTP 200이다. 실제 우물 메시 여백, 구매 직후 체력바, Fiora/Yone 교전 체감은 사용자 인게임 판독 대기다.
2. 판결: 계획 유지 — 정적/빌드/회귀 probe는 모두 계획 예측과 일치했고, aggression 수치를 건드리지 않은 채 권위 사거리 계약 결함을 닫았다.
3. ⑤ 갱신: Map11 우물 중심과 반지름 4.0은 현재 맵에 고정된 대가가 남는다. authored combo `maxRange=1.75`와 Fiora 후퇴 임계값 0.50/0.65, Yone E 복귀 정책은 그대로이며, 실제 플레이에서 소극성이 남을 때만 AI trace의 `SelfLowHp`/E return 사유를 근거로 다음 수치 조절을 연다.
```
## 2026-07-24 후속: 3인 시간차 Ready / 단일 슬롯 재접속

- 3명의 locked human 중 한 명이라도 Ready가 아니면 서버 lobby phase를
  Loading으로 유지하도록 보강했다.
- 최초 network roster는 첫 authoritative snapshot과 local entity/transform/
  renderer/camera가 준비된 뒤에만 공개한다. 따라서 먼저 활성화된 클라이언트가
  이전 넥서스 포탑 위치 roster를 노출하는 경로를 차단했다.
- 단일 disconnected slot 재접속은 다시 Ready가 될 때까지 Loading, Ready 뒤
  InGame으로 전환한다.
- Release harness 결과:
  `THREE_HUMAN_LOADING_BARRIER status=PASS ready_2=loading ready_3=ingame
  disconnect=loading reconnect_ready=ingame`.
- 실제 세 창의 동시 화면 공개와 우물 5각형 체감 위치는 사용자의 Release
  영상 검증으로 최종 확인한다.

## 2026-07-24 후속: 챔피언 로딩 카드 → 우물 첫 프레임 연속성

```text
1. 예측 vs 실측:
- 원인은 서버 스폰이 아니라 UI scene ownership 분리였다. 빠른 client는 MatchLoading::OnExit에서 카드 texture를 해제한 뒤 InGame의 background-only start barrier를 렌더했고, 느린 client는 MatchLoading에 남아 카드를 계속 렌더했다.
- `CMatchLoadingPresenter`로 background/card texture/layout을 한 경로로 추출하고 MatchLoading과 InGame이 동일 stable MatchContext에서 각각 재구성하도록 반영했다. scene 전환·SendReady·GameStart·Snapshot·우물 spawn은 변경하지 않았다.
- InGame presenter는 `roster captured && expected card count > 0 && loaded == expected`일 때만 ready다. 로그 `authoritative start presenter cards=N/M ready=R`로 실제 roster 표시 완전성을 판독할 수 있다.
- 첫 Release compile은 새 cpp의 `g_iWinSizeX/Y` 선언 include 누락으로 C2065 3건과 연쇄 C2737 1건이 발생했다. `Defines.h` 직접 include를 계획/소스에 동시 반영한 뒤 재빌드했다.
- 최종 Client Release x64 빌드는 실제 `Client/Bin/Release/WintersGame.exe` 출력으로 경고 0, 오류 0, exit 0. exe timestamp는 2026-07-24 06:13:00이다.
- 관련 `git diff --check`는 whitespace error 0이며 working-copy LF→CRLF 경고만 남았다.
- 독립 구현 비평 `/root/integration_verification_critic`은 PASS, P0 0/P1 0/P2 0. 장면별 독립 GPU resource 수명, complete-card fail-closed, 기존 Snapshot+local bind 해제 뒤 정상 world 전환, Ready/Snapshot/server spawn delta 0을 확인했다.
2. 판결: 계획 수정 반영 — shared presenter 방향은 유지하고 compile에서 발견한 직접 include만 보강했다. 기존 Snapshot+local bind barrier가 풀리기 전에는 full loading cards, 풀린 뒤에는 authoritative fountain world를 렌더한다.
3. ⑤ 갱신: 자동 검증은 compile/정적 ownership 경계까지 닫았다. 실제 두 창에서 A-fast/B-slow와 순서 반대 두 경우의 card 0-frame 소실 여부는 사용자 영상으로 최종 판독한다.
```
