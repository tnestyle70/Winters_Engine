# CONQUEST 10 — Server Authority · GameSim

> 목표: “서버 권위”를 단순히 서버가 있다는 뜻으로 외우지 않고,
> 입력이 어떤 검증과 순서를 거쳐 게임의 진실이 되는지, 30Hz tick 안에서 어떤 일이 일어나는지,
> JobSystem이 서버에 어디까지 연결됐는지, 어떤 수치를 이력서에 쓸 수 있는지를 설명한다.
>
> 상태: `LEARNING` — 코드·과거 Release evidence 기반 설명과 면접 답변 작성 완료, 본인 말하기 확인 전
>
> 기준일: 2026-07-19
>
> 이번 세션 범위: 읽기 전용 코드·문서·과거 evidence 감사. 빌드·실행·새 프로파일링은 하지 않았다.

---

## 0. 가장 쉬운 결론부터

Winters 서버를 한 문장으로 말하면 다음과 같다.

> Client는 “이동하고 싶다”, “Q를 쓰고 싶다”는 요청만 보내고,
> Server의 30Hz GameRoom이 요청을 순서대로 검증해 위치·피해·쿨다운·사망을 확정한 뒤,
> Snapshot과 Event로 결과만 Client에 알려 주는 구조다.

여기서 가장 중요한 단어는 **요청**과 **확정**이다.

- Client의 클릭은 요청이다.
- Bot AI가 고른 행동도 요청이다.
- 실제 이동 성공 여부는 Server가 확정한다.
- 실제 피해량과 사망 여부도 Server가 확정한다.
- Client는 확정된 결과를 화면과 소리로 표현한다.

전체 흐름은 다음과 같다.

```text
Client Input
    ↓ 요청을 GameCommand로 직렬화
Server Command Ingress
    ↓ sequence 검사 · Move 병합 · 결정적 정렬
30Hz GameRoom Tick
    ↓ CanMove / CanCast / 사거리 / 자원 / 상태 검증
Shared GameSim
    ↓ 이동 · 전투 · 스킬 · AI · 피해 · 사망 결과 확정
Snapshot / Event
    ↓
Client Visual
    └─ 보간 · 애니메이션 · FX · UI
```

이 구조를 만든 본질은 “서버가 무조건 더 정확해서”가 아니다.

> 여러 Client가 서로 다른 진실을 만들지 못하게 **결정권을 한곳에 모은 것**이다.

---

## 1. 먼저 구분할 것: Client 병렬화와 Server 병렬화는 다르다

이전에 JobSystem을 설명할 때 다음 그림을 떠올리기 쉽다.

```text
Main Thread
  → 여러 계산을 Worker에 분배
  → 결과를 모음
  → GPU에 Draw 제출
```

이 그림은 주로 Client renderer/update에 해당한다.

Server GameSim은 보통 GPU에 Draw를 제출하지 않는다.

```text
Server Tick Thread
  → 입력 검증
  → AI / 이동 / 전투 / 피해 계산
  → 결과 병합
  → Snapshot / Event 직렬화
  → Network 전송
```

즉 Server에서 Worker의 목적은 GPU를 빨리 먹여 주는 것이 아니라 다음 둘 중 하나다.

1. 한 GameRoom의 tick 계산을 `33.333ms` 안에 끝낸다.
2. 여러 GameRoom이나 여러 독립 작업의 전체 처리량을 높인다.

이 차이를 면접에서 먼저 말하면 Client와 Server 병렬화를 섞지 않게 된다.

---

## 2. Server Authority의 본질

### 2.1 권위는 “누가 계산하나”보다 “누가 최종 결정하나”다

Client가 즉시 캐릭터를 돌려 보여 주거나 약하게 예측할 수는 있다.
그러나 예측은 진실이 아니다.

예를 들어 Client가 Q를 눌렀다고 하자.

```text
Client 생각
  “Q를 눌렀으니 맞았을 것이다.”

Server 확인
  - 실제로 살아 있는가?
  - 침묵·기절 상태가 아닌가?
  - Q 쿨다운이 끝났는가?
  - 마나가 충분한가?
  - 대상이 유효한가?
  - 사거리 안인가?
  - 현재 스킬 stage가 맞는가?
```

이 검사를 통과한 뒤에만 Server가 피해 요청과 스킬 Event를 만든다.

Client가 로컬에서 체력을 깎더라도 Server Snapshot이 다시 덮어쓰면 그 결과는 사라진다.
그래서 Client가 gameplay truth를 직접 소유하지 않도록 하는 것이 중요하다.

### 2.2 Bot도 특권이 없다

Winters의 Bot AI는 체력이나 위치를 직접 고치지 않는다.

```text
사람 입력 ─┐
           ├─→ GameCommand → 같은 CommandExecutor → GameSim
Bot AI ────┘
```

Bot도 `Move`, `Attack`, `CastSkill` 같은 GameCommand를 만든다.
따라서 사람에게 금지된 행동을 Bot만 우회해서 실행하는 두 번째 truth 경로를 만들지 않는다.

이것은 단순 코드 재사용보다 강한 규칙이다.

> 모든 행위자가 같은 검증 관문을 통과해야 replay·AI 학습·치팅 검증의 기준도 하나가 된다.

---

## 3. 프로젝트 경계는 어떻게 나뉘는가

현재 핵심 소유권은 다음과 같다.

| 영역 | 소유하는 것 | 소유하면 안 되는 것 |
|---|---|---|
| `Client` | 입력, 약한 예측, 보간, 애니메이션, FX, UI | 피해·사망·쿨다운의 최종 진실 |
| `Server` | 세션, GameRoom tick, command 접수, authoritative 실행, 복제 | Client renderer와 UI |
| `Shared/GameSim` | 전투 규칙, component, system, champion logic, 결정성 primitive | Engine·Client·Renderer·ImGui·DX 타입 |
| `Engine` | generic ECS, navigation, spatial, JobSystem 등 | LoL product 전용 gameplay truth |

현재 `Server.vcxproj`는 `Engine`과 `GameSim`을 모두 참조한다.

