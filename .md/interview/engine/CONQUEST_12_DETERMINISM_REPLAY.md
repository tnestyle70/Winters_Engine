# CONQUEST 12 — Determinism · Replay · Keyframe · Chrono

> 목표: “같은 seed면 같은 결과가 나옵니다”에서 멈추지 않고, **무엇을 같다고 비교했는지**, Replay와 Keyframe은 어떻게 다른지, 실제 54,000-tick 검증이 무엇을 증명했는지, padding 불일치를 어떻게 찾았는지를 쉬운 말과 수치로 설명한다.
>
> 기준일: 2026-07-19  
> 검토 범위: 현재 로컬 소스 read-only 감사 + 2026-07-14 S024 보존 결과  
> 주의: 이번 정복에서는 소스 수정·빌드·실행을 하지 않았다. 현재 소스의 Keyframe은 `v5`, 장기 A/B 실측은 당시 `v4` 결과다.

---

## 0. 가장 쉬운 결론부터

결정론은 다음 약속이다.

```text
같은 시작 상태
+ 같은 입력
+ 같은 실행 규칙
→ 같은 순서의 결과
```

게임으로 바꾸면 이렇게 이해하면 된다.

```text
seed 42로 같은 10명의 Bot을 만들고
같은 tick에 같은 명령을 실행했으면
30분 뒤 위치·HP·쿨다운·RNG·Entity 배치까지 같아야 한다.
```

그런데 “같다”에도 깊이가 있다.

| 비교 대상 | 쉬운 뜻 | 잡아내는 문제 |
|---|---|---|
| Replay record stream | 서버가 바깥에 보여 준 영화 | Snapshot/Event/Command 결과 차이 |
| World keyframe | 서버 내부 장부 전체 | ECS 배치·RNG·NetId 등 숨은 상태 차이 |
| Final-state SHA-256 | 마지막 내부 장부의 강한 지문 | 최종 keyframe byte identity |

Winters의 강한 문제 해결 사례는 다음이다.

> 두 실행의 Replay는 같았지만 World keyframe은 달랐다. 게임 결과가 달라진 것이 아니라 C++ 구조체의 의미 없는 padding byte가 달랐고, 차이 byte를 component와 offset까지 역추적해 명시적 zero-reserved field로 바꿨다.

2026-07-14의 보존된 최종 검증은 다음과 같다.

| 항목 | Run A | Run B |
|---|---:|---:|
| 설정 | Release x64, seed 42, 10 bots | 동일 |
| simulation ticks | 54,000 | 54,000 |
| simulation time | 1,800초 = 30분 | 동일 |
| replay records | 143,018 | 143,018 |
| replay file bytes | 1,420,783,432 | 1,420,783,432 |
| replay stream hash | `F172FA227ACA7576` | 동일 |
| raw world hash | `3B12304F5110E999` | 동일 |
| final-state SHA-256 | `EA8CBF...2C19F` | 동일 |

단, 정확한 표현은 다음과 같다.

- 실제 wall-clock 30분 동안 접속자를 받은 온라인 테스트가 아니다.
- 30분에 해당하는 simulation을 빠르게 돌린 headless GameRoom soak다.
- 이 결과는 당시 Keyframe `v4` 기준이다.
- 현재 소스는 Keyframe `v5`이므로 현재 HEAD 승격에는 재실행이 필요하다.
- 한 seed, 한 roster, 같은 binary/environment에서의 강한 회귀 근거이지 모든 PC·compiler에서 bit-exact하다는 증명은 아니다.

---

## 1. 결정론의 본질

### 1.1 “항상 같은 FPS”가 아니다

결정론은 실행 시간에 관한 말이 아니다.

```text
Run A tick 계산: 2.0ms
Run B tick 계산: 3.0ms
```

CPU 실행 시간은 OS scheduling이나 다른 process 때문에 달라질 수 있다. 그래도 두 run이 계산한 게임 상태가 같다면 GameSim은 결정론적일 수 있다.

```text
성능 결정성: 매번 같은 시간에 끝나는가?        ← 보통 보장하지 않음
결과 결정론: 매번 같은 상태를 만드는가?       ← Winters가 검증한 핵심
```

### 1.2 “같은 seed”만으로 충분하지 않다

seed는 난수의 시작점일 뿐이다. 다음 중 하나만 달라져도 결과가 갈라진다.

- RNG를 호출한 횟수나 순서
- Entity를 순회한 순서
- 같은 tick의 command 정렬 순서
- float 연산 순서
- worker 완료 순서에 따른 merge 순서
- 초기 데이터와 executable version
- keyframe에 빠진 내부 상태

따라서 올바른 문장은 이것이다.

> 같은 seed, 같은 입력, 같은 코드·데이터, 같은 결정론 규칙에서 같은 결과를 검증했다.

### 1.3 왜 서버 게임에 필요한가

결정론이 있으면 다음이 쉬워진다.

- 실패 tick을 다시 재현한다.
- 리팩터링 전후 결과를 hash로 비교한다.
- AI 실험 A/B에서 시작 상태를 고정한다.
- keyframe을 복원한 뒤 같은 미래가 이어지는지 검사한다.
- 병렬화가 게임 결과를 바꾸지 않았는지 판정한다.

결정론은 그 자체가 게임 기능이라기보다 **변경의 안전성을 검사하는 측정 장치**다.

---

## 2. Winters 결정론의 세 기둥

## 2.1 고정 Tick — 시간의 자를 고정한다

현재 `DeterministicTime`은 다음 값으로 고정되어 있다.

```text
kFixedDt       = 1 / 30초
kTicksPerSecond = 30
```

즉, GameSim은 실제 PC가 한 frame을 얼마나 빨리 그렸는지가 아니라 tick 번호로 시간을 본다.

```text
tick 30   = 약 1초
tick 300  = 약 10초
tick 54,000 = 1,800초 = 30분
```

가변 frame delta를 그대로 게임 규칙에 넣으면 다음과 같은 차이가 누적될 수 있다.

```text
빠른 PC: 0.0083초씩 120번
느린 PC: 0.0333초씩 30번
```

