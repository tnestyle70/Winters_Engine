# 1. Winters Engine — 자체 C++20/DX11 엔진 + 서버 권위 MOBA

[GIF: 클라 2분할 + 서버 콘솔 + 백엔드 docker — 서버 권위 동기화]

| | |
|---|---|
| 인원·역할 | 1인 (엔진·클라·서버·백엔드 전체) |
| 기간 | 2026.04 ~ 진행 중 |
| 기술 | C++20, DirectX 11 (자체 RHI + DX12 백엔드), IOCP, FlatBuffers, ImGui, FMOD, Go/PostgreSQL/Redis/Kafka/Docker |
| 링크 | https://github.com/tnestyle70/Winters_Engine · ▶ 영상 0:00~0:30 |

DX9 팀 프로젝트에서 TCP 서버와 20tick 동기화를 만들면서, 프레임워크가 정해준 구조 안에서는 틱 제어·복제 필터·치팅 검증 같은 핵심을 제 손으로 설계할 수 없다는 걸 알았습니다. 그래서 엔진의 본질을 "만드는 사람이 한 번의 빌드 안에서 반복할 수 있는 속도"로 정의하고, LoL 구조의 MOBA 하나에 최적화된 엔진을 바닥부터 만들었습니다. 지금은 로그인 → 계정(RP·전적·리플레이) → 상점 → 로비 → 밴픽 → 로딩 → 인게임(서버 권위 30Hz) → 결과·MMR 반영 → 리플레이 저장까지 한 바퀴가 전부 실제로 돌아갑니다. 그리고 이 엔진의 구현 사이클 자체를 AI 에이전트 하네스(§6)로 돌립니다 — 제가 문제를 정의하면 AI가 구현하고, 빌드·스모크·결정성 해시 게이트를 통과해야만 반영됩니다.

## 서버 권위 — 클라이언트를 신뢰하지 않는다

전작에서 드래곤 보스의 공격이 시간이 지날수록 여러 마리가 공격하는 것처럼 중첩되는 동기화 버그를 겪었고, 당시엔 원인을 닫지 못했습니다. 나중에 코드를 다시 열어 원인이 서버와 클라이언트 양쪽에 공격 연출의 권위가 있었던 것임을 확인했고, Winters는 그 사고가 불가능한 구조로 설계했습니다 — 모든 게임플레이 진실은 서버만 만들고, 클라이언트는 입력과 연출만 담당합니다. 커맨드는 단일 입구에서 시퀀스·유효성(CanMove/CanCast)을 검증받고, 봇 AI조차 같은 관문을 통과하는 GameCommand 생산자라서 진실을 직접 수정하는 경로 자체가 없습니다. 현재 17개 챔피언 GameSim 모듈이 30Hz 서버 시뮬레이션에 등록돼 있습니다.

즉시 반응(우클릭 회전)과 서버 보정이 충돌하는 문제는 예측 보호 규약(최대 12스냅샷)으로 다뤘습니다. 서버에는 30Hz 기준 6-tick/200ms 위치 히스토리가 있고 projectile의 이전-tick swept collision에 사용하지만, Client RTT를 반영한 command rewind는 아직 연결 전입니다. 스냅샷은 수신자별로 개별 빌드되는데(ack 시퀀스·로컬 엔티티 개인화), 여기에 시야 기반 필터를 더해 "안 보이는 적은 애초에 보내지 않는" 복제로 확장하는 것이 다음 단계입니다.

## 결정성 — 검증을 기계에게 맡긴다

대규모 리팩터링 뒤의 동작 보존을 사람이 눈으로 확인하는 대신 same-seed simulation을 해시로 비교하는 회귀 gate를 만들었습니다. 실제 10-bot GameRoom을 54,000 tick씩 두 번 실행해 replay·world·raw final-state hash 일치를 확인했고, 서버 match는 `.wrpl`로 기록해 Client가 네트워크 없이 재생하도록 구성했습니다. Debug live-authoring 경로에는 1초 간격 keyframe 90개를 유지하는 최대 90초 Chrono Break도 내장했습니다.

## 성능 — 감이 아니라 계측으로

프레임이 느려졌을 때 코드 추론 대신 프로파일러부터 만들었습니다. 처음 Debug 빌드에서 잡은 병목 순위가 Release에서 뒤집히는 걸 직접 실측한 뒤로는, 최적화 빌드에 계측을 상시 탑재했습니다 — GPU 패스별 타임스탬프, 통합 드로우콜 카운터, 리플레이 기반 무인 캡처까지, 프로파일러 자기 오버헤드는 프레임의 1.5% 게이트 안에서. 이 파이프라인이 지목한 1위 병목은 화면 밖 캐릭터까지 매 프레임 애니메이션 포즈를 계산하는 것(프레임의 25%)이었고, 포즈 계산을 소비 지점으로 미루는 지연 평가로 바꿔 **Update 페이즈를 0.72ms에서 0.17ms(-76%)로** 줄였습니다. 같은 리플레이를 세 번 돌려 재현을 확인했습니다. GPU median은 `0.781→0.903/0.782ms`, Draw는 `488→488/485`로 CPU 개선과 같은 큰 동반 감소가 없음을 확인해 원인을 분리했습니다.

