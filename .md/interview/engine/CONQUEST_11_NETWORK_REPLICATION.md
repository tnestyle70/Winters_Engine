# CONQUEST 11 — Network · IOCP · Snapshot · Event · Replication

> 목표: “IOCP와 UDP를 구현했습니다”에서 멈추지 않고, **패킷이 게임 상태가 되는 전체 흐름**, 현재 구현 범위, 실제 수치, 병목의 본질, 서버 JobSystem 적용 순서를 내 말로 설명한다.
>
> 기준일: 2026-07-19  
> 검토 범위: 현재 로컬 소스 read-only 감사 + 2026-07-13 보존 측정/스모크 보고서  
> 주의: 이번 정복에서는 소스 수정·빌드·실행을 하지 않았다. “현재 코드에 존재”와 “과거 산출물에서 실행 검증”을 분리한다.

---

## 0. 제일 쉬운 결론부터

Winters 네트워크를 한 문장으로 말하면 다음과 같다.

> 서버가 30Hz로 게임의 정답을 만든 뒤, 계속 유지되는 상태는 `Snapshot`, 한 번 발생한 사실은 `Event`로 보내고, 클라이언트는 이를 메인 게임 스레드에서 검증·적용해 화면만 재생한다.

여기에는 서로 다른 네 가지 문제가 들어 있다.

| 문제 | 쉬운 뜻 | Winters의 답 |
|---|---|---|
| Transport | 바이트를 어떻게 옮길까? | 기본 TCP IOCP, 선택형 UDP IOCP vertical slice |
| Reliability | 유실·중복·순서 뒤바뀜을 어떻게 다룰까? | packet lane별 ReliableOrdered / UnreliableSequenced |
| Replication | 무엇을 보낼까? | 지속 상태 Snapshot + 순간 사실 Event |
| Application | 받은 데이터를 게임 화면에 어떻게 반영할까? | SnapshotApplier + EventApplier + 보간/예측 보호 |

가장 중요한 현재 판정은 다음과 같다.

| 항목 | 현재 판정 |
|---|---|
| TCP | 기본 transport이며 현재 제품 기준선 |
| UDP | 실제 IOCP·handshake·fragment·ACK·재전송이 있는 개발 vertical slice |
| UDP production 전환 | 아직 아님. post-handshake MAC/AEAD와 congestion pacing 등이 남음 |
| Snapshot | 30Hz full snapshot, 수신자마다 다시 빌드, `deltaBaseTick=0` |
| AOI/팀 시야 필터 | 계획은 있으나 현재 SnapshotBuilder에는 미반영 |
| Snapshot schema | `EntitySnapshot` 128 fields, root `Snapshot` 28 fields |
| Event | schema는 19종이지만 현재 서버 serializer는 7종, 클라이언트 switch는 그중 6종을 적용 |
| 서버 병렬 인코딩 | 아직 미구현. GameRoom에서 수신자별로 직렬 Build |
| 과거 payload 수치 | 2026-07-13 replay v1 표본 기준 p95 19,808B. 현재 HEAD 재측정값은 아님 |

즉, 지금 가장 먼저 해결할 것은 “UDP를 더 복잡하게 만드는 것”이나 “worker를 당장 많이 붙이는 것”이 아니다.

```text
현재 HEAD payload 재측정
→ production Snapshot에서 debug 데이터 분리
→ 팀 시야/AOI
→ quantization/change mask/delta
→ 보안·pacing production gate
→ 공통 immutable replication frame
→ 수신자별 encode job 병렬화
```

왜 이 순서인지 끝까지 풀어 보자.

---

## 1. Transport와 Replication은 다른 문제다

### 1.1 Transport는 택배 회사다

TCP와 UDP는 “상자 안에 무엇을 넣을지”를 결정하지 않는다. 상자를 어떻게 옮길지만 정한다.

- TCP: 순서와 재전송을 운영체제가 보장하는 연결형 byte stream
- UDP: datagram 단위로 보내며 유실·중복·순서 정책을 애플리케이션이 설계

### 1.2 Replication은 상자 내용이다

Replication은 서버의 어떤 진실을 누구에게, 얼마나 자주, 어떤 형태로 복사할지 정한다.

- 위치·HP·쿨다운처럼 계속 존재하는 값: Snapshot
- 피해 숫자·투사체 충돌·FX 발화처럼 한 번 일어난 사실: Event

### 1.3 그래서 “UDP로 바꾸면 네트워크 최적화”는 반만 맞다

20KB짜리 Snapshot을 TCP에서 UDP로 옮겨도 20KB라는 내용물은 거의 그대로다. 오히려 UDP에서는 1,200B datagram에 맞춰 여러 fragment로 쪼개고 ACK도 처리해야 한다.

Winters의 2026-07-13 표본에서 p95 Snapshot은 19,808B였다.

```text
19,808B / fragment data 1,144B
→ ceil(17.31)
→ 18 datagrams
```

Transport 교체보다 payload diet가 먼저인 이유다.

---

## 2. 패킷 하나가 화면이 되기까지

```mermaid
flowchart LR
    I["Client input"] --> C["FlatBuffers CommandBatch"]
    C --> T["TCP or UDP transport"]
    T --> V["Frame parse + FlatBuffers verify"]
    V --> Q["Command ingress"]
    Q --> S["30Hz authoritative GameRoom"]
    S --> E["Event: one-shot fact"]
    S --> P["Snapshot: persistent state"]
    E --> N["SessionHub + transport queue"]
    P --> N
    N --> CP["Client receive queue"]
    CP --> A["SnapshotApplier / EventApplier"]
    A --> R["Interpolation, animation, FX, UI"]
```

쉽게 시간 순서로 말하면 다음과 같다.

1. 클라이언트가 이동·스킬 입력을 `CommandBatch`로 만든다.
2. TCP 또는 UDP가 바이트를 서버로 옮긴다.
3. 서버는 envelope/UDP header와 FlatBuffers payload를 검증한다.
4. 명령 sequence의 중복·과거·비정상 점프를 거른다.
5. 명령을 tick 경계에서 정렬해 GameRoom이 실행한다.
6. 서버가 피해·위치·상태의 정답을 만든다.
7. 순간 사실은 Event, 현재 상태는 Snapshot으로 직렬화한다.
8. 클라이언트 수신 스레드는 payload를 queue에 놓는다.
9. 게임 스레드가 queue를 pump하며 Snapshot/Event를 ECS와 연출에 적용한다.

핵심은 네트워크 worker가 클라이언트 World를 직접 건드리지 않는다는 점이다. 수신과 게임 상태 변경 사이에 queue/pump 경계가 있다.

---

## 3. TCP 경로 — 현재 기본선

### 3.1 서버는 IOCP worker 4개를 시작한다

`Server/Private/main.cpp`의 기본 network mode는 `Tcp`다. TCP core는 port `9000`, worker `4`로 생성된다.

`CIOCPCore`가 하는 일은 다음과 같다.

- `CreateIoCompletionPort`
- `SOCK_STREAM / IPPROTO_TCP`
- `AcceptEx` 함수 포인터 로드
- Accept 4개 선게시
- worker 4개가 `GetQueuedCompletionStatus` 대기
- 연결마다 overlapped `WSARecv / WSASend`
- `TCP_NODELAY` 설정

IOCP worker는 “게임 계산 worker”가 아니다. 소켓 I/O 완료를 처리하는 worker다.