고정 tick은 두 환경이 같은 횟수의 규칙 단계를 밟게 만든다.

## 2.2 주입된 RNG — 우연도 상태로 관리한다

`DeterministicRng`는 seed를 생성자에서 받고 내부 `state`를 가진다.

- `NextU64`: xorshift `13, 7, 17`
- `NextU32`: 하위 32bit
- `NextF01`: `[0, 1)` float
- `RollChance`: 확률 판정
- `GetState/SetState`: keyframe 저장·복원
- `MakeSubSeed`: tick, entity, skill을 섞은 하위 seed

중요한 것은 알고리즘 이름보다 **RNG가 숨은 전역 상태가 아니라 명시적으로 주입·저장되는 상태**라는 점이다.

```text
keyframe에 World만 저장하고 RNG state를 빼먹음
→ 복원 직후 위치와 HP는 같아 보임
→ 다음 치명타/AI 선택부터 다른 미래
```

Winters keyframe은 RNG state도 함께 저장한다.

## 2.3 정렬 순회 — 같은 집합을 같은 순서로 처리한다

ECS store나 hash container의 순서는 구현과 삽입 이력에 영향을 받을 수 있다. `DeterministicEntityIterator<T>::CollectSorted`는 다음처럼 동작한다.

```text
해당 component를 가진 Entity ID 수집
→ Entity ID 오름차순 sort
→ 정해진 순서로 처리
```

예를 들어 두 대상이 같은 거리라면 먼저 처리된 Entity가 공격 대상이 될 수 있다. 순회 순서가 달라지면 그 한 번의 선택이 이후 전체 전투를 갈라놓는다.

---

## 3. 결정론은 “순서를 설계하는 일”이다

결정론의 본질은 난수를 없애는 것이 아니다. **상태가 바뀌는 순서를 고정하는 것**이다.

```mermaid
flowchart LR
    A["고정 tick"] --> D["같은 단계 수"]
    B["RNG state"] --> E["같은 우연 순서"]
    C["정렬된 Entity/Command"] --> F["같은 적용 순서"]
    D --> G["같은 authoritative state"]
    E --> G
    F --> G
    G --> H["Replay / Keyframe hash 비교"]
```

그래서 JobSystem과 결정론은 충돌할 수 있다.

```text
worker 1이 먼저 끝나면 A부터 적용
worker 2가 먼저 끝나면 B부터 적용
```

위 구조는 실행마다 결과가 달라질 수 있다. 권장 구조는 다음과 같다.

```text
Main tick owner가 immutable input snapshot 생성
→ worker는 자기 local result만 계산
→ main owner가 EntityID/sessionId/phase 순서로 정렬
→ 한 곳에서 authoritative World에 commit
```

즉, 병렬 **계산**은 허용하되 authoritative **적용 순서**는 고정해야 한다.

---

## 4. Replay와 Keyframe은 같은 것이 아니다

### 4.1 Replay는 경기 영화다

현재 `.wrpl` Replay는 세 종류의 record를 담을 수 있다.

| Record | 뜻 | 현재 Client Player 적용 |
|---|---|---|
| Snapshot | 그 tick의 지속 상태 | 적용함 |
| Event | 그 tick에 한 번 발생한 사실 | 적용함 |
| Command | 외부에서 들어온 명령 journal | 형식 검증만 하고 재생에는 사용하지 않음 |

Client `ReplayPlayer`는 Snapshot과 Event를 네트워크 없이 화면에 적용하는 **presentation playback**이다.

### 4.2 Keyframe은 서버 내부 세이브 파일이다

World keyframe은 화면에 보이는 값만 저장하지 않는다.

- tick index
- RNG state
- Entity allocator slots/free list/alive count
- NetEntityId의 next id와 binding
- 각 ECS component store의 sparse/dense/data

따라서 Replay가 같아도 Keyframe이 다를 수 있다.

### 4.3 가장 쉬운 비유

```text
Replay   = 은행 고객에게 보낸 거래 명세서
Keyframe = 은행 내부 원장과 계좌 배치 전체
```

고객 명세서가 같아도 내부 원장의 의미 없는 빈 칸 byte가 다를 수 있다. Winters의 padding 사건이 정확히 이 경우였다.

---

## 5. `.wrpl` 파일 형식

현재 소스 기준 형식은 다음과 같다.

| 항목 | 값 |
|---|---:|
| magic | `WRPL` |
| current version | `2` |
| supported reader versions | `1..2` |
| file header | 48B |
| record header | 24B |
| command payload | 60B |
| record types | Snapshot 1, Event 2, Command 3 |

Command domain은 다음 다섯 가지다.

| 값 | Domain | faithful re-sim 대상 |
|---:|---|---|
| 0 | LegacyV2PlayerInput | 예 |
| 1 | PlayerInput | 예 |
| 2 | AuthoringMutation | 예 |
| 3 | ControlPlane | 아니오 |
| 4 | ObservationOnly | 아니오 |

일반 player input은 최종 gameplay accept/reject 이전에 journal한다. 그래야 다시 실행했을 때 같은 검증 결과까지 재현할 수 있다.

반대로 다음은 faithful re-sim journal에 남기지 않는다.

- 거절된 tool command
- pause 중 void 처리된 gameplay input
- deterministic regeneration 대상인 Bot AI command

따라서 10-bot headless soak에서 external command count가 `0`인 것은 누락이 아니라 의도된 계약이다.

---

## 6. Replay Recorder — 1.4GB를 RAM에 쌓지 않는다

### 6.1 문제

30Hz로 Snapshot과 Event를 모두 메모리 vector에 계속 쌓으면 match 길이에 비례해 RAM이 증가한다.

실제 54,000-tick run의 Replay 한 개는 다음 크기였다.

```text
143,018 records
1,420,783,432 bytes
≈ 1.323 GiB
```

### 6.2 현재 구조

Recorder는 record를 임시 spool 파일에 순차 기록한다.

```text
Create
→ temp spool에 48B placeholder header
→ Snapshot/Event/Command record를 append
→ Save 시 flush + seal
→ record count/tick/timestamp header를 spool 처음에 다시 기록
→ destination 옆 publishing temp로 copy
→ file size 검증
→ MoveFileExW(REPLACE_EXISTING | WRITE_THROUGH)
→ 최종 publish
```