- Engine에서 generic ECS·navigation·spatial·JobSystem을 소비한다.
- Shared/GameSim에서 gameplay 규칙과 시스템을 소비한다.

반면 `GameSim.vcxproj`는 PreBuild에서 `Check-SharedBoundary.ps1`를 실행한다.
Shared가 Engine·Client·Server·DX 쪽으로 역참조하는 실수를 빌드 단계에서 막기 위한 장치다.

### 3.1 정직하게 말해야 할 현재 경계

Server가 Engine을 참조한다고 해서 곧바로 권위 경계가 깨진 것은 아니다.
Server가 generic runtime 기능을 사용하는 현재 구조다.

하지만 장기적으로 Server의 simulation core를 완전히 product-neutral하게 배포하거나
Linux/headless 환경으로 확장하려면 Windows·Engine 의존 범위를 계속 줄여야 한다.

현재 이력서에서 안전한 표현은 다음과 같다.

> Gameplay truth를 Shared/GameSim에 두고 Client visual과 분리했으며,
> Shared 경계 위반을 PreBuild 검사로 차단했습니다.

“Server가 Engine과 완전히 무관하다”는 표현은 현재 코드와 맞지 않는다.

---

## 4. 30Hz fixed tick은 무엇인가

### 4.1 1초를 30칸으로 자른다

Winters GameSim의 고정 시간은 다음과 같다.

```text
1초 / 30 tick = tick당 약 0.033333초 = 33.333ms
```

그래서 시스템은 실제 wall-clock delta를 제각각 받는 대신 같은 `fDt = 1/30`을 받는다.

```text
tick 100의 상태 + tick 100의 입력
    ↓
항상 tick 101의 상태
```

이 고정된 시간 단위는 replay와 결정성 검증의 기본 좌표가 된다.

### 4.2 Frame과 Tick은 같은 말이 아니다

- Client frame은 모니터에 한 장 그리는 주기다.
- Server tick은 게임 규칙을 한 단계 진행하는 주기다.

Client가 144 FPS로 그려도 Server는 30Hz일 수 있다.
Client는 Server 상태 사이를 보간해 부드럽게 보여 준다.

### 4.3 현재 overload 처리의 한계

`CGameRoom::TickThread()`는 한 tick을 실행한 뒤 다음 tick 시각까지 잔다.
그런데 계산이 예정 시각보다 늦어지면 `next = now`로 맞춘다.

즉 현재 코드는 다음과 같다.

```text
정상: Tick → 남은 시간 sleep → 다음 Tick
지연: Tick이 늦게 끝남 → 기준 시각을 현재로 재설정 → 다음 Tick
```

누락된 wall-clock 시간을 여러 번의 catch-up tick으로 한꺼번에 따라잡지는 않는다.

따라서 정확한 표현은 다음과 같다.

> Simulation dt는 항상 1/30로 고정되어 있지만,
> 과부하 시 wall-clock 진행 속도가 느려질 수 있는 구조다.

아직 tick debt, catch-up 횟수, overload 지속 시간에 대한 별도 운영 counter는 확인되지 않았다.

---

## 5. GameRoom 한 Tick에서 실제로 일어나는 일

### 5.1 큰 순서

현재 한 GameRoom tick의 큰 순서는 다음과 같다.

```text
1. Network ingress를 GameRoom으로 넘김
2. GameRoom state mutex 획득
3. pause / rewind 상태 처리
4. tickIndex 증가, TickContext 생성
5. 상태이상·강제 이동·만료 buff 정리
6. Client command drain
7. Server Bot AI가 command 생성
8. command 실행
9. cooldown·이동·전투·챔피언·AI·피해·사망 시스템 실행
10. lag history 기록
11. Nexus 사망과 게임 종료 확인
12. Event broadcast
13. client별 Snapshot build/broadcast
14. Debug keyframe capture
15. 게임 종료 시 replay finalize
```

중요한 점은 현재 이 순서가 **GameRoom의 하나의 tick thread에서 순차 실행**된다는 것이다.

### 5.2 Simulation phase의 더 자세한 순서

`Phase_SimulationSystems()` 안에서는 대략 다음 순서가 고정되어 있다.

```text
Form Override
→ Area Aura
→ Stat / Resource Regen / Buff Duration
→ Cooldown / Recall / Gold / Waypoint
→ Combat Action / Move
→ Jungle AI / Attack Chase
→ AI가 만든 command 실행
→ Champion GameSim
→ Ward / Minion Wave / Unit AI / Depenetration / Turret AI
→ Projectile
→ Damage Queue
→ Stat 재계산
→ Practice Control
→ Death / Respawn
```

왜 단순히 모든 줄을 Worker에 던질 수 없는지 이 순서가 설명해 준다.

예를 들어 다음 의존성이 있다.

```text
Command 실행 결과
    ↓
Projectile 생성
    ↓
충돌 판정
    ↓
DamageRequest 생성
    ↓
DamageQueue 적용
    ↓
Death 판정
    ↓
Event / Snapshot 생성
```

앞 단계가 만든 값을 뒤 단계가 읽는다.
순서를 무시하고 동시에 쓰면 빠르기 전에 결과가 달라진다.

---

## 6. Command ingress가 순서를 만드는 방법

Network thread에서 도착한 패킷 순서는 항상 gameplay 순서가 아니다.
패킷은 지연되거나 한꺼번에 도착할 수 있다.

Winters는 접수된 command를 다음 키로 stable sort한다.

```text
(acceptedTick, sessionId, sequenceNum)
```

뜻은 다음과 같다.

- 먼저 어느 Server tick에 받아들였는지 본다.
- 같은 tick이면 session ID로 순서를 고정한다.
- 같은 session이면 command sequence로 순서를 고정한다.

또 같은 session의 처리 대기 중인 Move가 이미 있으면 새 Move로 덮어쓴다.

```text
Move A → Move B → Move C가 tick 사이에 몰려 옴
        ↓
오래된 A·B를 모두 따라가기보다 최신 C를 남김
```

이것은 이동 입력 backlog가 쌓이는 것을 줄이는 coalescing이다.