```text
IOCP worker
= recv/send가 완료됐다는 운영체제 통지를 처리

JobSystem worker
= CPU 계산 job을 가져가 실행
```

둘 다 worker thread라는 이름을 쓰지만 책임이 다르다.

### 3.2 TCP는 byte stream이므로 frame parser가 필요하다

TCP는 `send()` 한 번과 `recv()` 한 번의 경계를 보존하지 않는다.

예를 들어 서버가 A, B 두 packet을 보냈어도 클라이언트는 다음처럼 받을 수 있다.

```text
recv #1: A의 앞부분
recv #2: A의 나머지 + B 전체
```

그래서 Winters는 16B `PacketHeader`를 둔다.

| 필드 | 의미 |
|---|---|
| magic | Winters packet인지 확인 |
| version | TCP envelope version, 현재 1 |
| type | Command/Snapshot/Event 등 |
| flags | compressed/encrypted 예약 |
| payloadSize | frame 끝 위치 |
| sequence | application sequence |

최대 payload는 64KiB다. `FrameParser`가 불완전 frame이면 기다리고, 완전하면 분리하며, magic/version/size가 잘못되면 invalid로 종료한다.

### 3.3 TCP send queue도 무한하지 않다

서버 `CSession`의 TCP send queue는 다음으로 제한된다.

- 최대 256 packets
- 최대 8MiB
- 동시에 outstanding `WSASend` 하나
- partial completion이면 `m_sendOffset` 뒤의 나머지만 다시 전송

이 제한은 느린 클라이언트가 서버 메모리를 끝없이 잡아먹지 못하게 한다.

### 3.4 TCP의 현재 불완전 경계

- TCP flags에 Compressed/Encrypted가 정의돼 있지만 현재 `WrapEnvelope`는 둘 다 사용하지 않는다.
- 클라이언트 TCP send는 blocking `send()`이며 입력 단일 스레드를 가정한다.
- 클라이언트 TCP `m_pendingFrames`에는 UDP처럼 명시적인 count/byte cap이 없다.
- TCP inbound는 IOCP worker에서 dispatcher까지 직접 들어오고, UDP처럼 전부 tick ingress queue로 통합된 구조는 아니다.

다만 `CommandIngress` 자체는 mutex로 payload를 owned wire 값으로 복사한다. 종료할 때도 TCP/UDP ingress producer를 먼저 join한 후 GameRoom을 멈춘다.

---

## 4. UDP v3 경로 — 구현된 개발 vertical slice

### 4.1 Wire 숫자

현재 UDP wire 계약은 다음과 같다.

| 항목 | 값 |
|---|---:|
| protocol version | 3 |
| datagram budget | 1,200B |
| packet header | 40B |
| unfragmented payload max | 1,160B |
| fragment header | 16B |
| fragment data max | 1,144B |
| logical message max | 64KiB |
| fragments per message max | 64 |

계산은 간단하다.

```text
1,200 - 40 = 1,160B
1,200 - 40 - 16 = 1,144B
```

`UdpPacketHeader`를 raw struct `memcpy`하지 않는다. codec이 각 필드를 명시적으로 wire byte order로 인코딩한다. 컴파일러 padding과 플랫폼 ABI가 wire 계약이 되는 일을 막기 위해서다.

### 4.2 Packet sequence와 Message sequence가 따로 있다

큰 Snapshot 하나가 18개 datagram으로 쪼개질 수 있다.

- packet sequence: 각 datagram의 ACK·중복·재전송 식별
- message sequence: fragment를 다시 하나의 논리 메시지로 합치고 순서를 정하는 식별

이 둘을 하나로 합치면 “18개 중 17개가 왔는데 Snapshot 몇 번인가?”와 “datagram 412번을 받았는가?”를 구분하기 어렵다.

---

## 5. 왜 lane을 나눴는가

현재 정책은 다음과 같다.

| Lane | Delivery | 이유 |
|---|---|---|
| Control | ReliableOrdered | handshake·disconnect·start는 잃으면 안 됨 |
| Lobby | ReliableOrdered | 로비 상태와 명령 순서 보존 |
| Command | ReliableOrdered | 사용자 입력 유실 방지 |
| Event | ReliableOrdered | 한 번뿐인 피해·FX 사실 보존 |
| Snapshot | UnreliableSequenced | 오래된 상태보다 최신 상태 우선 |
| Heartbeat | UnreliableSequenced | 다음 heartbeat가 이전 것을 대체 |

### 5.1 Snapshot을 reliable로 보내지 않는 이유

tick 100 Snapshot을 잃었는데 tick 101 Snapshot이 도착했다면, tick 100을 다시 받느라 기다릴 이유가 적다. 101이 더 최신의 현재 상태이기 때문이다.

```text
Snapshot 100 lost
Snapshot 101 arrived
→ 100 재전송을 기다리지 않고 101 적용
```

클라이언트 UDP pending queue도 새 Snapshot이 들어오면 아직 적용되지 않은 이전 Snapshot을 제거한다. reassembly에서도 더 새로운 unreliable message가 오면 같은 type/lane의 오래된 미완성 조각을 정리한다.

### 5.2 Event를 reliable로 보내는 이유

“HP가 500이다”는 다음 Snapshot이 다시 말해 줄 수 있다. 하지만 “치명타 숫자 FX를 한 번 띄워라”는 Event를 잃으면 다음 Snapshot이 그 순간을 되살리지 못할 수 있다.

그래서 Event는 reliable ordered다.

### 5.3 lane 분리의 장점과 비용

장점:

- Snapshot 폭주가 Control/Event의 ACK window를 밀어내지 않는다.
- packet type마다 유실 정책을 다르게 둘 수 있다.
- reliable ordered gap이 Snapshot 최신 상태를 막지 않는다.

비용:

- lane 사이에는 하나의 전역 순서가 없다.
- 같은 tick의 Snapshot과 Event 중 무엇이 먼저 클라이언트에 도착할지 보장되지 않는다.
- application layer가 cross-lane reconciliation을 설계해야 한다.

---

## 6. UDP handshake와 인증

### 6.1 현재 handshake

```text
ClientHello(nonce)
→ ServerRetry(stateless HMAC cookie)
→ ClientConnect(cookie + match ticket)
→ ServerAccept(connectionId + generation)
→ ClientConfirm
→ application traffic 활성화
```

### 6.2 왜 ServerRetry cookie가 필요한가

공격자가 출발지 주소를 위조해 ClientHello를 대량 전송할 수 있다. 서버가 첫 packet만 보고 큰 peer state를 만들면 메모리 공격을 받는다.

그래서 서버는 먼저 endpoint·nonce·30초 bucket을 HMAC한 cookie를 돌려준다. 클라이언트가 같은 endpoint에서 cookie를 되돌려 보내야 peer state를 만든다.

현재 cookie 검증은 다음을 포함한다.

- IPv4 address + port
- client nonce
- 30초 time bucket
- 현재 또는 직전 bucket 허용
- HMAC-SHA256
- constant-time 비교

### 6.3 Match ticket

현재 서버 소스에는 signed ticket validator가 있다.

- secret 최소 32B
- `WINTERS_MATCH_TICKET_SECRET`
- `WINTERS_GAME_SESSION_ID`
- 기본 TTL 300초, 최대 3,600초
- ticket format `v1.payload.signature`
- HMAC-SHA256 signature
- match/user UUID, game session, expiry 검증