이 구조의 의미는 다음과 같다.

- Replay 본문 전체를 process RAM에 보관하지 않는다.
- destination에는 완성 중인 반쪽 파일을 직접 쓰지 않는다.
- publish가 실패해도 sealed spool을 보존해 다른 경로로 retry할 수 있다.
- Recorder destructor가 남은 spool을 정리한다.

Replay contract probe는 첫 publish를 의도적으로 directory 대상으로 실패시킨 뒤, 같은 sealed recorder를 정상 파일 경로로 다시 publish하는 계약을 검사한다.

### 6.3 최종 실측

| 항목 | Run A | Run B |
|---|---:|---:|
| replay records | 143,018 | 143,018 |
| file bytes | 1,420,783,432 | 1,420,783,432 |
| finalize | 0.666초 | 0.639초 |

이 수치는 “Replay 압축이 잘 됐다”는 뜻이 아니다. 오히려 파일이 매우 크다는 기술 부채도 함께 보여 준다.

---

## 7. Replay hash가 파일 전체 hash가 아닌 이유

Replay file header에는 `createdUnixMs`가 들어 있다.

```text
Run A 생성 시각 ≠ Run B 생성 시각
```

따라서 파일 48B header까지 포함한 전체 파일 byte는 같은 게임이라도 달라질 수 있다.

S024 harness의 `HashReplayRecordStream`은 다음만 FNV-1a로 hash한다.

```text
각 24B record header
+ 각 record payload
```

그리고 다음은 별도로 검증한다.

- file magic/version/header size
- record/snapshot/event count
- first/last tick
- 전체 file size
- record tick 단조 증가
- trailing byte 없음

실제 숫자도 정확히 48B 차이다.

```text
Replay file bytes      = 1,420,783,432
Hashed record bytes    = 1,420,783,384
차이                   = 48B file header
```

따라서 이력서에는 “Replay 파일 전체 SHA가 같았다”가 아니라 다음처럼 써야 한다.

> wall-clock header를 제외한 Replay record stream과 raw World keyframe이 일치했다.

---

## 8. Client Replay Player — 재생과 재시뮬레이션을 구분한다

### 8.1 Load 단계의 신뢰 경계

`ReplayPlayer`는 파일을 열 때 다음을 검사한다.

- magic, supported version, header size
- record count와 snapshot/event count 관계
- 최대 record count `4,194,304`
- record payload 최대 `16MiB`
- record header/type/payload size
- server tick 단조 증가
- Command payload version/domain/60B ABI
- Snapshot/Event FlatBuffers verifier
- header summary와 실제 count/tick 일치
- trailing byte 없음
- full Snapshot이 최소 하나 존재

payload 전부를 메모리에 올리지 않고 record header와 file offset을 index로 보관하며, 적용 시 scratch buffer로 다시 읽는다.

### 8.2 Seek

Seek는 target tick 이하에서 가장 가까운 full Snapshot을 찾는다.

```text
target tick 1,000
가장 가까운 full snapshot tick 990
→ applier reset
→ 990부터 1,000까지 record group 적용
```

현재 Snapshot은 `deltaBaseTick=0`인 full Snapshot이므로 seek 기준점으로 쓸 수 있다.

### 8.3 같은 tick의 적용 순서

파일에서 같은 tick record의 순서가 섞여 있어도 Player는 다음 순서로 적용한다.

```text
1. 같은 tick의 Snapshot 전부
2. 같은 tick의 Event 전부
```

Command record는 load 시 형식만 검증하고 `ApplyTickGroup`에서는 실행하지 않는다.

즉, 현재 Client Replay는 다음이다.

```text
Snapshot/Event presentation playback       = 구현됨
Command로 서버 GameSim을 처음부터 재실행     = Client Player에는 없음
```

### 8.4 Branch 한계

record tick이 뒤로 가는 non-monotonic Replay는 다음 오류로 거절한다.

```text
non-monotonic replay requires branch-aware playback
```

Chrono 이후 갈라진 여러 timeline을 한 `.wrpl`에서 branch-aware하게 재생하는 기능은 현재 Player 범위가 아니다.

---

## 9. World Keyframe — 내부 상태를 byte로 동결한다

### 9.1 현재 버전과 등록 수

현재 소스의 Keyframe version은 `5`다. `WorldKeyframe.cpp`의 `Register*` 호출을 read-only로 세면 총 `102개` store registration이 있다.

```text
100개 일반 trivially-copyable store
+ Transform custom codec
+ ChampionAI research transient custom codec
= 102 registrations
```

이 숫자는 현재 소스 구조 수치다. 이번 세션에서 runtime 저장 성공을 다시 측정한 값은 아니다.

### 9.2 저장 내용

```text
magic WKF1
version 5
tick index
RNG state
EntityManager slots/freeHead/aliveCount
EntityIdMap nextNetId + sorted bindings
등록된 component stores
```

각 일반 component store는 다음 세 vector를 저장한다.

```text
sparse index
dense EntityID
raw component data
```

registry 자체는 `unordered_map`이지만 저장 전에 `stableName`으로 정렬한다. NetId binding도 정렬한다. 컨테이너의 우연한 iteration order가 file byte 순서로 새지 않게 한 것이다.

### 9.3 완전성 gate

World에 존재하는 component store가 registry에 없으면 저장을 실패시킨다.

```text
새 component 추가
→ keyframe 등록을 잊음
→ 조용히 일부 상태만 저장하지 않음
→ Save가 hard fail
```

새 기능이 되감기에서만 사라지는 silent bug를 구조적으로 막는다.

### 9.4 Custom codec

`TransformComponent`는 children vector를 가져 raw memcpy할 수 없다. 서버 sim에서 hierarchy를 쓰지 않는다는 계약 아래 POD mirror로 저장하며 parent/children hierarchy가 발견되면 hard fail한다.

`ChampionAIResearchDebugComponent`는 authoritative state가 아니라 재유도 가능한 연구 trace다. 그래서 empty payload로 기록하고 복원 후 다시 만든다.