### 6.1 sequence 검사는 무엇을 막는가

서버는 session별 command sequence를 검사한다.
같은 command를 반복 재전송해 두 번 실행하거나, 비정상 순서로 요청을 밀어 넣는 경로를 줄인다.

하지만 sequence 검사 하나가 모든 cheat를 막는 것은 아니다.
최종적으로 CommandExecutor의 상태·거리·자원·쿨다운 검증도 함께 필요하다.

---

## 7. 17개 챔피언이라는 숫자의 정확한 뜻

현재 `Shared/GameSim/Champions`에는 다음 17개 디렉터리가 있다.

```text
Annie, Ashe, Ezreal, Fiora, Garen, Irelia, Jax, Kalista, Kindred,
LeeSin, MasterYi, Riven, Sylas, Viego, Yasuo, Yone, Zed
```

GameRoom 초기화에서는 17개 모두 `RegisterHooks()`를 호출한다.

다만 tick 구조는 조금 더 정확히 말해야 한다.

- 17개 champion GameSim module이 hook을 등록한다.
- `GameRoomTick.cpp`에서 명시적으로 매 tick 호출되는 `GameSim::Tick`은 16개다.
- Garen module은 현재 hook 중심이며 별도 `GarenGameSim::Tick` 호출은 없다.

따라서 이력서의 “17개 챔피언 GameSim”은 안전하다.
“17개 champion Tick 함수를 매 tick 실행한다”는 표현은 정확하지 않다.

---

## 8. Server JobSystem은 어디까지 연결되어 있는가

### 8.1 구현되어 있는 부분

Server process에는 `CServerEntry`가 소유하는 process-wide `CJobSystem`이 있다.

실행 옵션도 존재한다.

```text
--job-mode=thread
--job-mode=fiber-shell
--job-mode=fiber-full
--job-workers=N
```

기본 worker 수는 다음 정책이다.

```text
max(1, hardware_concurrency - 6)
```

Server 시작 시 parent job과 child job을 제출하는 startup probe도 돈다.
이 probe는 mode에 따라 다음을 확인한다.

- job이 제출되고 실행되는가
- main thread가 아닌 worker에서 실행되는가
- Fiber switch와 wait/resume이 관측되는가

즉 **Server process가 JobSystem을 초기화하고 사용할 수 있는 상태**까지는 연결되어 있다.

### 8.2 아직 구현되지 않은 부분

Server 전체의 `Submit`·`Wait` 사용처를 감사하면 실제 사용은 `main.cpp`의 startup probe뿐이다.

`GameRoomTick.cpp`와 simulation phase에는 JobSystem `Submit/Wait`가 없다.
Server용 ECS Scheduler도 연결되어 있지 않다.

현재 상태를 정확히 쓰면 다음과 같다.

```text
Server JobSystem lifecycle      구현됨
Server startup worker probe    구현됨
GameRoom workload Submit       미적용
GameRoom phase Wait/merge      미적용
Server ECS Scheduler           미적용
ThreadOnly/FiberFull 제품 A/B  미검증
```

그러므로 질문의 답은 분명하다.

> 맞다. 원래 서버 GameRoom도 JobSystem pool로 병렬화하려는 방향이었지만,
> 현재는 pool 생성·수명주기·startup 검증까지만 연결됐고 실제 gameplay tick은 순차 실행이다.

### 8.3 Worker를 매 tick 생성하는 것은 아니다

오해하기 쉬운 부분이다.

현재 JobSystem은 Server 시작 때 worker thread pool을 만든다.
매 tick마다 thread를 새로 생성하는 구조가 아니다.

실제 병렬화 비용은 다음 쪽이다.

```text
Job 객체 준비
→ queue/deque 게시
→ atomic counter 갱신
→ worker 깨우기 또는 steal
→ 다른 core로 cache line 이동
→ 완료 counter 감소
→ join/wait
```

Worker 생성 비용이 매 tick 반복되는 것은 아니지만,
작은 일을 나누고 합치는 고정비는 매 dispatch마다 발생한다.

---

## 9. 현재 수치상 왜 Server 병렬화가 급하지 않은가

과거 S024 Release 5:5 Bot 장기 검증 결과는 다음과 같다.

| 항목 | Run 1 | Run 2 |
|---|---:|---:|
| tick | 54,000 | 54,000 |
| simulation time | 1,800초 | 1,800초 |
| Bot | 10 | 10 |
| p50 | 1.868ms | 1.979ms |
| p95 | 3.043ms | 3.294ms |
| p99 | 3.440ms | 3.551ms |
| max | 40.926ms | 22.644ms |
| 33.333ms deadline miss | 6 | 0 |
| Snapshot | 54,000 | 54,000 |
| Event | 89,018 | 89,018 |
| death / respawn | 20 / 20 | 20 / 20 |
| inactive Bot | 0 | 0 |
| private memory growth | 2.902MiB | 2.594MiB |
| replay finalize | 0.666초 | 0.639초 |

### 9.1 p99를 예산과 비교하면

```text
30Hz 예산 = 33.333ms

Run 1 p99 비율 = 3.440 / 33.333 = 10.320%
Run 1 p99 여유 = 89.680%

Run 2 p99 비율 = 3.551 / 33.333 = 10.653%
Run 2 p99 여유 = 89.347%
```

느린 쪽 p99를 기준으로도 약 `29.782ms`가 남고,
예산은 p99 시간의 약 `9.39배`다.

이 수치만 보면 현재 10-bot workload를 intra-room 병렬화하는 것이 1순위는 아니다.

### 9.2 그렇다고 완벽하다는 뜻은 아니다

Run 1의 최대 tick은 `40.926ms`로 30Hz 예산을 넘었다.
deadline miss는 `6/54,000 = 약 0.0111%`였다.

따라서 다음 표현은 피해야 한다.

> “모든 tick이 항상 33.333ms 안에 끝났다.”

정확한 표현은 다음과 같다.

> p99는 3.440/3.551ms였고 deadline miss는 6/0건이었습니다.
> 평균적인 여유와 드문 outlier를 함께 보존했습니다.