Debug에서만 `--udp-dev-allow-empty-ticket`를 사용할 수 있고 Release는 이를 거절한다.

### 6.4 그래도 production 완료가 아닌 이유

인증된 handshake와 인증된 모든 datagram은 다른 문제다.

현재 서버가 직접 출력하는 경고는 다음 한계를 명시한다.

- post-handshake datagram MAC/AEAD 미완성
- congestion pacing 미완성

추가 경계:

- IPv4 전용
- endpoint가 address+port exact match라 authenticated NAT rebinding 없음
- IPv6 없음
- graceful close ACK보다 idle timeout 의존

따라서 정확한 표현은 다음이다.

> HMAC cookie와 signed match ticket이 있는 UDP 개발 vertical slice를 구현했지만, packet-level AEAD와 WAN congestion gate가 남아 TCP를 기본 transport로 유지했습니다.

---

## 7. UDP reliability를 쉽게 설명하면

### 7.1 ACK bitfield

수신자는 가장 최신 packet sequence 하나와 그 이전 32개 수신 여부를 bitfield로 보낸다.

```text
ackSeq = 100
ackBitfield bit0 = packet 99 수신 여부
ackBitfield bit1 = packet 98 수신 여부
...
```

이 방식은 ACK 하나로 여러 packet의 상태를 알린다.

### 7.2 Reliable queue 한도

lane마다 다음 한도를 둔다.

- pending reliable 32 packets
- pending reliable bytes 256KiB
- ordered gap buffer 64 messages / 128KiB
- reassembly 8 messages / 256KiB
- reassembly timeout 7초
- retransmit attempt 최대 8회

ReliableOrdered message를 조용히 버리면 게임 사실이 사라진다. 그래서 reliable queue/backpressure가 심하면 연결을 끊는 fail-closed 정책을 쓴다. Snapshot은 unreliable latest-wins이므로 drop을 허용한다.

### 7.3 현재는 adaptive RTO가 있다

과거 2026-07-13 결과 문서에는 고정 RTO 한계가 적혀 있지만 현재 코드는 바뀌었다.

| 항목 | 현재 값 |
|---|---:|
| initial RTO | 120ms |
| minimum RTO | 60ms |
| maximum base RTO | 1,000ms |
| timer granularity | 10ms |
| backoff 최종 cap | 2,000ms |

현재 구현은 RFC 6298 방식의 SRTT/RTTVAR 갱신과 Karn 알고리즘을 사용한다.

- 한 번도 재전송되지 않은 packet만 RTT sample로 사용
- timeout 뒤 exponential backoff
- 새 유효 sample이 오면 SRTT/RTTVAR로 RTO 재계산

다만 adaptive RTO는 congestion control이 아니다.

```text
RTO
= 언제 다시 보낼지

Congestion control / pacing
= 네트워크가 막힐 때 얼마나 빠르게 보낼지
```

후자는 아직 남아 있다.

---

## 8. IOCP callback과 GameRoom 수명 경계

### 8.1 UDP callback이 World를 직접 바꾸지 않는다

UDP IOCP worker가 packet을 받자마자 `CWorld`를 수정하면 30Hz GameRoom thread와 동시에 같은 ECS를 건드리게 된다.

현재 경로는 다음과 같다.

```text
UDP IOCP callback
→ owned payload를 ServerSessionHub ingress에 enqueue
→ GameRoom tick 시작에서 DrainIngress
→ active association 재검증
→ PacketDispatcher
→ CommandIngress
→ tick owner가 실제 gameplay mutation
```

### 8.2 `(connectionId, generation)`이 필요한 이유

disconnect된 connection id가 나중에 재사용되거나, 오래 걸린 callback이 연결 종료 후 도착할 수 있다.

그래서 enqueue할 때와 drain할 때 모두 다음 identity를 확인한다.

```text
connectionId + generation
```

generation이 다르면 같은 숫자 id처럼 보여도 다른 생명주기다. ECS의 generational handle과 같은 사고방식이다.

### 8.3 Hub의 bounded 수치

| 항목 | 한도 |
|---|---:|
| ingress 전체 | 4,096 events |
| control reserve | 128 |
| frame events | 최대 3,968 |
| ingress payload | 8MiB |
| tick당 기본 drain | 512 events |
| tracked logical sessions | 2,048 |
| association tombstones | 1,024 |

overflow 시 해당 association을 tombstone으로 만들고 queued frame을 지운 뒤 disconnect를 보장한다. control reserve도 가득 차 disconnect event를 못 넣으면 drain에서 tombstone을 보고 disconnect를 합성한다.

### 8.4 Outbound lease와 종료 순서

`SendFrame`이 Hub lock 밖에서 transport를 호출하는 동안 shutdown이 객체를 없애면 안 된다. 그래서 in-flight outbound call count를 lease로 잡는다.

```text
Hub BeginShutdown
→ ingress/outbound gate close
→ in-flight outbound calls 0 대기
→ TCP/UDP IOCP worker shutdown + join
→ GameRoom stop
→ Hub detach
→ JobSystem shutdown
```

이것은 단순히 “thread를 join했다”가 아니라 새로운 진입을 먼저 막고, 이미 들어온 일을 비운 뒤, producer부터 멈추는 수명 계약이다.

---

## 9. Snapshot — 현재 상태 전체를 보내는 사진

### 9.1 무엇을 담는가

현재 `Snapshot.fbs`를 세면 다음과 같다.

| table | field 수 |
|---|---:|
| `EntitySnapshot` | 128 |
| `AIDebugTraceRow` | 42 |
| `GameplayStateSnapshot` | 16 |
| root `Snapshot` | 28 |

`EntitySnapshot`에는 다음 계열이 함께 들어 있다.

- net id, kind, team
- 위치·yaw·이동 속도
- HP·mana·shield
- pose·action·lock
- 스킬 rank·cooldown
- stat·inventory·score
- summoner spell
- projectile 상태
- AI debug scalar 다수
- form/spellbook override
- forced motion
- definition key
- sight/respawn

현재 authoritative AI ring은 16 rows를 유지하지만 network Snapshot에는 가장 최신 trace row 하나만 넣도록 줄여 둔 상태다. 예전의 16배 전송보다 낫지만, production Snapshot에 AI debug scalar와 42-field trace row가 여전히 섞여 있다.

### 9.2 현재 Build 방식

`CSnapshotBuilder::Build`는 다음 순서로 동작한다.

1. `TransformComponent`를 가진 entity를 결정론적으로 수집한다.
2. NetId가 있는 entity만 남긴다.
3. NetId 오름차순으로 정렬한다.
4. 각 entity의 여러 component를 조회해 128-field row를 만든다.
5. gameplay state를 별도 정렬한다.
6. root Snapshot을 만들고 FlatBuffer를 반환한다.

정렬은 네트워크 재현성과 replay 결정론에 좋은 선택이다.

### 9.3 수신자별로 세계 전체를 다시 만든다

`Phase_BroadcastSnapshot`은 active session마다 `Build()`를 다시 호출한다.

수신자마다 실제로 다른 것은 주로 다음이다.

- `lastAckedCommandSeq`
- command feedback
- `yourNetId`

하지만 현재는 공통 entity world를 수신자마다 다시 순회·직렬화한다.

대략적인 비용 형태는 다음과 같다.