---

## 10. Restore는 실패해도 현재 게임을 망가뜨리면 안 된다

잘못된 keyframe을 live World에 절반 적용한 뒤 실패하면 서버 상태가 더 심하게 망가진다.

현재 복원은 세 단계다.

```text
1. Preflight: blob 전체 구조 검사
2. Stage: 새 CWorld/RNG/EntityIdMap에 decode
3. Commit: 모든 검사가 성공한 뒤 live state와 swap
```

Preflight는 다음을 검사한다.

- magic과 정확한 current version
- Entity allocator free-list topology와 alive count
- NetId/entity binding의 범위·정렬·중복
- 등록 store count와 blob store count 일치
- unknown/duplicate store hash
- payload bounds
- trailing byte 없음

Stage에서도 각 store sparse/dense/data topology를 검사한다.

최종 commit은 staged state와 live state를 swap하고 RNG/NetId/tick을 반영한다. 실패하면 live World, RNG, EntityIdMap, output tick이 변하지 않는 strong failure guarantee를 목표로 한다.

Spatial index는 authoritative 원본이 아니라 derived cache라 keyframe에 넣지 않는다. live spatial object는 유지하고 rewind caller가 복원된 component state에서 다시 계산한다.

---

## 11. Chrono Break — Debug용 과거 상태 복원

### 11.1 저장 간격과 window

Chrono는 `_DEBUG`에서만 동작한다.

```text
30 tick마다 1개
최대 90개
30Hz이므로 1초 간격
→ 최대 약 90초 window
```

### 11.2 World 밖의 room 상태도 저장한다

World keyframe만 복원하면 room이 따로 가진 값이 과거와 맞지 않을 수 있다. `RoomKeyframe`은 다음도 함께 가진다.

- minion wave state
- turret activation accumulator
- practice mode enabled
- practice respawn tuning
- practice minion attack-damage tuning

### 11.3 Rewind 순서

요청 target 이하에서 가장 가까운 keyframe을 고른 뒤 다음을 수행한다.

```text
World/RNG/NetId restore
→ room tick/wave/turret/practice state restore
→ pending command/replay backlog clear
→ lag history reset + restored tick 재기록
→ last broadcast/replay marker clear
→ restored tick보다 미래 keyframe 삭제
→ spatial index 재구축
→ paused 상태로 착지
→ timeline epoch/branch 증가
```

왜 queue를 지우는가?

```text
tick 1,000에서 받은 미래 command가 남아 있는데
tick 900으로 돌아감
→ 과거 World에 미래 입력이 섞임
```

왜 미래 keyframe을 지우는가?

```text
과거로 돌아간 순간 기존 미래와 새 미래가 갈라짐
→ 옛 branch의 keyframe은 현재 timeline에서 무효
```

### 11.4 정확한 한계

Chrono가 target `925`를 받았을 때 보유 keyframe이 `900`, `930`이라면 `900`을 고른다. 현재 구조는 `900`에서 command를 다시 실행해 정확히 `925`까지 전진하는 기능이 아니다.

따라서 다음은 구현되어 있다.

```text
가까운 과거 keyframe 복원 + branch identity 전환
```

다음은 별도 단계다.

```text
keyframe 복원 + command journal 재실행 + 임의 target tick exact replay
```

---

## 12. Replay hash와 World hash가 달랐던 사건

### 12.1 현상

초기 same-seed A/B에서 다음 결과가 나왔다.

```text
Replay hash: 같음
World keyframe hash: 다름
```

이 결과는 매우 중요한 단서를 준다.

```text
외부에 직렬화된 게임 결과는 같음
내부 raw byte 어딘가만 다름
```

### 12.2 원인

일반 component keyframe은 trivially-copyable `T`의 object representation을 raw copy한다. C++ compiler가 alignment를 위해 끼워 넣는 implicit padding byte는 의미 상태가 아니며 자동으로 0이 된다는 보장이 없다.

예를 들어 개념적으로 다음 구조가 있다고 하자.

```cpp
struct Example
{
    uint8_t flag;   // 1B
    // compiler padding 3B 가능
    float value;    // 4B
};
```

`flag`와 `value`가 같아도 중간 3B가 이전 stack 흔적을 가질 수 있다. FlatBuffers Replay는 의미 field만 직렬화하므로 같지만 raw keyframe은 padding까지 복사하므로 달라진다.

### 12.3 추적 과정

당시 보존 보고서의 흐름은 다음과 같다.

1. 초기 A/B의 다른 byte `393개`를 component와 offset에 매핑했다.
2. implicit gap과 empty tag representation을 명시적 zero-initialized reserved byte로 바꿨다.
3. 이후 장기 v3 두 run을 다시 교차 감사했다.
4. 의미 field는 같았지만 총 `26B` padding drift가 남았다.
5. `VisibilityComponent`: `2B × 10 entities = 20B`
6. `ZedSimComponent`: `3B × 2 entities = 6B`
7. 두 gap도 explicit zero-reserved field로 닫았다.
8. `sizeof`와 중요 `offsetof` assertion으로 ABI를 고정했다.
9. raw layout 변경에 맞춰 당시 Keyframe을 `v4`로 올리고 old blob은 fail-closed했다.

### 12.4 왜 이 사례가 강한가

단순히 “hash가 달라서 고쳤다”가 아니다.

```text
외부 결과 hash와 내부 상태 hash를 분리
→ 차이의 계층을 좁힘
→ byte offset을 component에 귀속
→ 의미 값과 object representation을 구분
→ layout 계약과 version을 함께 수정
→ 장기 A/B로 다시 검증
```

이는 결정론, C++ memory layout, serialization, regression design을 한 번에 설명할 수 있는 면접 사례다.

---

## 13. 54,000-tick A/B 수치를 정확히 읽기

### 13.1 실행 범위

| 항목 | 값 |
|---|---|
| build | Release x64 |
| seed | 42 |
| tick rate | 30Hz |
| ticks per run | 54,000 |
| simulation time | 1,800초 = 30분 |
| bots | 10, Blue/Red 5:5 |
| 포함 | GameRoom, AI, minion, structure, projectile, respawn, Snapshot, Event, Replay |
| 제외 | Client render, socket/IOCP fanout, UDP loss/reorder, Job/Fiber GameRoom 병렬화 |