### 9.3 한타 때 유의미할까

“한타”라는 이름만으로는 결정할 수 없다.
한타 때 다음 값이 실제로 커지는지를 측정해야 한다.

- 동시에 판단하는 AI 수
- projectile·collision candidate 수
- DamageRequest 수
- spatial query 수
- path request 수
- Snapshot entity·field 수
- tick p95/p99/max

10-bot 5:5 soak에는 이미 전투·투사체·미니언·구조물·사망·부활이 포함됐다.
그 상태에서도 p99가 약 3.5ms였다.

따라서 현재 evidence로는 다음 판단이 맞다.

> 보통 규모의 한타라는 이유만으로 GameRoom 전체를 병렬화할 필요는 입증되지 않았다.
> Actor 수·AI 복잡도·projectile 수가 확대되어 p99가 실제 예산을 압박할 때 다시 판단해야 한다.

---

## 10. 어떤 작업은 병렬화하고, 어떤 작업은 직렬로 남겨야 하는가

### 10.1 먼저 병렬화 후보가 될 수 있는 것

다음은 입력을 읽기 전용으로 고정하고 결과를 별도 buffer에 쓸 수 있을 때 후보가 된다.

| 후보 | 가능한 이유 | 필요한 merge 규칙 |
|---|---|---|
| AI observation/decision | 여러 Bot의 snapshot을 독립적으로 읽을 수 있음 | `(entityId, command order)`로 정렬 후 command queue에 합침 |
| 독립 path query | 요청마다 결과 buffer를 분리할 수 있음 | request ID 순서로 commit |
| broad-phase candidate 생성 | cell/chunk별 읽기 작업으로 나눌 수 있음 | pair key 정렬·중복 제거 후 좁은 판정 |
| immutable replication encode | world를 직접 읽지 않고 고정 frame을 client별 encode | session ID 순으로 전송 queue commit |
| 통계·trace 후처리 | gameplay truth를 쓰지 않음 | bounded buffer와 drop counter |

공통점은 다음과 같다.

```text
Read-only input
→ Worker별 private output
→ Main owner가 결정적 순서로 merge/apply
```

### 10.2 그대로 Worker에 던지면 위험한 것

다음은 현재 구조에서 직접 병렬 write하면 안 된다.

- `CWorld` entity create/destroy
- 같은 target의 HP·shield·buff 변경
- DamageQueue apply
- Death/Respawn
- global event sequence 할당
- EntityIdMap bind/unbind
- RNG state를 공유해 소비하는 작업
- Snapshot을 만드는 동안 동시에 world를 mutate하는 작업

이것들은 순서가 gameplay 결과다.

예를 들어 두 공격이 같은 tick에 들어왔을 때
먼저 적용된 공격이 shield를 깨고 다음 공격이 HP를 깎을 수 있다.
실행 thread가 우연히 먼저 끝난 순서로 적용하면 run마다 결과가 달라질 수 있다.

### 10.3 권장 구조

```text
[Owner Tick Thread]
  1. immutable TickInput / WorldView 생성

[Worker Pool]
  2. AI decision, query, candidate 계산
  3. Worker별 private output 생성

[Owner Tick Thread]
  4. stable key로 결과 정렬
  5. GameCommand / DamageRequest / EventRequest로 변환
  6. 기존 직렬 apply phase 재사용
```

핵심은 Worker가 world truth를 직접 고치는 것이 아니라
**결정 후보를 계산하고 owner가 순서대로 반영하는 것**이다.

---

## 11. 병렬화 채택 기준

현재 Client Scheduler 경험에서 작은 작업은 dispatch 고정비에 묻혔다.
Server도 같은 실수를 반복하면 안 된다.

Server 병렬화는 다음 순서로 판단한다.

### 11.1 1단계 — 실제 scope를 잰다

최소한 다음 scope가 필요하다.

```text
Tick total
Command drain / execute
Bot AI
Move / spatial / path
Champion GameSim
Projectile
Damage / death
Snapshot build per session
Replay write
```

### 11.2 2단계 — 병렬화 전 손익분기점을 계산한다

단순 모델은 다음과 같다.

```text
병렬화 이득
= 원래 계산 시간
- (가장 느린 Worker 시간 + dispatch + queue + atomic + wake/steal + merge + wait)
```

예를 들어 어떤 Server phase가 `0.08ms`라면
4개 job으로 나누어 이론상 계산이 `0.02ms`가 되더라도
dispatch와 merge가 `0.06ms`라면 총 `0.08ms`로 이득이 없다.

반대로 독립 AI 계산이 `4ms`이고 4 Worker에서 `1.2ms`,
고정비가 `0.2ms`라면 총 `1.4ms`가 되어 의미가 생긴다.

이 숫자는 예시이며 Winters Server의 현재 실측값은 아니다.

### 11.3 3단계 — 성능뿐 아니라 결과 동일성을 검사한다

ThreadOnly와 병렬 mode를 비교할 때 최소 gate는 다음과 같다.

- same seed
- same command stream
- tick별 authoritative state hash 일치
- Snapshot/Event semantic parity
- replay/world/final-state hash 일치
- p50/p95/p99/max와 deadline miss 비교
- worker utilization, steal, wait, queue depth

성능이 좋아도 state hash가 다르면 채택하면 안 된다.

### 11.4 현재 합리적인 채택 threshold

Client 경험에서 `0.0675ms` Scheduler scope는 너무 작았다.
Server도 처음에는 다음처럼 보수적으로 후보를 거르는 편이 좋다.

```text
평시에는 직렬 유지
→ Release profile에서 특정 immutable phase가 반복적으로 0.5~1.0ms 이상
→ actor scaling 또는 한타에서 p95/p99를 실제로 압박
→ deterministic merge가 가능한 경우에만 A/B 구현
```

`0.5~1.0ms`는 현재 채택을 위한 초기 경험칙이지 기계적으로 보장된 정답은 아니다.
실제 JobSystem의 Server dispatch·merge 비용을 microbenchmark와 제품 trace에서 다시 재야 한다.