```text
Snapshot CPU cost
≈ entity count × serialized field work × client count
```

### 9.4 현재 full snapshot이다

root의 `deltaBaseTick`은 현재 항상 `0`이다.

```text
deltaBaseTick == 0
→ full snapshot
```

클라이언트도 full snapshot이면 이번 목록에 없는 기존 remote entity를 stale로 보고 제거한다.

### 9.5 현재 없는 것

- acknowledged baseline delta
- change mask
- transform/stat quantization
- team visibility/AOI entity filtering
- production/debug schema 분리
- 공통 world frame 1회 생성 후 recipient encode

시야 필터 계획 문서는 존재하지만 현재 `SnapshotBuilder.cpp`에는 audience/filter 인자가 없다. `Invisible`도 entity를 빼는 것이 아니라 state flag로 보낸다.

---

## 10. Event — 한 번 일어난 사실을 보내는 영수증

### 10.1 Snapshot과 Event의 차이

```text
Snapshot: 지금 HP가 500이다.
Event: 방금 120 피해를 입었다.
```

Snapshot만 있으면 최종 상태는 맞출 수 있지만 피해 숫자, 충돌 FX, kill feed 같은 순간 연출을 놓칠 수 있다. Event만 있으면 중간 하나를 잃었을 때 현재 상태를 복구하기 어렵다.

그래서 둘을 함께 쓴다.

### 10.2 Schema와 실제 활성 범위는 다르다

`EventKind` schema는 `None`을 제외하고 19종을 정의한다.

하지만 현재 server-side serializer가 만드는 종류는 다음 7종이다.

1. Damage
2. SkillCast
3. EffectTrigger
4. ProjectileSpawn
5. ProjectileHit
6. KillFeed
7. ActionStart

현재 client `OnEvent` switch가 실제 적용하는 것은 6종이다.

- Damage
- EffectTrigger
- ProjectileSpawn
- ProjectileHit
- KillFeed
- ActionStart

`SkillCast`는 서버 serializer에는 있지만 현재 `OnEvent` switch에서 소비하지 않는다. 따라서 “19종 Event를 전부 구현했다”고 말하면 안 된다.

### 10.3 Event broadcast

서버는 동일 Event payload를 active/bound session에 broadcast하고 replay에도 같은 bytes를 기록한다. 현재 Event도 모든 세션에 동일하게 보내므로 팀 시야 정보 누수까지 닫혔다고 말할 수 없다.

### 10.4 Event 중복 방지 수준

이벤트 종류마다 방식이 다르다.

| Event | 현재 보호 |
|---|---|
| ActionStart | entity별 `actionSeq`가 더 새로울 때만 visual 재생 |
| EffectTrigger | cue key seen-set, 4,096 초과 시 clear |
| ProjectileHit | contact cue key seen-set + mutation stamp |
| KillFeed | kill feed key seen-set |
| ProjectileSpawn/clear | `(serverTick, eventOrdinal, phase)` mutation stamp |
| Damage | transport ReliableOrdered에 주로 의존 |

즉 전 Event에 전역 `(tick, ordinal)` dedupe가 하나로 적용된 구조는 아니다.

---

## 11. 클라이언트 적용 — 받은 순서대로 무조건 덮지 않는다

### 11.1 수신 thread와 game thread 분리

TCP recv thread 또는 UDP worker가 payload를 pending queue에 넣는다. `Scene_InGame::PumpNetwork()`가 게임 스레드에서 callback을 실행한다.

```text
network thread: 바이트 수신·검증·queue
game thread: Snapshot/Event를 ECS·FX에 적용
```

UDP pending queue는 다음으로 bounded다.

- 256 frames
- 2MiB
- 새 Snapshot 도착 시 pending old Snapshot 제거
- Snapshot overflow는 drop, 그 외 frame overflow는 fatal

### 11.2 오래된 Snapshot 거절

timeline rebase가 아닌데 다음 조건이면 Snapshot을 버린다.

```text
incoming.serverTick < lastServerTick
```

같은 tick은 허용한다. Chrono branch 복원처럼 timeline identity가 바뀌면 tick 숫자가 뒤로 갈 수 있으므로 단순 tick 비교만 하지 않는다.

### 11.3 Timeline rebase

`timelineEpoch / branchId / toolRevision`이 바뀌면 이전 branch에 속한 것을 비운다.

- local prediction protection
- remote NetId binding
- timeline FX
- projectile presentation
- event dedupe set
- mutation stamp

NetId 숫자가 같더라도 새 branch에서 다른 entity를 뜻할 수 있기 때문이다.

### 11.4 Snapshot과 Event가 같은 투사체를 건드리면

투사체 spawn/hit Event와 full Snapshot은 서로 다른 lane으로 도착한다. 그래서 표현 상태에 다음 stamp를 둔다.

```text
(serverTick, phase, eventOrdinal)

phase:
SpawnOrMark < ContactOrClear < SnapshotTruth
```

같은 tick에서는 SnapshotTruth가 최종 현재 상태다. 더 오래된 Event가 늦게 와도 이미 최신 Snapshot이 확정한 상태를 되돌리지 못한다.

이 reconciliation은 투사체와 일부 지속 gameplay presentation에 집중돼 있다. 모든 Event 종류에 대한 일반적인 cross-lane total-order 해결책은 아니다.

### 11.5 Full Snapshot의 복구 역할

full Snapshot에 없는 remote entity는 stale 후보가 된다. 다음처럼 정리한다.

- 죽었거나 mapping만 남은 NetId unbind
- network minion/champion visual 제거
- stage-owned structure/jungle visual은 숨기고 binding 해제
- projectile presentation은 EventApplier reconciliation에 맡김

그래서 Event 일부가 늦거나 표현 객체가 꼬여도 다음 full Snapshot이 현재 membership을 다시 맞출 수 있다.

---

## 12. 보존된 실제 수치 — 무엇을 증명하고 무엇을 못 증명하는가

### 12.1 측정 범위

다음 숫자는 **2026-07-13 `room1_tick1_1786.wrpl`, replay format v1, 30Hz 가정**에서 `MeasureReplayNetworkPayload.py`로 record header의 payload size를 읽어 계산한 값이다.

현재 `Snapshot.fbs`와 `SnapshotBuilder.cpp`는 이후 수정됐으므로 현재 HEAD payload라고 부르지 않는다.

### 12.2 Snapshot 수치

| 지표 | 값 |
|---|---:|
| Snapshot count | 1,786 |
| min | 8,768B |
| p50 | 16,256B |
| p95 | 19,808B |
| max | 22,104B |
| average | 15,415.77B |
| payload rate/client | 451.634KiB/s |
| application UDP wire/client | 474.345KiB/s |
| datagrams average | 13.843 |
| datagrams p95 | 18 |
| datagrams max | 20 |

Event는 같은 표본에서 1,352개, p50 88B, p95 112B, max 128B였다. Snapshot이 압도적으로 큰 쪽이었다.

### 12.3 계산을 직접 해 보자

평균 payload rate:

```text
15,415.7716B × 30 / 1,024
= 451.634KiB/s/client
```

p95 fragment 수:

```text
ceil(19,808 / 1,144)
= 18 datagrams
```

max fragment 수:

```text
ceil(22,104 / 1,144)
= 20 datagrams
```

4 datagram 목표:

```text
1,144 × 4 = 4,576B
(19,808 - 4,576) / 19,808
= 76.9% reduction required
```

### 12.4 `2.506MiB/s`의 정확한 뜻

과거 보고서의 값은 다음을 합한 계산이다.

```text
IPv4+UDP downstream/client 485.70KiB/s
+ fragment별 immediate ACK uplink/client 27.58KiB/s
= 513.28KiB/s/client

× 5 clients / 1,024
≈ 2.506MiB/s
```

따라서 `2.506MiB/s`는 다음이 아니다.

- 순수 application payload
- 현재 HEAD 실측
- 인터넷 회선 전체 capacity
- 동시접속 한계

loss retry, Event/control burst, Ethernet, IP options, 실제 WAN congestion도 완전히 포함하지 않는다.

### 12.5 과거 실행 검증

2026-07-13 결과 산출물은 당시 source에서 다음을 기록했다.

- UDP codec/ordered/lane ACK PASS
- 22,104B fragmentation/reassembly PASS
- live socket loopback PASS
- UDP F5 Hello/LobbyState PASS
- TCP smoke receive 480 PASS
- TCP+UDP dual same numeric port PASS
- auth missing fail-closed exit 5
- 해당 smoke에서 retransmit/drop/stale/overflow/reject 0

이것은 localhost vertical slice가 실제로 발화했다는 증거다. 다음은 증명하지 않는다.

- 현재 dirty HEAD 전체 build PASS
- Release production cutover
- WAN loss/reorder/duplication soak
- 100명 또는 수천 명 capacity
- packet AEAD
- AOI/delta 완료

---

## 13. 현재·과거 검증·계획을 섞지 않는 표

| 기능 | 현재 소스 | 과거 실행 증거 | 판정 |
|---|---|---|---|
| TCP IOCP | 있음 | TCP smoke PASS | 현재 기본선 |
| UDP IOCP v3 | 있음 | 2026-07-13 loopback/F5 PASS | 개발 vertical slice |
| HMAC stateless cookie | 있음 | 당시 UDP handshake smoke 범위 | 구현됨 |
| signed match ticket | 현재 있음 | 이번 세션 재실행 안 함 | 구현, 현재 재검증 필요 |
| adaptive RTO | 현재 있음 | 7/13 보고서는 이전 고정 RTO 시점 | 구현, 현재 재검증 필요 |
| packet MAC/AEAD | 없음 | 없음 | production blocker |
| congestion pacing | 없음 | 없음 | production blocker |
| full Snapshot | 있음 | 과거 payload 측정 있음 | 현재 구조 |
| AI trace 1-row 축소 | 현재 있음 | 현재 payload 재측정 없음 | 구현, 효과 재측정 필요 |
| AOI/팀 시야 Snapshot | 계획 문서만 있음 | 없음 | 미구현 |
| delta baseline | schema 자리만 있음 | 없음 | 미구현 |
| recipient encode jobs | 없음 | 없음 | 미구현 |

이 표가 면접에서 매우 중요하다. 구현, 검증, 계획을 한 문장으로 섞지 않는다.

---

## 14. 병목의 본질

### 14.1 현재 문제는 “서버 tick이 느리다”가 아니다

CONQUEST 10의 10-bot 54,000-tick A/B에서 서버 tick p99는 `3.440/3.551ms`였다. 30Hz budget 33.333ms 대비 약 89%의 p99 여유가 있었다.

그러므로 현재 근거로는 다음이 맞다.

> GameSim을 무작정 worker로 쪼개기보다, 수신자마다 반복되는 Snapshot 생성과 큰 payload를 먼저 계측해야 한다.

### 14.2 CPU 중복과 network 중복이 함께 있다

현재 full Snapshot은 다음 두 비용을 만든다.

1. CPU: 같은 world를 client 수만큼 다시 순회·직렬화
2. Network: 각 client에게 거의 같은 큰 world state를 매 tick 전송

JobSystem은 1번을 줄일 수 있지만 2번은 줄이지 못한다.

```text
encode를 2배 빠르게 해도
20KB packet은 여전히 20KB다.
```

그래서 payload diet가 worker 병렬화보다 먼저다.

---

## 15. 완성 방향 — 단계별 계획

> 이 절은 구현 완료 보고가 아니라 다음 실행 세션을 위한 방향이다. 실제 반영 전에는 별도 dated PLAN/RESULT 계약과 독립 critique gate가 필요하다.

### Stage 0 — 현재 HEAD 기준선 다시 측정

먼저 숫자의 시간을 현재로 맞춘다.

측정할 것:

- `Net::SnapshotBuild` per tick total
- `Net::SnapshotBuildPerRecipient`
- entity count/client count
- Snapshot payload min/p50/p95/p99/max
- datagrams per Snapshot
- Event payload/rate
- TCP/UDP outbound queue depth/bytes
- retransmit/drop/reassembly/ingress metrics
- 전체 server tick p50/p95/p99/max

입력:

- 1 client / 5 clients / 10 logical recipients
- 동일 10-bot replay 또는 deterministic scenario
- Debug correctness와 Release performance 분리

성공 기준:

- current schema와 commit/working-tree identity를 JSON에 기록
- old 2026-07-13 baseline과 current measurement를 별도 열로 보존
- 한 run 개선율이 아니라 반복 run median/p95 비교

### Stage 1 — Debug/production Snapshot 분리

현재 128-field row에서 다음을 먼저 분리한다.

- AI debug scalars
- 42-field trace row
- executor/shadow policy debug
- F9/연구 UI 전용 데이터

방향:

```text
production Snapshot
+ opt-in debug telemetry lane 또는 selected-bot query
```

검증:

- gameplay hash 동일
- client normal play 동일
- F9가 닫힌 상태에서 production payload 감소
- Debug tool을 열었을 때만 필요한 대상·빈도로 telemetry 전송

### Stage 2 — 서버 권위 팀 시야/AOI

세션별로 실제로 볼 수 있는 entity만 보낸다.

주의:

- canonical replay는 full truth를 보존
- player network view만 팀 시야로 필터
- 참조 대상이 제외되면 owner/target NetId도 sanitize
- Event도 동일 시야 정책이 없으면 정보 누수 0을 주장하지 않음

검증:

- 보이지 않는 적 좌표가 client memory/payload에 없음
- 시야 진입 시 spawn/bind/interpolation 정상
- 시야 이탈 시 stale removal 정상
- spectator/replay full truth 정상

### Stage 3 — Quantization과 change mask

모든 float를 매 tick 32-bit로 보내는 구조를 줄인다.

후보:

- map 범위 기반 position quantization
- yaw 정규화 정수화
- HP/mana/stat 허용 오차 계약
- unchanged field mask
- entity kind별 schema 분리 또는 compact row

검증은 byte 감소뿐 아니라 오차 상한을 기록한다.

```text
position max error
yaw max error
HP/UI rounding error
```

### Stage 4 — Delta baseline + full resync

수신자가 확인한 baseline tick을 기준으로 바뀐 entity/field만 보낸다.

필수 계약:

- baseline id/tick
- baseline ACK
- baseline cache cap/lifetime
- baseline miss 시 full snapshot 요청/전송
- entity spawn/update/despawn 구분
- packet loss 뒤 복구
- Chrono timeline rebase 시 baseline 전부 폐기