### 13.2 결과 상태

| 항목 | Run A | Run B |
|---|---:|---:|
| p50 tick | 1.868ms | 1.979ms |
| p95 tick | 3.043ms | 3.294ms |
| p99 tick | 3.440ms | 3.551ms |
| max tick | 40.926ms | 22.644ms |
| deadline miss | 6/54,000 | 0/54,000 |
| deaths/respawns | 20/20 | 20/20 |
| active/inactive bots | 10/0 | 10/0 |
| final entities | 97 | 97 |

### 13.3 Replay/결정론 결과

| 항목 | Run A | Run B |
|---|---:|---:|
| Snapshot | 54,000 | 54,000 |
| Event | 89,018 | 89,018 |
| external Command | 0 | 0 |
| total records | 143,018 | 143,018 |
| file bytes | 1,420,783,432 | 1,420,783,432 |
| hashed record bytes | 1,420,783,384 | 1,420,783,384 |
| final keyframe bytes | 213,466 | 213,466 |
| replay stream FNV-1a | `F172FA227ACA7576` | 동일 |
| world keyframe FNV-1a | `3B12304F5110E999` | 동일 |
| final keyframe SHA-256 | `EA8CBF81223AB0A31B785596CD31562F5973B100AFBC62BDD3AAD9765982C19F` | 동일 |

### 13.4 세 hash의 역할

| Hash | 역할 | 한계 |
|---|---|---|
| Replay FNV-1a | 전체 record stream 차이를 빠르게 탐지 | 암호학적 무결성 증명은 아님 |
| World FNV-1a | raw final keyframe의 빠른 A/B 탐지 | 어떤 byte가 다른지는 별도 diff 필요 |
| SHA-256 | final keyframe artifact의 강한 byte identity | 한 시점만 보며 원인 설명은 안 함 |

FNV-1a는 보안 서명이 아니라 빠른 회귀 감지용이다. SHA-256도 “게임이 올바르다”를 증명하는 것이 아니라 두 final blob이 같다는 강한 지문이다.

---

## 14. 무엇을 증명했고, 무엇을 증명하지 않았는가

### 14.1 증명한 것

- 당시 Release x64 source와 Keyframe v4에서 seed 42의 두 54,000-tick run이 같은 Replay record stream을 만들었다.
- raw ECS/allocator/RNG/NetId final keyframe도 byte-identical했다.
- 10 bot, minion, structure, projectile, death/respawn, Snapshot/Event/Replay를 함께 통과했다.
- 1.4GB급 Replay를 RAM 누적 대신 spool하고 atomic publish했다.
- padding drift를 외부 결과 divergence와 구분해 제거했다.

### 14.2 증명하지 않은 것

- 모든 seed와 모든 champion 조합의 결정론
- 다른 CPU, compiler, compiler flag, OS 사이의 cross-platform bit determinism
- 현재 Keyframe v5의 재실행 결과
- 실제 10 external clients와 IOCP를 포함한 wall-clock 30분
- UDP loss/reorder/reconnect 환경의 결정론
- GameRoom JobSystem 병렬화 후의 결정론
- Replay Client가 Command를 재실행하는 authoritative re-simulation
- Chrono의 임의 tick exact replay

### 14.3 float 경계

현재 GameSim은 float을 사용한다. 같은 binary와 환경의 A/B는 강하게 검증했지만, compiler·instruction set·최적화 flag가 달라지면 연산 순서와 중간 정밀도가 달라질 가능성이 있다.

따라서 “플랫폼 독립 lockstep 결정론”이라고 부르지 않는다. 현재 근거는 **same-build/same-environment deterministic regression**이다.

---

## 15. 현재·과거·계획을 섞지 않는 표

| 항목 | 현재 소스 | 보존 실행 근거 | 판정 |
|---|---|---|---|
| 30Hz fixed time | 존재 | S024 54,000 tick | 구현+과거 실행 확인 |
| seeded/stateful RNG | 존재 | same-seed/seed+1 SimLab 및 S024 | 구현+과거 실행 확인 |
| sorted entity iterator | 존재 | authoritative systems 사용 | 구현 확인 |
| Replay format | v2, v1 reader support | Replay contract PASS | 구현+과거 실행 확인 |
| Recorder spool/atomic publish | 존재 | 1.420GB ×2, retry contract PASS | 구현+과거 실행 확인 |
| Client Snapshot/Event playback | 존재 | 과거 replay 사용 문서 | 구현 확인, 이번 세션 미실행 |
| World Keyframe | 현재 v5 | 장기 A/B는 v4 | 현재 구조 확인, current 재실행 필요 |
| Keyframe registrations | source call site 102 | current runtime count 미실행 | 코드 수치 |
| Chrono | Debug, 30 tick × 90 | 관련 과거 probe/report | Debug 기능, Release 아님 |
| exact command re-sim to arbitrary tick | 일부 journal 계약만 존재 | 완전 end-to-end 근거 없음 | 미완성 |
| branch-aware `.wrpl` playback | Player가 non-monotonic 거절 | 없음 | 미구현 |
| JobSystem 후 deterministic merge | 설계 방향 | 없음 | 계획 |

---

## 16. 완성 방향 — 이후 검증 계획

이번 세션에서는 아래 작업을 실행하지 않는다. 실제 적용·빌드 단계에서 닫을 gate다.

### Stage 0 — current v5 기준선 재고정

```text
Debug SimLab build/probe
→ Release GameRoom short A/B
→ current keyframe v5 save/restore/save byte equality
→ current 102-store completeness 확인
```

성공 기준:

- same seed A/B의 per-tick/final hash 일치
- seed+1 hash 불일치
- corrupt blob 각 사례에서 live state 불변
- v4 blob을 v5가 잘못 읽지 않고 fail-closed

### Stage 1 — current Release 장기 A/B

```text
1,800 tick smoke
→ 20,000 tick liveness regression
→ 54,000 tick ×2
```