---

## 12. 과거 54,000-tick 검증이 증명한 것

S024 harness는 실제 `CGameRoom::Tick`을 run당 54,000회 호출했다.

포함된 범위는 다음과 같다.

- 10 ChampionAI, Blue/Red 5:5
- minion, structure, projectile
- movement, combat, skill, damage, death, respawn
- SnapshotBuilder와 replicated Event
- ReplayRecorder spool과 atomic finalize
- entity/resource/liveness 검사
- same-seed A/B hash 비교

두 run에서 다음 hash가 일치했다.

```text
replay hash : F172FA227ACA7576
world hash  : 3B12304F5110E999
final SHA-256:
EA8CBF81223AB0A31B785596CD31562F5973B100AFBC62BDD3AAD9765982C19F
```

### 12.1 이 검증이 증명하지 않은 것

이것도 반드시 같이 외워야 한다.

- 실제 wall-clock 30분 동안 10개 Client가 접속한 검증이 아니다.
- 30분 simulation-time을 accelerated headless로 실행했다.
- TCP/UDP socket·IOCP fanout을 통과한 full E2E가 아니다.
- GameRoom JobSystem/Fiber 병렬 실행을 검증한 것이 아니다.
- packet loss·reorder·reconnect를 주입하지 않았다.
- multi-seed·모든 champion 조합을 전수 검증한 것이 아니다.
- 현재 working tree를 이번 세션에서 다시 빌드한 결과가 아니다.

따라서 이력서에서는 “과거 Release evidence에서” 또는
“54,000-tick accelerated headless A/B에서”라는 범위를 지키는 것이 좋다.

---

## 13. Replay는 무엇을 기록하는가

현재 replay format version은 `2`다.
기록 type은 세 가지다.

```text
Snapshot
Event
Command
```

각 record에는 type, payload size, server tick, sequence가 들어간다.

### 13.1 Snapshot 기록 주기

`CReplayRecorder::ShouldRecordSnapshot()`은 tick이 바뀌거나 tool revision이 바뀌면 true다.
정상 진행 중에는 tick이 매번 바뀌므로 replay Snapshot은 사실상 매 tick 기록된다.

S024에서도 run당 정확히 Snapshot `54,000개`가 기록됐다.

### 13.2 Bot command가 replay command count에 없는 이유

Bot AI command는 replay command journal에 저장하지 않는다.
같은 seed와 같은 state에서 Bot이 결정적으로 다시 생성된다는 계약을 사용한다.

S024의 external command 수는 `0`이었다.
Bot이 아무 행동도 하지 않았다는 뜻이 아니다.

### 13.3 파일 저장 방식

Replay는 모든 byte를 RAM vector에 계속 쌓지 않는다.

```text
temp spool에 append
→ 종료 시 header 확정
→ publishing temp file로 copy
→ 파일 크기 확인
→ MoveFileExW(REPLACE_EXISTING | WRITE_THROUGH)
→ 최종 경로로 atomic publish
```

이 변경의 이유는 54,000 tick에서 replay가 run당 `1,420,783,432B`까지 커졌기 때문이다.

환산하면 다음과 같다.

```text
tick당 약 26,311B
simulation-time 초당 약 0.753MiB
총 record 143,018개 = tick당 약 2.648 record
```

spool은 RAM의 시간 비례 증가를 막았지만,
replay payload 자체가 큰 문제는 남아 있다.

그래서 Server 최적화 우선순위는 Job dispatch보다
Snapshot payload diet·필드 제거·AOI·delta가 먼저일 수 있다.

---

## 14. 결정성을 만드는 장치

### 14.1 고정 시간

`DeterministicTime`은 30Hz fixed dt와 tick↔second 변환을 제공한다.
wall-clock 흔들림이 gameplay 수식으로 들어가는 것을 줄인다.

### 14.2 상태를 가진 RNG

`DeterministicRng`는 xorshift64 state를 사용한다.
GameRoom 기본 seed는 `0xC0FFEE`이며 state를 저장·복원할 수 있다.

같은 seed에서 같은 순서로 RNG를 소비해야 같은 결과가 나온다.
그래서 Worker가 하나의 RNG state를 경쟁적으로 소비하게 만들면 안 된다.

### 14.3 정렬된 entity 순회

순서에 민감한 system은 entity를 수집한 뒤 EntityID로 정렬한다.
container 내부 배치나 `unordered_map` 순회 순서가 gameplay 결과가 되지 않도록 하기 위해서다.

### 14.4 raw checkpoint의 padding 문제

과거 same-seed A/B에서 의미 있는 field는 같지만 raw world hash가 달라진 적이 있었다.
원인은 C++ struct의 implicit padding byte였다.

최종 감사에서 남아 있던 차이는 다음과 같았다.

- `VisibilityComponent`: 2B × 10 entities
- `ZedSimComponent`: 3B × 2 entities
- 합계 26B

이를 명시적인 zero-reserved field로 바꾸고 `sizeof`·`offsetof` assertion과 keyframe version을 올렸다.
그 뒤 54,000-tick A/B에서 replay/world/raw final-state가 모두 일치했다.

이 경험의 본질은 다음과 같다.

> Gameplay 의미가 같아도 raw object representation은 padding 때문에 다를 수 있다.
> Byte-identical checkpoint를 계약으로 삼으려면 padding과 ABI까지 관리해야 한다.

### 14.5 현재 결정성의 정직한 한계

현재 Server와 GameSim은 C++20, `/fp:precise`를 사용한다.
그러나 이것만으로 x86과 ARM, MSVC와 Clang 사이의 bitwise determinism이 자동 보장되지는 않는다.

현재 강한 증거는 **같은 host/build 조건의 same-seed A/B**다.
cross-platform bit-identical determinism을 검증했다고 말하면 안 된다.

---

## 15. Keyframe과 Chrono Break

현재 source의 world keyframe version은 `5`다.
과거 S024 evidence 당시에는 version `4`였으므로 둘을 구분해야 한다.

GameRoom의 keyframe rewind는 `_DEBUG` 안에 있다.