delta는 단순히 `deltaBaseTick`에 숫자만 넣는 기능이 아니다. 양쪽 cache와 miss recovery가 핵심이다.

### Stage 5 — UDP production transport gate

필수 후보:

- post-handshake AEAD 또는 최소 authenticated datagram MAC
- nonce/replay window/key rotation
- delayed/coalesced ACK
- pacing/congestion controller
- WAN loss/reorder/duplication chaos soak
- reconnect/resume와 stable event identity
- IPv6/PMTU/NAT rebinding 정책
- graceful disconnect

이 단계 전에는 기본 TCP를 유지한다.

### Stage 6 — immutable replication frame + JobSystem

payload를 줄인 뒤 CPU encode가 실제 병목으로 남을 때 적용한다.

```mermaid
flowchart LR
    W["GameRoom mutable CWorld"] --> F["tick owner builds immutable ReplicationFrame once"]
    F --> J1["recipient 1 filter/encode job"]
    F --> J2["recipient 2 filter/encode job"]
    F --> JN["recipient N filter/encode job"]
    J1 --> M["sessionId-order deterministic merge"]
    J2 --> M
    JN --> M
    M --> O["transport outbound queues"]
```

worker가 받아도 되는 것:

- immutable POD/SoA replication frame
- recipient visibility mask/baseline
- job-local FlatBufferBuilder
- job-local output bytes

worker가 직접 잡으면 안 되는 것:

- mutable `CWorld&`
- GameRoom state mutex를 오래 잡는 작업
- live `CSession`/socket/OVERLAPPED
- client renderer/ECS 객체
- shared FlatBufferBuilder

완료 후 main/tick owner가 `sessionId` 순으로 output을 merge하고 Hub queue에 넘긴다.

### Stage 7 — 병렬화 채택 판정

다음을 모두 비교한다.

- serial common-frame + serial encode
- common-frame + parallel encode
- 1/5/10 recipients
- JobSystem ThreadOnly/FiberFull은 별도
- worker wake/queue/atomic/wait 포함 end-to-end scope
- server tick p50/p95/p99/max
- payload bytes가 동일한지
- deterministic byte/hash가 동일한지

채택 조건 예시:

- Release 반복 측정에서 encode scope와 server tick p95/p99가 노이즈보다 크게 감소
- payload/hash/ordering 동일
- queue/backpressure 악화 없음
- 1 client에서는 오히려 느리면 serial fast path 유지

기존 `0.5~1.0ms` 후보 기준은 출발점일 뿐이다. 서버 Snapshot encode 전용 손익분기점은 새 측정으로 다시 정해야 한다.

---

## 16. Debug · Release · production 검증 매트릭스

이번 세션에서는 실행하지 않았다. 다음 반영 세션에서 닫아야 할 표다.

### 16.1 Debug correctness

| 검증 | 기대 |
|---|---|
| codec round-trip | 모든 header field 동일 |
| malformed FlatBuffer | reject, crash 0 |
| duplicate/old packet | 한 번만 적용 |
| fragment loss/reorder/dup | reliable 복구, snapshot latest-wins |
| reassembly overflow | 정책대로 drop/disconnect |
| connectionId reuse | generation mismatch stale drop |
| timeline rebase | old NetId/FX/baseline 제거 |
| Event/Snapshot 역순 | projectile presentation 최종 상태 동일 |
| queue overflow | bounded, reliable fail-closed |
| shutdown race | UAF/deadlock 0 |

### 16.2 Release performance

| 지표 | 필수 출력 |
|---|---|
| Snapshot build | p50/p95/p99/max ms |
| recipient encode | client 수별 ms |
| payload | p50/p95/p99/max B |
| fragmentation | avg/p95/max datagrams |
| bandwidth | payload/wire/down/up 분리 |
| server tick | p50/p95/p99/max + miss |
| queue | depth/bytes/drop/reject |
| JobSystem | submitted/executed/steal/wait |

### 16.3 Production readiness

| Gate | 현재 |
|---|---|
| TCP default smoke | 과거 PASS, current rerun 필요 |
| UDP localhost smoke | 과거 PASS, current rerun 필요 |
| signed ticket current build | 코드 있음, rerun 필요 |
| adaptive RTO tests | 코드 있음, rerun 필요 |
| WAN chaos soak | 미완료 |
| AEAD/MAC | 미구현 |
| pacing/congestion | 미구현 |
| AOI/Event visibility | 미구현 |
| delta/full resync | 미구현 |
| Release 1/5/10 client profile | current baseline 필요 |

---

## 17. 이력서 문장

### 17.1 지금 바로 안전한 구조형

> Windows IOCP 기반 TCP 서버와 packet lane별 신뢰성 정책을 갖춘 UDP v3 개발 경로를 구현했습니다. UDP IOCP callback이 authoritative World를 직접 수정하지 않도록 `(connectionId, generation)`을 tick drain 시점에 재검증하고, 4,096-event/8MiB bounded ingress와 in-flight outbound lease로 overload·shutdown 수명을 통제했습니다.

이 문장은 현재 코드 구조를 말한다. 성능 향상을 주장하지 않는다.

### 17.2 과거 실행 수치를 포함한 검증형

> 1,200B datagram, 40B header, 최대 64 fragments의 UDP v3 경로를 구현하고 2026-07-13 localhost harness에서 22,104B message reassembly와 TCP/UDP dual smoke를 통과했습니다. 같은 날짜 replay 1,786개 표본에서 Snapshot p95 `19,808B`, 최대 `20 datagrams`를 확인해 transport 교체보다 debug telemetry 분리·AOI·delta를 먼저 적용하는 최적화 순서를 수립했습니다.

반드시 날짜와 localhost 범위를 같이 말한다.

### 17.3 서버 JobSystem 방향을 포함한 판단형

> 수신자마다 mutable World를 다시 순회하는 full Snapshot 경로를 감사해, payload 최적화를 선행한 뒤 tick owner가 immutable replication frame을 한 번 만들고 수신자별 filter/encode만 JobSystem으로 병렬화하는 구조를 설계했습니다. 현재 GameRoom의 제품 encode 병렬화는 미적용이며, Release 1/5/10-client 손익 측정을 채택 gate로 두었습니다.

### 17.4 한 문장 압축형

> IOCP TCP와 UDP v3 복제 vertical slice를 구현해 22,104B reassembly를 검증하고, replay 표본의 Snapshot p95 `19.8KB/18 datagrams`를 근거로 worker 병렬화보다 payload diet·AOI·delta를 우선하는 서버 최적화 기준을 세웠습니다.

### 17.5 current revalidation 후 승격 가능한 문장

다음 문장은 아직 사용하지 않는다.

```text
현재 HEAD에서 signed ticket, adaptive RTO, Release TCP/UDP smoke,
current Snapshot payload와 1/5/10-client CPU profile을 다시 닫은 뒤 작성한다.
```

---

## 18. 면접 30초·1분·3분 답변

### 18.1 30초

> Winters는 30Hz 서버 권위 구조이고, 입력은 Command로 받고 현재 상태는 Snapshot, 순간 사실은 Event로 복제합니다. 기본은 TCP IOCP이고 UDP v3 경로도 구현했지만 packet AEAD와 pacing이 남아 개발 vertical slice로 제한했습니다. 과거 replay 표본에서 Snapshot p95가 19.8KB, 18 datagram이라 CPU 병렬화보다 debug field 분리, AOI, delta가 먼저라는 결론을 냈습니다.