보존할 값:

- replay record stream hash/bytes/count
- final world FNV/SHA-256/bytes
- first divergent tick
- p50/p95/p99/max/deadline miss
- entity/memory/handle/lifecycle counters

### Stage 2 — 입력 공간 확장

- seed 42 하나에서 multi-seed matrix로 확장
- champion roster 조합 변경
- player command가 있는 recorded-input scenario 추가
- 동일 seed 반복 횟수 확대

### Stage 3 — exact replay

```text
가장 가까운 full keyframe restore
→ journal된 faithful command를 execution tick 순으로 재주입
→ target tick까지 fixed-step
→ target state hash와 원본 hash 비교
```

ControlPlane/ObservationOnly처럼 faithful re-sim 대상이 아닌 명령은 별도 정책을 명시한다.

### Stage 4 — 병렬화 결정론 gate

Server JobSystem을 붙이기 전에 다음을 고정한다.

```text
worker는 World 직접 write 금지
worker-local result 생성
stable key로 deterministic sort/merge
RNG stream 분할 또는 owner-only RNG
event sequence는 commit 단계에서 부여
```

성공 기준은 성능 향상보다 먼저 다음이다.

- ThreadOnly/FiberFull 결과 hash 동일
- worker count `1/2/4/...`에서 결과 동일
- 반복 run에서 first divergent tick 없음
- job completion order를 흔들어도 commit 결과 동일

### Stage 5 — 환경 범위 확장

- Debug/Release 비교는 결과 동등성 참고용으로만 사용
- compiler/optimization flag matrix
- 서로 다른 CPU에서 serialized semantic state 비교
- 필요하면 float-sensitive path를 quantization/fixed-point 또는 명시적 tolerance 계약으로 분리

모든 platform에서 raw byte가 반드시 같아야 하는지, authoritative server 한 binary 안에서 회귀가 같으면 되는지를 먼저 제품 요구사항으로 결정한다.

---

## 17. Debug · Release 검증 매트릭스

| Gate | Debug | Release | 이유 |
|---|---|---|---|
| unit/contract assertions | 필수 | 필수 | 빠른 구조 오류 탐지 |
| corrupt keyframe atomic failure | 필수 | 최소 smoke | live state 오염 차단 |
| save→restore→save byte equality | 필수 | 필수 | codec 자기일관성 |
| same-seed / seed+1 | 필수 | 필수 | 회귀 hash 유효성 |
| Chrono capture/rewind | 필수 | 해당 없음 | Debug-only 기능 |
| 54,000-tick performance | 참고 | 필수 | Debug timing은 채택 근거가 아님 |
| replay full parse/publish retry | 필수 | 필수 | 파일 수명 계약 |
| JobSystem deterministic merge | stress | product A/B | correctness와 성능 분리 |

Debug에서 hash가 맞는 것은 Release 성능을 증명하지 않는다. Release에서 빠른 것은 결과 결정론을 증명하지 않는다. 두 gate를 모두 통과해야 한다.

---

## 18. 이력서 문장

### 18.1 결정론 구조형

> 30Hz fixed tick, seed/state 주입 RNG, EntityID 정렬 순회를 기반으로 서버 권위 GameSim의 결정론 회귀 구조를 설계하고, Replay record stream과 raw ECS keyframe을 분리 비교해 외부 결과와 내부 상태 divergence를 함께 탐지했습니다.

### 18.2 장기 수치형

> Release x64 10-bot GameRoom을 seed 42로 54,000 tick씩 두 차례 실행해 run당 Snapshot 54,000개·Event 89,018개·Replay 143,018 records를 처리하고, Replay stream FNV `F172FA227ACA7576`, World FNV `3B12304F5110E999`, final-state SHA-256의 일치를 검증했습니다.

면접에서는 반드시 덧붙인다.

```text
30분 wall-clock online test가 아니라
30분 simulation-time accelerated headless soak이며
당시 Keyframe v4 기준입니다.
```

### 18.3 Padding 문제 해결형

> Replay hash는 같지만 raw World hash가 달라지는 결정론 결함을 byte offset까지 추적해 초기 393B와 잔여 26B를 C++ implicit padding으로 특정하고, explicit zero-reserved field·`sizeof/offsetof` ABI assertion·Keyframe version bump로 닫은 뒤 54,000-tick A/B의 raw final-state byte 일치를 재검증했습니다.

### 18.4 Replay 수명형

> match 전체 record의 RAM 누적을 temp spool+sealed retry+atomic publish 구조로 전환해, run당 1,420,783,432B·143,018-record Replay를 0.666/0.639초에 finalize하고 전체 record stream parse/hash를 통과시켰습니다.

“메모리를 몇 % 줄였다”는 Before 수치가 없으므로 쓰지 않는다.

### 18.5 Keyframe/Chrono 구조형

> ECS allocator·RNG·NetId·component store를 저장하는 versioned World keyframe과 staged restore를 구현하고, Debug에서 1초 간격 90개 keyframe의 최대 90초 rewind, 미래 command/keyframe 폐기, timeline epoch/branch 분리를 구성했습니다.

### 18.6 한 문장 압축형

> 30Hz 서버 GameSim의 Replay stream과 raw ECS keyframe을 이중 hash하는 결정론 gate를 구축해 10-bot 54,000-tick A/B 일치를 검증하고, Replay는 같지만 World가 달랐던 26B padding drift까지 ABI·version 계약으로 제거했습니다.

---

## 19. 이력서에서 쓰면 안 되는 문장