```text
30 tick마다 1개 capture = 1초마다 1개
capacity 90개
→ 최대 약 90초 window
```

keyframe은 다음을 포함한다.

- EntityManager slot/free-list/alive state
- 등록된 component store
- RNG state
- EntityIdMap
- tick index
- room-owned minion wave, turret activation, practice state 일부

현재 source 감사 기준 keyframe 관련 등록 호출은 102곳이다.
이 숫자는 source call-site count이며 이번 세션에서 runtime registry count를 실행 확인한 값은 아니다.

### 15.1 restore의 중요한 계약

restore는 전체 blob을 먼저 검증하고 staged world에 복원한 뒤 commit한다.
실패하면 기존 world·RNG·EntityIdMap·tick을 바꾸지 않는 strong failure guarantee를 지향한다.

restore가 성공하면 다음을 정리한다.

- command ingress와 pending command
- lag history
- action/replay tracking
- 미래 keyframe
- spatial index 재구축
- timeline epoch/branch 증가
- simulation pause

### 15.2 정확한 이력서 경계

안전한 표현:

> Debug live-authoring 환경에서 1초 간격 keyframe 90개와 branch identity를 구성해
> 최대 90초 rewind 기반 AI·밸런스 비교 경로를 만들었습니다.

피해야 할 표현:

> “Release production 서버가 언제나 90초 되감기를 지원한다.”

또 현재 Chrono는 keyframe restore와 branch rebase가 중심이다.
keyframe 직후부터 임의 tick까지 모든 command를 완전 재실행하는 exact time-travel debugger라고 과장하면 안 된다.

---

## 16. Lag compensation의 현재 정확한 상태

`CLagCompensation`은 30Hz에서 최대 200ms의 history를 유지한다.

```text
0.2초 × 30 tick/초 = 6 tick
```

history에는 entity의 transform·HP·dead 상태가 generation-aware하게 기록된다.

그러나 현재 incoming command의 `rewindTicks`는 `0`으로 설정된다.
즉 Client latency를 계산해 과거 6 tick으로 되감아 hitscan을 판정하는 경로는 아직 연결되지 않았다.

현재 projectile collision에서는 이전 tick의 target motion을 swept collision에 사용한다.
이것은 빠르게 움직이는 target을 한 tick 사이에 통과하는 tunneling을 줄이는 장치이지,
고핑 유저 전체를 위한 200ms rewind hit validation과는 다르다.

따라서 정확한 표현은 다음과 같다.

> 30Hz 기준 6-tick/200ms transform history를 구축하고 projectile의 이전-tick swept collision에 사용했으며,
> Client command latency rewind는 후속 연결 과제로 남겨 두었습니다.

기존 이력서의 “고핑 유저 판정을 200ms 지연 보상으로 풀었다”는 문장은 현재 코드보다 강하므로 수정해야 한다.

---

## 17. 현재 Server의 가장 큰 기술 부채

### 17.1 GameRoom JobSystem 미연결

Pool과 startup probe는 있지만 gameplay workload는 Submit하지 않는다.

### 17.2 Tick overload 정책과 계측 부족

과부하 시 catch-up 없이 wall-clock 진행이 늦어질 수 있다.
tick debt·연속 miss·phase별 tail 원인을 운영 지표로 남길 필요가 있다.

### 17.3 Full Snapshot 비용

Snapshot은 session별 ack·your entity·feedback이 달라 client마다 개별 Build된다.
immutable common frame과 client patch를 분리하지 않아 중복 계산·payload가 크다.

### 17.4 Replay 크기

S024에서는 30분 simulation-time에 run당 약 1.42GB였다.
spool로 RAM 문제는 줄였지만 disk·upload·보존 비용은 별도 문제다.

### 17.5 Lag rewind 미연결

history는 있으나 Client RTT/tick 추정→rewindTicks→authoritative validation 경로가 없다.

### 17.6 Debug-only Chrono

90초 rewind는 강력한 개발 도구지만 현재 `_DEBUG` 범위다.
Release 운영 기능처럼 설명하지 않아야 한다.

---

## 18. 앞으로 Server 병렬화를 적용한다면

구현을 시작하기 전 계획은 다음 순서가 안전하다.

### Stage 0 — Baseline을 다시 고정한다

- 현재 working tree Release source freshness build
- 10-bot 54,000-tick A/B 재실행
- phase별 median/p95/p99/max
- JobSystem dispatch·wait microbenchmark
- replay/world/final-state hash baseline

### Stage 1 — World write를 분리한다

- AI/Path/Spatial candidate가 world를 직접 쓰는 경로 조사
- immutable TickView 정의
- worker-local output buffer 정의
- stable merge key 정의
- owner-only entity create/destroy와 RNG 규칙 고정

### Stage 2 — 가장 큰 read-mostly phase 하나만 A/B한다

초기 후보는 다음 순서가 합리적이다.

1. Bot AI observation/decision
2. 독립 path query
3. immutable replication encode
4. spatial broad-phase candidate generation

작은 phase 여러 개를 한꺼번에 job화하지 않는다.

### Stage 3 — 결정성 gate를 먼저 통과한다

- ThreadOnly vs FiberFull same-seed hash
- worker count 1/2/4/N parity
- replay/Snapshot/Event semantic parity
- owner/thief scheduling 반복에도 결과 동일

### Stage 4 — Release 성능으로 채택 여부를 정한다

- tick p50/p95/p99/max
- deadline miss와 연속 miss
- worker busy/idle/steal/wait
- dispatch job count와 평균 job duration
- cache miss 가능성을 보여 주는 간접 counter
- actor count 10→확대 시 scaling

성능 개선이 반복 실행 편차보다 작으면 원복하거나 feature flag 상태로 유지한다.

### Stage 5 — Network와 함께 닫는다

- 실제 TCP/UDP client fanout
- packet loss/reorder/reconnect
- Snapshot payload diet 전후
- shutdown 중 outstanding job·session lifetime
- Debug/Release 모두 기능 gate, Release에서 성능 acceptance

이 단계들은 이번 세션에서 실행하지 않았다.