### 18.2 1분

> 네트워크를 transport와 replication으로 나눠 설계했습니다. TCP는 IOCP 4-worker 기본선이고, UDP는 1,200바이트 datagram에 lane별 ReliableOrdered와 UnreliableSequenced를 둡니다. Command와 Event는 잃으면 안 되므로 reliable, Snapshot은 다음 상태가 이전 상태를 대체하므로 unreliable sequenced입니다. UDP callback은 World를 직접 수정하지 않고 bounded Hub queue에 owned frame을 넣고, GameRoom tick이 connectionId와 generation을 재검증해 drain합니다. 과거 1,786개 replay 표본에서 Snapshot p95 19,808바이트, 최대 20 datagram을 확인했습니다. 그래서 지금은 worker 수를 늘리기보다 production Snapshot에서 AI debug를 빼고 AOI·delta로 payload를 줄인 뒤, 공통 immutable replication frame의 client별 encode만 JobSystem에 태우는 순서가 맞다고 판단했습니다.

### 18.3 3분 핵심 순서

1. 서버 권위 입력→정답→복제 흐름
2. TCP 기본과 UDP vertical slice 경계
3. lane별 reliability 이유
4. Hub owner-thread handoff와 generation 수명
5. full Snapshot 128 fields·per-recipient rebuild·no AOI/delta
6. 2026-07-13 payload 수치와 범위
7. payload diet 후 immutable encode 병렬화
8. AEAD/pacing/WAN soak가 production gate

---

## 19. 자주 나오는 꼬리질문

### Q1. IOCP worker가 4개면 GameRoom도 병렬인가요?

아니다. IOCP worker는 네트워크 완료를 처리한다. authoritative GameRoom tick은 별도 single-writer thread이며 현재 gameplay와 Snapshot Build는 직렬이다.

### Q2. Snapshot을 왜 reliable로 안 보내나요?

오래된 Snapshot 재전송보다 다음 최신 Snapshot을 적용하는 편이 현재 상태 복구에 유리하기 때문이다. 반면 Event는 한 번뿐인 사실이라 reliable ordered로 보낸다.

### Q3. UDP가 TCP보다 무조건 빠른가요?

아니다. UDP는 head-of-line 정책을 type별로 제어할 수 있지만 reliability·fragmentation·보안·congestion을 직접 구현해야 한다. 큰 full Snapshot은 UDP로 바꿔도 그대로 크다.

### Q4. 19.8KB는 현재 수치인가요?

아니다. 2026-07-13 replay v1 1,786개 표본의 p95다. 현재 schema가 바뀌었으므로 HEAD 기준 재측정이 필요하다.

### Q5. 왜 client마다 Snapshot을 따로 빌드하나요?

ack sequence, command feedback, local NetId가 수신자마다 다르기 때문이다. MVP에서는 단순성과 full-state self-heal을 선택했지만, 공통 world data까지 반복 직렬화하는 비용이 남았다.

### Q6. 그럼 어떻게 병렬화할 건가요?

GameRoom owner가 mutable World에서 immutable replication frame을 한 번 만든다. worker는 그 frame과 recipient view만 읽어 job-local builder로 encode한다. 결과는 sessionId 순으로 merge해 transport queue에 넣는다.

### Q7. 왜 World를 worker가 직접 읽으면 안 되나요?

tick 중 component가 바뀌거나 entity storage가 재배치되면 race와 invalid reference가 생긴다. 큰 lock을 잡으면 병렬 이점도 사라진다. immutable snapshot boundary가 안전하고 측정 가능하다.

### Q8. Event와 Snapshot 순서가 바뀌면요?

lane 사이 전역 순서는 없다. 투사체와 일부 지속 표현은 `(serverTick, phase, eventOrdinal)` mutation stamp와 full Snapshot reconciliation으로 최종 상태를 맞춘다. 모든 Event에 대한 일반 total order는 아직 아니다.

### Q9. 2.506MiB/s면 5명만 가능한 건가요?

아니다. 특정 replay 표본을 30Hz, IPv4+UDP와 즉시 ACK로 계산한 5-client 양방향 합계다. 서버 capacity 수치가 아니다.

### Q10. 보안은 어디까지 됐나요?

stateless HMAC cookie와 signed match ticket 검증은 있다. 하지만 연결 후 모든 datagram의 MAC/AEAD, key lifecycle, WAN congestion gate가 남아 UDP는 기본 transport가 아니다.

### Q11. suspicious count가 5를 넘으면 자동 강퇴하나요?

현재 `IsSuspicious()` 판정은 있지만 실제 호출 경로에서 이를 강퇴에 연결한 사용처는 확인되지 않았다. “추적은 구현, enforcement는 미연결”이 정확하다.

### Q12. deltaBaseTick 필드가 있으니 delta Snapshot이 구현된 것 아닌가요?

아니다. 필드는 있지만 builder가 현재 항상 0을 넣는다. baseline cache, ACK, miss recovery, full resync가 있어야 delta 구현이라고 할 수 있다.

---

## 20. 절대 과장하지 않는 표

| 말하면 안 되는 표현 | 정확한 표현 |
|---|---|
| UDP production 전환 완료 | UDP 개발 vertical slice 구현, TCP 기본 유지 |
| UDP 전 구간 암호화 | handshake cookie/ticket 인증, post-handshake AEAD 미완성 |
| 현재 Snapshot p95 19.8KB | 2026-07-13 replay v1 표본 p95 19.8KB |
| 5 client application payload 2.506MiB/s | IPv4+UDP 하행 + 즉시 ACK 상행 계산 합계 |
| 19종 Event 전부 구현 | schema 19종, server serializer 7종, client switch 6종 |
| AOI/팀 시야 복제 완료 | 계획 존재, 현재 full entity Snapshot |
| delta Snapshot 구현 | `deltaBaseTick=0`, full Snapshot |
| 서버 JobSystem으로 Snapshot 병렬화 | immutable encode 병렬화 방향만 수립, 현재 미적용 |
| TCP/UDP 모두 tick queue 통합 | UDP는 Hub drain, TCP는 IOCP direct dispatch + thread-safe ingress |
| suspicious client 자동 차단 | count/판정 존재, enforcement 호출 미확인 |
| adaptive RTO가 congestion control | 재전송 시간 추정일 뿐 pacing/controller는 별도 |
| 22,104B reassembly가 WAN 검증 | localhost harness 검증 |

---

## 21. 내가 이해했는지 확인하는 셀프 테스트

### 문제

1. Transport와 replication의 차이는?
2. IOCP worker와 JobSystem worker의 차이는?
3. TCP가 16B frame header를 필요로 하는 이유는?
4. UDP fragment data가 왜 1,144B인가?
5. packet sequence와 message sequence는 각각 무엇인가?
6. Snapshot이 UnreliableSequenced인 이유는?
7. Event가 ReliableOrdered인 이유는?
8. `(connectionId, generation)`을 drain 때 다시 보는 이유는?
9. current `EntitySnapshot` field 수는?
10. `deltaBaseTick=0`은 무엇을 뜻하는가?
11. 2026-07-13 p95 Snapshot은 몇 B, 몇 datagram인가?
12. `2.506MiB/s`에 포함된 것은?
13. 현재 client가 적용하는 Event 종류는 몇 개인가?
14. 왜 payload diet가 encode job보다 먼저인가?
15. worker가 mutable World를 직접 잡으면 왜 안 되는가?
16. UDP production blocker 두 가지를 서버가 직접 무엇이라 출력하는가?
17. adaptive RTO와 congestion pacing의 차이는?
18. Event와 Snapshot cross-lane 역순을 어디까지 해결했는가?
19. current HEAD payload라고 19.8KB를 말하면 왜 틀리는가?
20. 서버 Snapshot 병렬화의 올바른 최종 구조는?