| 쓰면 안 되는 말 | 이유 | 정확한 말 |
|---|---|---|
| 모든 환경에서 완전 결정론 | cross-platform/compiler 검증 없음 | same-build/environment A/B 결정론 |
| 현재 v5도 54,000 tick 검증 완료 | 장기 evidence는 v4 | 과거 v4 검증, current v5 재검증 필요 |
| Replay 파일 전체가 byte-identical | createdUnixMs header가 다를 수 있음 | 48B header 제외 record stream 동일 |
| Client Replay가 command로 GameSim 재실행 | Player는 Snapshot/Event만 적용 | presentation playback |
| Chrono는 정확한 임의 tick rewind | 가장 가까운 keyframe으로 복원 | 최대 1초 간격 keyframe restore |
| 30분 온라인 서버 검증 | accelerated headless simulation | 30분 simulation-time soak |
| Bot command를 모두 Replay에 저장 | Bot은 deterministic regeneration | external command 0이 의도된 결과 |
| FNV hash가 충돌 없는 증명 | 빠른 회귀 탐지 hash | SHA-256도 함께 보존 |
| 1.4GB Replay라 메모리를 1.4GB 절약 | 이전 process memory Before 없음 | 전체 record RAM 누적을 spool로 회피 |

---

## 20. 면접 답변

### 20.1 30초

> Winters의 결정론은 30Hz fixed tick, 상태를 저장할 수 있는 seeded RNG, EntityID 정렬 순회를 기반으로 합니다. 검증은 화면 결과인 Replay record stream과 내부 ECS 원장인 World keyframe을 따로 hash했습니다. 10-bot GameRoom을 54,000 tick씩 두 번 실행해 두 hash와 final SHA가 일치했고, 그 과정에서 Replay는 같지만 World가 달랐던 C++ padding drift까지 찾아 explicit reserved byte와 ABI assertion으로 닫았습니다.

### 20.2 90초

> 결정론을 단순히 same seed라고 정의하지 않고, 같은 seed·입력·코드·데이터와 고정된 처리 순서에서 같은 authoritative state가 나오는 계약으로 잡았습니다. 시간은 30Hz fixed tick, 우연은 state를 keyframe에 저장하는 RNG, 순회는 EntityID sort로 고정했습니다. 검증도 두 층으로 나눴습니다. Snapshot/Event/Command record stream hash는 서버가 외부에 보낸 결과를 보고, raw World keyframe hash는 allocator, RNG, NetId, sparse/dense component 배치까지 봅니다. 실제 초기 A/B에서는 Replay hash가 같고 World hash만 달랐는데, byte diff를 component offset에 매핑해 implicit padding 393B와 나중에 남은 26B를 찾았습니다. 이를 explicit zero-reserved byte와 sizeof/offsetof assertion, keyframe version bump로 닫았습니다. 최종 당시 v4 Release 검증에서는 10-bot 54,000-tick 두 run의 143,018-record Replay와 213,466B final keyframe, SHA-256까지 일치했습니다. 다만 이는 accelerated headless simulation이며 현재 source v5는 재검증 전이라고 구분해 설명합니다.

### 20.3 3분 답변 순서

1. 결정론 정의: 같은 입력과 같은 순서에서 같은 authoritative state.
2. 세 기둥: 30Hz fixed tick, stateful RNG, sorted entity/command order.
3. 두 관측면: Replay는 외부 영화, Keyframe은 내부 원장.
4. Padding 사건: Replay 같음/World 다름 → raw representation 문제로 범위 축소.
5. 해결: byte mapping → explicit reserved → ABI assertions → version bump.
6. 실측: 10 bots, 54,000 ticks ×2, 143,018 records/run, 세 hash 일치.
7. Replay lifetime: 1.420GB spool, atomic publish, 0.666/0.639초 finalize.
8. 경계: historical v4, headless simulation-time, cross-platform 아님.
9. 다음 단계: current v5, multi-seed, exact command re-sim, worker deterministic merge.

---

## 21. 자주 나오는 꼬리질문

### Q1. 같은 seed면 자동으로 결정론적인가요?

아니다. RNG 호출 순서, Entity 순회, command 정렬, float 연산·merge 순서가 같아야 한다. seed는 시작 상태 한 조각일 뿐이다.

### Q2. Replay hash가 같은데 왜 World hash가 다를 수 있나요?

Replay는 의미 field만 직렬화하지만 raw keyframe은 component object representation과 padding까지 저장한다. 그래서 외부 게임 결과는 같아도 의미 없는 내부 padding byte가 다를 수 있다.

### Q3. padding이 의미가 없는데 왜 고쳤나요?

raw keyframe을 bit-exact regression과 restore artifact로 사용할 때 padding drift는 진짜 상태 divergence를 가리는 noise가 된다. 또한 저장 파일의 재현성과 ABI version 계약을 깨뜨린다.

### Q4. 왜 모든 component를 FlatBuffers 같은 field serializer로 저장하지 않았나요?

raw sparse/dense/data는 내부 ECS 상태와 배치를 빠르고 완전하게 동결하기 쉽다. 대신 padding·ABI·version 의존 비용이 있다. 외부 장기 호환 save format이라면 field-based serialization이 더 적합할 수 있다.

### Q5. World keyframe v5가 v4를 읽을 수 있나요?

현재 restore는 version이 current v5와 정확히 일치해야 한다. migration 없이 old layout을 잘못 읽기보다 fail-closed한다.

### Q6. Replay Player가 Command도 읽는데 왜 재시뮬레이션이 아닌가요?

Load 단계에서 Command 형식은 검증하지만 ApplyTickGroup은 Snapshot을 먼저, Event를 다음에 적용하고 Command를 실행하지 않는다. Client 기능은 presentation playback이다.

### Q7. 왜 Bot command count가 0인가요?

Bot AI는 같은 seed와 상태에서 다시 생성되는 내부 producer이므로 journal하지 않는다. headless soak에는 외부 player input도 없었다.

### Q8. hash 하나면 충분하지 않나요?

관측 범위가 다르다. Replay hash는 외부 결과, World hash는 내부 상태, SHA-256은 final artifact byte identity를 본다. 둘을 분리했기 때문에 padding 문제를 gameplay divergence와 구분할 수 있었다.

### Q9. FNV-1a면 충돌하지 않나요?

충돌 가능성은 있다. 빠른 반복 회귀용으로 FNV를 쓰고 final keyframe SHA-256도 함께 보존했다. 어느 hash도 게임 규칙 자체의 정답을 증명하지는 않는다.

### Q10. JobSystem을 붙여도 결정론을 유지할 수 있나요?