---

## 19. 이력서 문구

### 19.1 Server Authority 핵심형

> 17개 챔피언 모듈과 Bot AI가 동일한 GameCommand 검증 관문을 통과하는 30Hz 서버 권위 GameSim을 구축하고, 위치·피해·쿨다운·사망을 Server/Shared에서만 확정한 뒤 Snapshot/Event로 Client 표현과 분리했습니다.

### 19.2 수치형

> 실제 CGameRoom의 10-bot 5:5 전투를 54,000 tick씩 두 차례 accelerated headless 실행해 p99 `3.440/3.551ms`, deadline miss `6/0`, death/respawn `20/20`, replay/world/final-state hash 일치를 검증했습니다. 30Hz `33.333ms` 예산 대비 p99 약 `89.3%`의 여유를 확인했습니다.

### 19.3 결정성 문제 해결형

> Same-seed A/B의 의미 상태는 같지만 C++ implicit padding으로 raw checkpoint hash가 달라지는 문제를 byte offset까지 추적해 26B의 잔여 drift를 zero-reserved field와 ABI assertion으로 제거하고, 54,000-tick replay·world·raw final-state hash 일치를 복원했습니다.

### 19.4 Replay/lifetime형

> 30분 simulation-time replay가 run당 `1.42GB`까지 증가하는 문제를 RAM 누적 대신 append-only spool과 크기 검증·원자 publish 구조로 전환해, private memory 증가를 `2.594~2.902MiB`, finalize를 `0.639~0.666초`로 유지했습니다.

### 19.5 JobSystem 현재 상태를 포함한 정직한 문구

> Server process에 C++20 JobSystem의 worker pool·Thread/Fiber 실행 모드·startup probe를 연결했지만, 10-bot GameRoom p99가 `3.551ms`로 30Hz 예산의 `10.7%`에 불과해 gameplay phase jobification은 보류했습니다. 실제 병렬화는 immutable AI/query/replication workload와 결정적 merge가 확보될 때 채택하도록 기준을 세웠습니다.

### 19.6 한 문장 압축형

> 30Hz 서버 권위 GameSim을 17개 챔피언과 Bot의 단일 GameCommand 경로로 구성하고, 10-bot 54,000-tick A/B에서 p99 `3.440/3.551ms`, deadline miss `6/0`, 결정론 hash 일치를 검증해 현재는 순차 owner를 유지하고 큰 immutable workload만 병렬화하는 기준을 수립했습니다.

---

## 20. 이력서에서 쓰면 안 되는 문장

| 피해야 할 표현 | 이유 | 안전한 표현 |
|---|---|---|
| Server GameRoom도 JobSystem 병렬화 완료 | startup probe만 사용 | Server pool/lifecycle/probe 완료, GameRoom jobification 미적용 |
| Worker thread를 매 tick 생성해서 느렸다 | pool은 시작 시 생성 | job dispatch·queue·atomic·merge·wait 고정비가 작은 계산을 상쇄 |
| 30분 실시간 5:5 서버 soak | accelerated headless | 30분 simulation-time, 54,000-tick A/B |
| 모든 tick이 33.333ms 이내 | max 40.926ms, miss 6건 | p99와 miss를 함께 제시 |
| 고핑 판정을 200ms rewind로 해결 | rewindTicks는 현재 0 | 6-tick history와 previous-tick swept collision 구현, latency rewind 후속 |
| Release에서 90초 Chrono 지원 | `_DEBUG` 경로 | Debug authoring용 1초 간격×90 keyframe |
| 17개 GameSim Tick을 매 tick 호출 | explicit Tick은 16개 | 17개 champion module/hook 등록, 16개 explicit Tick |
| cross-platform bitwise deterministic | same-host/build evidence | same-seed A/B replay/world/final hash 일치 |
| 현재 working tree가 모두 PASS | 이번 세션은 실행 안 함 | 과거 S024 Release evidence가 PASS |

---

## 21. 면접 답변

### 21.1 30초 답변

> Winters는 Client가 입력만 보내고 Server의 30Hz GameRoom이 GameCommand를 검증해 이동·피해·쿨다운·사망을 확정하는 서버 권위 구조입니다. 17개 챔피언 모듈과 Bot도 같은 command 관문을 사용합니다. 10-bot 54,000-tick A/B에서 p99 3.440/3.551ms와 결정론 hash 일치를 확인했습니다. Server JobSystem은 pool과 startup probe까지 연결됐지만 GameRoom은 아직 순차 실행이고, 현재 p99가 33.333ms 예산의 약 10.7%라 큰 immutable workload가 생길 때만 병렬화할 계획입니다.

### 21.2 90초 답변

> Server Authority의 핵심은 Server가 있다는 것이 아니라 최종 결정권이 한곳에 있다는 점입니다. Client와 Bot은 Move나 CastSkill GameCommand만 만들고, Server는 accepted tick·session·sequence로 순서를 고정한 뒤 같은 CommandExecutor에서 상태·쿨다운·자원·거리 검증을 합니다. 통과한 결과만 30Hz GameSim에서 이동·전투·피해·사망으로 반영하고 Snapshot과 Event로 Client에 보냅니다.
>
> 실제 10-bot CGameRoom을 54,000 tick씩 두 번 accelerated headless로 돌렸을 때 p99가 3.440/3.551ms였고 deadline miss는 6/0건이었습니다. replay·world·final-state hash도 같았습니다. 30Hz 예산은 33.333ms라 p99 기준 약 89% 여유가 있었습니다.
>
> JobSystem 자체는 Server 시작 시 worker pool을 만들고 Thread/Fiber mode를 startup probe로 검증하지만 실제 GameRoom Submit/Wait는 아직 없습니다. 피해·사망처럼 순서가 결과인 부분을 섣불리 나누기보다 AI observation, path query, replication encode처럼 read-only input과 deterministic merge가 가능한 큰 작업부터 실측 A/B하고, hash가 같고 tail latency가 반복 편차보다 유의미하게 줄 때만 채택하겠습니다.

### 21.3 “왜 아직 서버 병렬화를 안 했나요?”