### 한 줄 정답

1. Transport는 바이트 운반, replication은 보낼 게임 진실 선택이다.
2. IOCP는 I/O completion, JobSystem은 CPU workload다.
3. TCP가 message가 아닌 byte stream이라 packet 경계를 복원해야 한다.
4. `1200-40-16`이다.
5. datagram ACK와 logical message/reassembly 순서다.
6. 다음 최신 상태가 과거 상태를 대체하기 때문이다.
7. 한 번뿐인 사실을 잃으면 다음 Snapshot이 연출을 복구하지 못할 수 있다.
8. 늦은 callback과 id 재사용을 stale로 버리기 위해서다.
9. 128이다.
10. full Snapshot이다.
11. 19,808B, 18 datagrams다.
12. 5-client IPv4+UDP 하행과 fragment별 즉시 ACK 상행 계산이다.
13. 6종이다.
14. 병렬 encode는 CPU만 줄이고 큰 wire payload는 줄이지 못하기 때문이다.
15. race·storage 재배치·큰 lock으로 correctness와 이득을 잃기 때문이다.
16. post-handshake MAC/AEAD와 congestion pacing이다.
17. RTO는 재전송 시점, pacing은 송신률 조절이다.
18. 투사체와 일부 지속 표현에 mutation stamp/full reconciliation을 적용했다.
19. 이후 schema/builder가 바뀌었고 이번 세션에서 재측정하지 않았기 때문이다.
20. tick owner가 immutable frame 1회 생성 → recipient encode jobs → deterministic merge다.

---

## 22. 코드·문서 근거 지도

### Transport / wire

- [`Shared/Network/PacketEnvelope.h`](../../../Shared/Network/PacketEnvelope.h)
- [`Shared/Network/PacketSemantics.h`](../../../Shared/Network/PacketSemantics.h)
- [`Shared/Network/UdpPacketHeader.h`](../../../Shared/Network/UdpPacketHeader.h)
- [`Shared/Network/UdpFragmentCodec.h`](../../../Shared/Network/UdpFragmentCodec.h)
- [`Shared/Network/UdpPacketCodec.h`](../../../Shared/Network/UdpPacketCodec.h)
- [`Shared/Network/UdpHandshake.h`](../../../Shared/Network/UdpHandshake.h)
- [`Shared/Network/UdpReliabilityChannel.cpp`](../../../Shared/Network/UdpReliabilityChannel.cpp)
- [`Shared/Network/UdpOrderedReceiveQueue.h`](../../../Shared/Network/UdpOrderedReceiveQueue.h)
- [`Shared/Network/UdpReassemblyBuffer.h`](../../../Shared/Network/UdpReassemblyBuffer.h)

### Server IOCP / session lifetime

- [`Server/Private/Network/IOCPCore.cpp`](../../../Server/Private/Network/IOCPCore.cpp)
- [`Server/Private/Network/UdpIocpCore.cpp`](../../../Server/Private/Network/UdpIocpCore.cpp)
- [`Server/Private/Network/Session.cpp`](../../../Server/Private/Network/Session.cpp)
- [`Server/Private/Network/ServerSessionHub.cpp`](../../../Server/Private/Network/ServerSessionHub.cpp)
- [`Server/Private/Network/PacketDispatcher.cpp`](../../../Server/Private/Network/PacketDispatcher.cpp)
- [`Server/Private/main.cpp`](../../../Server/Private/main.cpp)

### Authority / replication

- [`Server/Private/Game/GameRoomTick.cpp`](../../../Server/Private/Game/GameRoomTick.cpp)
- [`Server/Private/Game/CommandIngress.cpp`](../../../Server/Private/Game/CommandIngress.cpp)
- [`Server/Private/Game/GameRoomReplication.cpp`](../../../Server/Private/Game/GameRoomReplication.cpp)
- [`Server/Private/Game/SnapshotBuilder.cpp`](../../../Server/Private/Game/SnapshotBuilder.cpp)
- [`Shared/GameSim/Systems/ReplicatedEventSerializer/ReplicatedEventSerializer.cpp`](../../../Shared/GameSim/Systems/ReplicatedEventSerializer/ReplicatedEventSerializer.cpp)
- [`Shared/Schemas/Snapshot.fbs`](../../../Shared/Schemas/Snapshot.fbs)
- [`Shared/Schemas/Event.fbs`](../../../Shared/Schemas/Event.fbs)

### Client apply

- [`Client/Private/Network/Client/ClientNetwork.cpp`](../../../Client/Private/Network/Client/ClientNetwork.cpp)
- [`Client/Private/Network/Client/UdpClient.cpp`](../../../Client/Private/Network/Client/UdpClient.cpp)
- [`Client/Private/Network/Client/SnapshotApplier.cpp`](../../../Client/Private/Network/Client/SnapshotApplier.cpp)
- [`Client/Private/Network/Client/EventApplier.cpp`](../../../Client/Private/Network/Client/EventApplier.cpp)
- [`Client/Public/Network/Client/PresentationMutation.h`](../../../Client/Public/Network/Client/PresentationMutation.h)
- [`Client/Private/Scene/Scene_InGameNetwork.cpp`](../../../Client/Private/Scene/Scene_InGameNetwork.cpp)

### 보존 수치와 계획

- [`2026-07-13_NETWORK_REPLAY_PAYLOAD_MEASUREMENT.json`](../../build/2026-07-13_NETWORK_REPLAY_PAYLOAD_MEASUREMENT.json)
- [`MeasureReplayNetworkPayload.py`](../../../Tools/Harness/MeasureReplayNetworkPayload.py)
- [`2026-07-13_UDP_JOB_SYSTEM_CHASE_LEV_FIBER_RESULT.md`](../../build/2026-07-13_UDP_JOB_SYSTEM_CHASE_LEV_FIBER_RESULT.md)
- [`2026-07-17_SERVER_VISIBILITY_SNAPSHOT_FILTER_AND_FULL_REPLAY_PLAN.md`](../../plan/2026-07-17_SERVER_VISIBILITY_SNAPSHOT_FILTER_AND_FULL_REPLAY_PLAN.md)

---

## 23. 최종 기억 문장

> Winters 네트워크의 강점은 UDP 그 자체가 아니라, 서버 권위 상태를 Snapshot과 Event로 나누고, transport callback·GameRoom owner·client presentation 사이에 검증과 수명 경계를 둔 것입니다. 과거 replay 표본에서는 full Snapshot p95가 19.8KB라 병목의 본질이 payload라는 사실을 확인했습니다. 그래서 현재의 올바른 순서는 debug 데이터 분리, AOI, delta로 wire 비용을 줄인 뒤 immutable replication frame의 수신자별 encode만 JobSystem으로 병렬화하는 것입니다. UDP는 localhost vertical slice까지 검증했지만 AEAD와 pacing이 남아 TCP를 기본으로 유지하고 있습니다.