가능하지만 worker가 World를 임의 순서로 직접 수정하면 안 된다. immutable input에서 local result를 만들고 stable key로 정렬해 tick owner가 한 순서로 commit해야 한다. RNG도 owner-only 또는 안정적인 substream이 필요하다.

### Q11. Chrono는 왜 Release에 없나요?

현재 목적이 live-authoring과 디버깅이며 keyframe 메모리, branch UX, 정확한 command re-sim 계약이 production 수준으로 닫히지 않았기 때문이다.

### Q12. 30분 테스트가 실제로 30분 걸렸나요?

아니다. 1,800초 분량의 simulation을 wall-clock pacing 없이 accelerated headless로 실행했다. 실제 wall time은 약 106.216초와 112.543초였다.

### Q13. cross-platform lockstep이 가능한가요?

현재 증거로는 주장하지 않는다. float, compiler, instruction set, library 차이를 별도 matrix로 검증하거나 deterministic arithmetic 계약을 추가해야 한다.

### Q14. Replay가 1.4GB면 완성된 것인가요?

수명과 atomic publish는 닫았지만 용량은 기술 부채다. Snapshot debug field 분리, AOI, change mask, delta, 압축 정책이 별도로 필요하다.

---

## 22. 내가 이해했는지 확인하는 셀프 테스트

### 문제

1. 결정론이 “매번 같은 실행 시간”을 뜻하지 않는 이유는?
2. same seed 외에 고정해야 하는 세 가지는?
3. Replay hash와 World hash의 관측 범위 차이는?
4. 왜 Replay file 전체가 아니라 record stream을 hash했는가?
5. 1,420,783,432와 1,420,783,384의 차이는 몇 byte이며 무엇인가?
6. Bot command count 0이 정상인 이유는?
7. Client Replay Player는 Command를 어떻게 처리하는가?
8. Keyframe에 RNG state가 필요한 이유는?
9. registry를 stableName으로 정렬하는 이유는?
10. 미등록 component store가 있을 때 Save가 실패해야 하는 이유는?
11. staged restore가 필요한 이유는?
12. Spatial index를 keyframe에 넣지 않는 이유는?
13. padding 26B는 어느 component에서 나왔는가?
14. 54,000 tick은 몇 초인가?
15. 장기 A/B 당시 Keyframe 버전과 현재 버전은?
16. Chrono의 간격·개수·최대 window는?
17. Chrono가 exact arbitrary-tick replay가 아닌 이유는?
18. JobSystem 결과를 어떤 순서로 merge해야 하는가?
19. S024가 포함하지 않은 production 경로 세 가지는?
20. 이력서에서 가장 강한 문제 해결 한 문장은?

### 한 줄 정답

1. OS 부하로 시간은 달라도 계산 결과는 같을 수 있기 때문이다.
2. 입력/command order, Entity/phase order, RNG 호출·연산 순서다.
3. Replay는 외부 직렬화 결과, World는 내부 ECS/RNG/NetId raw state다.
4. 48B header의 `createdUnixMs`가 run마다 다르기 때문이다.
5. 48B, ReplayFileHeader다.
6. Bot AI command는 deterministic regeneration 대상이고 외부 player가 없었기 때문이다.
7. 형식은 검증하지만 playback에는 적용하지 않는다.
8. 복원 뒤 다음 난수부터 같은 미래를 이어야 하기 때문이다.
9. unordered registry iteration order가 blob 순서에 새는 것을 막기 위해서다.
10. 일부 상태만 조용히 빠지는 restore bug를 막기 위해서다.
11. corrupt blob이 live World를 절반 변경하는 것을 막기 위해서다.
12. authoritative state에서 다시 만들 수 있는 derived cache이기 때문이다.
13. Visibility `2B×10`, ZedSim `3B×2`, 합계 26B다.
14. 1,800초, simulation-time 30분이다.
15. historical v4, current v5다.
16. 30 tick, 90개, 약 90초다.
17. 가장 가까운 keyframe만 복원하고 command로 target까지 재실행하지 않기 때문이다.
18. stable EntityID/sessionId/phase key 순서로 tick owner가 commit한다.
19. Client render, socket/IOCP 외부 fanout, UDP loss/reorder, Job/Fiber 중 셋이다.
20. Replay는 같지만 World가 다른 padding drift를 byte까지 추적해 ABI/version 계약으로 닫았다는 문장이다.

---

## 23. 코드·문서 근거 지도

### 결정론 primitive

- `Shared/GameSim/Core/Determinism/DeterministicTime.h`
- `Shared/GameSim/Core/Determinism/DeterministicRng.h`
- `Shared/GameSim/Systems/DeterministicEntityIterator/DeterministicEntityIterator.h`

### Replay format/record/playback

- `Shared/Replay/ReplayFormat.h`
- `Server/Public/Game/ReplayRecorder.h`
- `Server/Private/Game/ReplayRecorder.cpp`
- `Client/Public/Replay/ReplayPlayer.h`
- `Client/Private/Replay/ReplayPlayer.cpp`
- `Tools/Harness/ReplayCommandContractProbe.cpp`

### Keyframe/Chrono

- `Shared/GameSim/Core/Checkpoint/WorldKeyframe.h`
- `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- `Shared/GameSim/Core/Checkpoint/KeyframeComponentRegistry.h`
- `Server/Public/Game/GameRoom.h`
- `Server/Private/Game/GameRoomCommands.cpp`
- `Tools/SimLab/main.cpp`

### 장기 실측

- `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md`
- `Tools/Harness/GameRoomBotMatchSoak.cpp`
- `.md/build/evidence/s024_bot_soak/release_ticks_54000_seed_42_20260714_032420_855_acca44c0`

---

## 24. 최종 기억 문장

> Winters의 결정론은 “seed를 고정했다”가 아니라, 30Hz 시간·RNG state·Entity/Command 순서를 고정하고 외부 Replay와 내부 World keyframe을 따로 비교한 구조다. 이 이중 관측 덕분에 게임 결과는 같지만 raw state만 달랐던 C++ padding drift를 찾아냈고, 당시 v4 10-bot 54,000-tick A/B에서 Replay stream·World hash·final SHA 일치로 다시 닫았다.