> 구현을 못 해서 숨긴 것이 아니라 현재 손익과 정확성 위험을 분리해 판단했습니다. 10-bot Release p99가 3.551ms로 30Hz 예산의 10.7%였고, GameSim의 Damage→Death→Event는 순서가 결과입니다. 작은 system을 job으로 쪼개면 dispatch·atomic·merge·wait 비용에 묻힐 수 있으므로, 먼저 actor scaling에서 실제로 커지는 read-mostly phase를 측정하고 immutable snapshot과 deterministic merge를 만든 뒤 A/B하는 것이 맞다고 판단했습니다.

### 21.4 “한타가 벌어지면 병렬화가 필요하지 않나요?”

> 한타라는 이름이 아니라 projectile·collision·DamageRequest·AI decision 수와 tick p95/p99가 기준입니다. 기존 10-bot soak에도 전투와 투사체, 미니언, 구조물, 사망과 부활이 포함됐지만 p99가 약 3.5ms였습니다. Actor나 projectile 규모를 키웠을 때 특정 immutable phase가 반복적으로 0.5~1ms 이상이고 tail을 압박하면 그때 병렬화 후보가 됩니다.

### 21.5 “결정론은 어떻게 보장했나요?”

> 시간은 30Hz tick 정수로, 난수는 state를 저장할 수 있는 xorshift64로, 순서 민감 entity는 ID 정렬로 고정했습니다. 그리고 same-seed 54,000-tick A/B에서 replay/world/final-state hash를 비교했습니다. 그 과정에서 의미 field는 같아도 C++ padding 26B 때문에 raw hash가 달라지는 문제를 찾아 zero-reserved field와 ABI assertion으로 닫았습니다. 다만 이 증거는 같은 host/build 조건이며 cross-platform bitwise determinism까지 주장하지 않습니다.

### 21.6 “200ms lag compensation이 완성됐나요?”

> 30Hz 기준 6-tick transform/HP/dead history는 있고 projectile의 previous-tick swept collision에 사용합니다. 하지만 Client command의 rewindTicks는 현재 0이라 RTT를 반영한 과거 hit validation은 아직 연결되지 않았습니다. 따라서 history 기반은 구현됐지만 full latency rewind는 후속 과제라고 설명하는 것이 정확합니다.

---

## 22. 본인 이해 확인 문제

아래 질문에 문서를 보지 않고 답할 수 있어야 `MASTERED`로 올린다.

1. Server Authority에서 Client가 소유하는 것과 Server가 소유하는 것은 무엇인가?
2. Bot AI가 world를 직접 수정하지 않고 GameCommand를 만드는 이유는 무엇인가?
3. 30Hz tick budget은 왜 33.333ms인가?
4. 현재 TickThread가 deadline을 넘기면 catch-up tick을 실행하는가?
5. command를 `(acceptedTick, sessionId, sequenceNum)`으로 정렬하는 이유는 무엇인가?
6. 17개 champion module과 16개 explicit Tick의 차이는 무엇인가?
7. Server JobSystem에서 구현된 것과 미구현된 것을 각각 말할 수 있는가?
8. worker thread를 매 tick 생성한다는 설명이 왜 틀렸는가?
9. p99 3.551ms는 33.333ms 예산의 몇 %인가?
10. deadline miss 6건을 숨기면 왜 안 되는가?
11. DamageQueue와 Death를 무작정 병렬화하면 왜 결정성이 깨질 수 있는가?
12. Worker가 private output을 만들고 owner가 stable merge해야 하는 이유는 무엇인가?
13. 54,000-tick 검증은 무엇을 포함했고 무엇을 포함하지 않았는가?
14. replay가 1.42GB였지만 private memory가 약 3MiB만 증가한 이유는 무엇인가?
15. raw checkpoint padding 26B 문제의 본질은 무엇인가?
16. Chrono 90초 window가 Release 기능이라고 말하면 왜 틀리는가?
17. 200ms history와 full client-latency rewind는 어떻게 다른가?
18. 현재 수치에서 Server 병렬화보다 우선할 수 있는 최적화는 무엇인가?

---

## 23. 근거 파일

### Current source

- `Server/Private/Game/GameRoomTick.cpp`
- `Server/Private/Game/GameRoomCommands.cpp`
- `Server/Private/Game/GameRoomReplication.cpp`
- `Server/Private/Game/GameRoom.cpp`
- `Server/Private/Game/ServerEntry.cpp`
- `Server/Private/main.cpp`
- `Server/Private/Game/ReplayRecorder.cpp`
- `Server/Private/Game/SnapshotBuilder.cpp`
- `Server/Private/Security/LagCompensation.cpp`
- `Server/Private/Game/CommandIngress.cpp`
- `Shared/GameSim/Core/Determinism/DeterministicTime.h`
- `Shared/GameSim/Core/Determinism/DeterministicRng.h`
- `Shared/GameSim/Systems/DeterministicEntityIterator/DeterministicEntityIterator.h`
- `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- `Shared/Replay/ReplayFormat.h`
- `Server/Include/Server.vcxproj`
- `Shared/GameSim/Include/GameSim.vcxproj`

### Historical measured evidence

- `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md`
- `.md/build/evidence/s024_bot_soak/release_ticks_54000_seed_42_20260714_032420_855_acca44c0`
- `Tools/Harness/GameRoomBotMatchSoak.cpp`
- `Tools/Harness/RunGameRoomBotMatchSoak.ps1`
- `Tools/SimLab/main.cpp`

---

## 24. 이 도메인의 최종 한 줄

> Winters Server는 30Hz 단일 owner tick에서 17개 champion module과 Bot의 GameCommand를 검증·실행하고 Snapshot/Event/Replay를 만드는 서버 권위 GameSim이다. 10-bot 54,000-tick A/B에서 p99 약 3.5ms와 결정론을 검증했기 때문에 현재는 순차 적용을 유지하며, Server JobSystem은 lifecycle/probe 이후 큰 immutable workload와 deterministic merge가 준비될 때 제품에 연결하는 것이 맞다.