## 엔진 코어 — 같은 문제를 세 번 푼 이야기

Starcraft에서는 모든 객체가 CObj 상속이었습니다. 직관적이었지만 죽은 유닛을 가리키는 참조가 계속 사고를 냈습니다. 던전스에서는 COM 스타일 수동 AddRef/Release로 수명을 지켰는데, 이번엔 사람이 Release를 빼먹으면 끝이었습니다. Winters의 답은 세대(generation) 핸들입니다 — 파괴 후 재사용된 슬롯을 가리키는 낡은 참조가 사용 시점에 O(1)로 거절됩니다. 병렬화는 Chase-Lev work-stealing JobSystem으로, lock-free deque의 owner-push 규약을 위반한 race를 직접 규명해 고쳤고, Fiber 실행 모드는 10만 잡 합성 벤치마크에서 pure-worker 처리량 **+25%(439,389→550,902 jobs/s)** 를 실측했습니다. Server에는 pool과 startup probe까지 연결했지만 GameRoom workload의 `Submit/Wait`는 아직 적용하지 않았습니다. 렌더러는 IRHIDevice 핸들 경계 뒤에 DX11 기본 경로와 DX12 백엔드를 격리했습니다.

## 데이터와 툴 — 기획자·디자이너가 코드 없이 일하게

JSON은 무엇을 할 것인가를, C++은 그것을 어떻게 실행할 것인가를 담당합니다. 밸런스 수치는 JSON으로 저작하고 쿡 타임에 전수 검증(중복 키·범위·누락 단계 차단)해 C++ 팩으로 컴파일합니다 — 서버 런타임의 JSON 파싱은 0회이고, 85개 스킬을 "전체 계약이 유효한가"로 검사합니다. 에셋은 Assimp 오프라인 converter에서 versioned `.wmesh/.wskel/.wanim/.wmat`으로 cook합니다. Irelia source `60,002,668B` 대비 geometry는 `1,248,418B(48.1배 감소)`, skeleton·material·68개 animation을 포함한 cooked set은 `19,058,750B(3.15배 감소, texture 제외)`입니다. 2026-04 당시 27종 batch에서 FAIL 0을 기록했으며, 현재 전수 상태와는 구분합니다. Runtime UI는 Client가 만든 view state만 Engine에 전달하고 RHI quad·ImGui overlay·Lua를 함께 사용하며, 현재 atlas `6 textures / 276 sprites`를 관리합니다. Effect·Balance·AI·Profiler 계열 ImGui 도구와 별도 실행형 LoL/Elden editor 2종을 구성했으며, tool 진입 통합·Debug/Release 정책과 editor 원자 저장·viewport 완성은 후속 과제로 구분합니다.

## 매치 밖 — 백엔드와 예외 경로

계정·RP·상점·전적은 전투와 소유자가 다릅니다. Go 마이크로서비스 3종(인증/프로필/상점)에 PostgreSQL·Redis·Kafka를 docker-compose로 묶어, 가입부터 챔피언 구매·매치·전적 저장까지 로컬 E2E를 완주했습니다. 그리고 행복 경로만 믿지 않기 위해 로비 이탈·픽 없이 시작·로딩 실패·서버 사망·악성 커맨드까지 예외 경로를 전수 감사했습니다 — 크래시 경로는 0이었고, 대신 침묵하는 실패들을 찾아 수복 순위를 매겼습니다. 클라이언트 게이트(UX)와 서버 게이트(보안)는 둘 다 있어야 한다는 게 이 감사의 결론입니다.

## 한계와 다음 단계

UDP v3 경로는 2026-07-13 localhost에서 22,104B reassembly와 TCP/UDP dual smoke를 검증했지만 현재 기본 transport는 TCP입니다. signed match ticket과 adaptive RTO는 소스에 반영돼 있으나 현 HEAD 재검증, post-handshake MAC/AEAD, congestion pacing, WAN chaos soak가 기본 전환 게이트로 남아 있습니다. 서버 최적화는 현재 128-field full Snapshot을 다시 계측한 뒤 debug telemetry 분리·팀 시야/AOI·delta로 payload를 줄이고, 그 후 immutable replication frame의 수신자별 encode만 JobSystem에 태우는 순서입니다. 데이터 버전 핸드셰이크는 로그 전용에서 접속 거부 게이트로 승격할 예정입니다.
