# CONQUEST 04 — ECS와 EntityHandle

> 목표: ECS를 “빠르다고 들은 구조”가 아니라, Winters에서 데이터가 실제로 어떻게 저장되고
> 엔티티 삭제·재사용 버그를 어떻게 막는지 코드와 검증 수치로 설명한다.
>
> 상태: `LEARNING` — 코드·기존 검증 근거·면접 답변 작성 완료, 본인 말하기 확인 전
>
> 기준일: 2026-07-19

---

## 0. 이번 단원의 결론부터

Winters의 ECS는 다음 네 가지로 이해하면 된다.

1. **Entity**: 게임 속 대상을 가리키는 번호표다.
2. **Component**: 위치, 체력, 이동 속도처럼 그 대상이 가진 데이터다.
3. **System**: 같은 종류의 데이터를 모아서 처리하는 함수다.
4. **World**: 번호표와 모든 Component 저장소를 관리하는 장부다.

Winters가 이 구조에서 해결하려 한 핵심 문제는 두 가지다.

- 같은 Component를 연속 메모리에 모아 CPU가 빠르게 순회하게 한다.
- 죽은 엔티티의 번호가 새 엔티티에게 재사용돼도, 오래된 참조가 새 대상을 가리키지 못하게 한다.

두 번째 문제를 해결하는 것이 **generation이 포함된 `EntityHandle`**이다.

다만 현재 상태를 정확히 말해야 한다.

- sparse-set 저장소: 구현됨
- generation handle과 stale handle 차단: 구현 및 투사체 계약으로 검증됨
- keyframe에서 allocator와 저장 순서 복원: 구현됨
- CommandBuffer 자체: 구현됨
- CommandBuffer의 프로덕션 `Flush()` 연결: 현재 검색으로 확인되지 않음

즉 “ECS가 완벽히 끝났다”가 아니라, **핵심 저장·수명 안전성은 동작하고 구조 변경 지연 배선은
미완료**라고 설명하는 것이 정확하다.

---

## 1. ECS가 왜 필요한가

### 1.1 쉬운 비유: 학생과 출석부

학생 객체 하나에 모든 정보를 넣는 전통적인 방식은 다음과 비슷하다.

```text
학생 1 객체 = 이름 + 키 + 몸무게 + 성적 + 출석 + 주소 + 사진 + ...
학생 2 객체 = 이름 + 키 + 몸무게 + 성적 + 출석 + 주소 + 사진 + ...
학생 3 객체 = 이름 + 키 + 몸무게 + 성적 + 출석 + 주소 + 사진 + ...
```

오늘 필요한 것이 “모든 학생의 출석만 확인”하는 일이어도, 메모리에는 다른 정보가 함께 섞여 있다.

ECS는 항목별 장부를 따로 만든다.

```text
출석 장부 = 학생 1 출석, 학생 2 출석, 학생 3 출석, ...
성적 장부 = 학생 1 성적, 학생 2 성적, 학생 3 성적, ...
주소 장부 = 학생 1 주소, 학생 2 주소, 학생 3 주소, ...
```

출석을 처리하는 System은 출석 장부만 연속으로 읽는다. LoL식으로 바꾸면 이동 System은
`Transform`과 `Movement`를, 체력 System은 `Health`를 처리한다.

### 1.2 Winters가 순수 ECS만 쓰는 것은 아니다

Winters는 씬과 일부 게임 오브젝트의 OOP 구조를 유지하면서, 대량 데이터 처리에 ECS를 섞은
하이브리드 구조다. 따라서 면접에서 “모든 것을 ECS로 바꿨다”고 말하면 틀린다.

정확한 설명은 다음과 같다.

> 씬·수명 주기 같은 상위 orchestration에는 기존 객체 구조를 유지하고, 반복 처리되는 게임 상태는
> sparse-set ECS로 모아 데이터 중심으로 순회했습니다.

---

## 2. ComponentStore: sparse / dense / data 세 배열

근거: `Engine/Public/ECS/ComponentStore.h`

각 Component 타입은 `CComponentStore<T>` 하나에 저장된다.

```text
sparse[EntityID] = dense 배열에서의 위치
dense[i]         = i번째 데이터의 EntityID
data[i]          = i번째 Component 실제 값
```

예를 들어 체력을 가진 Entity가 2, 7, 10이라면 다음처럼 볼 수 있다.

```text
dense = [2, 7, 10]
data  = [HP(2), HP(7), HP(10)]

sparse[2]  = 0
sparse[7]  = 1
sparse[10] = 2
```

Entity 7의 체력을 찾을 때는 다음 두 단계다.

```text
sparse[7] -> 1
data[1]   -> HP(7)
```

### 2.1 무엇이 빨라지는가

- `Has(entity)`: sparse 인덱스를 확인하므로 O(1)
- `Get(entity)`: sparse로 data 위치를 찾아 O(1)
- `Add`: dense/data 끝에 넣어 amortized O(1)
- `Remove`: swap-remove로 O(1)
- 같은 Component 전체 순회: `data`가 연속 배열이라 cache locality에 유리

여기서 O(1)은 “무조건 1 CPU cycle”이라는 뜻이 아니다. 엔티티 수가 늘어도 탐색 단계가 선형으로
늘지 않는다는 복잡도 표현이다.

### 2.2 swap-remove를 그림으로 이해하기

Entity 7을 지운다고 해보자.

```text
삭제 전
dense = [2, 7, 10]
data  = [A, B, C]
             ^ 삭제

마지막 Entity 10을 빈 자리로 이동
dense = [2, 10]
data  = [A, C]

sparse[10] = 1로 수정
sparse[7]  = INVALID
```

중간 원소 뒤를 모두 한 칸씩 당기지 않기 때문에 빠르다. 대신 비용이 있다.

- 삭제하면 순서가 바뀐다.
- 순회 중 삭제하면 아직 처리하지 않은 원소가 현재 위치로 이동한다.
- 순서가 게임 결과에 영향을 주는 코드는 별도의 정렬 또는 결정성 규칙이 필요하다.

“빠른 삭제”와 “순서 보존”을 동시에 공짜로 얻는 구조는 아니다.

---

## 3. World와 ForEach는 어떻게 묶이는가

근거: `Engine/Public/ECS/World.h`, `Engine/Private/ECS/World.cpp`

`CWorld`는 Component 타입을 키로 사용해 타입별 저장소를 보관한다.

```cpp
unordered_map<type_index, unique_ptr<IComponentStoreBase>>
```

System은 보통 `ForEach<T1, T2>`처럼 필요한 Component 조합을 요청한다.

```text
ForEach<Transform, Movement>
  -> Transform 저장소를 처음부터 끝까지 순회
  -> 같은 Entity가 Movement도 가지는지 sparse로 확인
  -> 둘 다 있으면 함수 실행
```

### 3.1 중요한 현재 구현 특성

Winters의 2·3 Component `ForEach`는 **첫 번째 타입의 dense 배열을 항상 driver로 사용**한다.

```text
ForEach<A, B> -> A 개수만큼 순회
ForEach<B, A> -> B 개수만큼 순회
```

예를 들어 A가 10,000개, B가 100개라면 `ForEach<A, B>`는 10,000개를 검사하지만
`ForEach<B, A>`는 100개만 검사한다. 결과 집합이 같더라도 비용은 달라질 수 있다.

현재 구현에는 “가장 작은 저장소를 자동으로 고르는 최적화”가 없다. 따라서 호출자가 희소한
Component를 앞에 놓아야 하는 **암묵적 성능 계약**이 있다.

이것은 면접에서 좋은 트레이드오프 설명이 된다.

> 구현을 단순하게 유지한 대신 첫 Component가 순회 driver가 됩니다. 그래서 호출 순서가 비용에
> 영향을 주며, 향후에는 저장소 크기를 비교해 가장 작은 집합을 driver로 선택할 여지가 있습니다.

---

## 4. EntityID만 쓰면 생기는 진짜 버그

`EntityID`는 `uint32_t` 인덱스다. 빠르고 sparse 배열의 index로 쓰기 좋다.

하지만 다음 상황이 문제다.

```text
1. 챔피언 A 생성 -> EntityID 7
2. 투사체가 표적으로 숫자 7을 기억
3. 챔피언 A 삭제
4. 빈 슬롯 7을 미니언 B가 재사용
5. 늦게 도착한 투사체가 숫자 7을 조회
6. 챔피언 A가 아니라 미니언 B에게 적중할 위험
```

숫자 7만 보면 “예전 7”과 “지금 7”을 구별할 수 없다. 이것을 stale reference 또는
use-after-recycle 문제로 볼 수 있다.

---

## 5. EntityHandle: 번호표에 발급 회차를 붙인다

근거: `Engine/Public/ECS/Entity.h`

Winters의 `EntityHandle`은 하나의 `uint64_t value`에 두 값을 넣는다.

```text
상위 32 bit = generation, 발급 회차
하위 32 bit = EntityID, 슬롯 번호
```

패킹 코드는 다음 형태다.

```cpp
(uint64_t(generation) << 32) | id
```

쉽게 말하면 극장 좌석 번호에 공연 회차를 붙이는 것이다.

```text
7번 좌석, 1회차 -> Handle(7, 1)
7번 좌석, 3회차 -> Handle(7, 3)
```

좌석 번호는 같지만 다른 공연의 표다. 1회차 표로 3회차 공연에 들어갈 수 없다.

### 5.1 Winters의 odd/even generation 규칙

현재 구현은 generation의 홀짝에 생존 상태를 함께 담는다.

```text
홀수 generation = 살아 있음
짝수 generation = 죽어서 free-list에 있음
```

예시는 다음과 같다.

```text
Entity 7 최초 생성   -> generation 1, alive
Entity 7 삭제        -> generation 2, dead
슬롯 7 재사용        -> generation 3, alive
다시 삭제            -> generation 4, dead
다시 재사용          -> generation 5, alive
```

오래된 `(7, 1)` 핸들을 `TryResolve`하면 현재 슬롯의 generation 3과 다르므로 실패한다.

### 5.2 free-list는 무엇인가

삭제된 Entity 슬롯을 매번 전체 탐색하지 않도록, 빈 슬롯끼리 다음 빈 슬롯 번호를 연결한다.

```text
freeHead -> 7 -> 12 -> 20 -> NULL
```

새 Entity를 만들 때 `freeHead`의 슬롯을 꺼내므로 재사용 경로는 O(1)이다. 새 슬롯이 필요할 때는
vector 끝에 추가하므로 amortized O(1)이다.

### 5.3 TryResolve가 확인하는 것

`CEntityManager::TryResolve`는 다음을 모두 확인한다.

1. 핸들이 null 또는 generation 0이 아닌가
2. EntityID가 슬롯 배열 범위 안인가
3. 핸들의 generation과 현재 슬롯 generation이 같은가
4. 현재 generation이 alive를 뜻하는 홀수인가

모두 통과해야 현재 `EntityID`를 돌려준다.

### 5.4 EntityID가 아직 남아 있는 이유와 위험

코드 주석도 `EntityID`를 “index-only legacy id”라고 부른다. ComponentStore의 sparse index와
hot loop에서는 여전히 단순 정수가 편하고 빠르기 때문에 완전히 제거하지 않았다.

하지만 `DestroyEntity(EntityID)` 같은 API에 오래된 ID를 전달하면 generation을 비교하지 않는다.
그 사이 같은 슬롯이 재사용됐다면 새 엔티티를 잘못 파괴할 수 있다.

따라서 현재 채택 기준은 다음처럼 말할 수 있다.

- 한 번의 안전한 순회 안에서 잠깐 쓰는 index: `EntityID`
- 프레임을 넘겨 보관하거나 projectile source/target처럼 수명이 중요한 참조: `EntityHandle`

이것은 완전한 migration이 아니라 **명시적으로 관리 중인 기술 부채**다.

### 5.5 generation도 영원하지는 않다

generation은 32 bit이고 alive 값은 홀수만 사용한다. 같은 슬롯이 약 `2^31`회의 삭제·재사용을
거치면 과거 generation과 다시 만날 이론적 가능성이 있다. 일반 게임 세션에서는 사실상 도달하기
어렵지만, “수학적으로 절대 충돌하지 않는다”고 말하면 안 된다.

---

## 6. EntityHandle과 NetEntityId는 다른 문제다

근거: `Shared/GameSim/Replication/EntityIdMap.h`

`EntityHandle`은 현재 프로세스의 World 안에서 수명을 안전하게 확인하는 로컬 핸들이다.
그 값을 그대로 네트워크 패킷이나 저장 파일의 영구 ID로 사용하면 안 된다.

서버와 클라이언트는 각자 로컬 EntityID가 다를 수 있기 때문에, Winters는 별도의
`NetEntityId = uint32_t`와 양방향 map을 사용한다.

```text
서버 로컬 Entity/Handle
       <-> NetEntityId
       <-> 클라이언트 로컬 Entity
```

정리하면 다음과 같다.

- `EntityID`: 한 World 안의 빠른 배열 index
- `EntityHandle`: 한 World 안에서 generation까지 확인하는 수명 안전 참조
- `NetEntityId`: 서버와 클라이언트가 같은 대상을 말하기 위한 wire identity

세 개를 하나로 섞지 않은 것이 핵심이다.

---

## 7. Entity 파괴는 Component만 지우면 끝이 아니다

근거: `Engine/Private/ECS/World.cpp`

`CWorld::DestroyEntity`는 모든 ComponentStore에서 해당 Entity 데이터를 제거한 뒤 EntityManager의
슬롯을 죽인다. Transform 계층이 있으면 부모의 children 목록과 자식의 parent 연결도 정리한다.

왜 중요한가?

```text
부모 Entity 삭제
  -> 자식이 계속 죽은 부모를 가리키면 world transform 계산 오류
  -> 부모 children에 죽은 번호가 남으면 stale traversal
```

즉 lifecycle closure는 단순히 alive flag 하나를 끄는 일이 아니다. 연결 관계와 Component 저장소를
함께 닫아야 한다.

---

## 8. 순회 중 생성·삭제와 CommandBuffer의 현재 상태

근거:

- `Engine/Public/ECS/CCommandBuffer.h`
- `Engine/Private/ECS/CommandBuffer.cpp`
- `Engine/Private/ECS/Systems/CoreSystems.cpp:119`

### 8.1 왜 지연해야 하나

`ForEach`가 dense 배열의 index를 증가시키는 중 swap-remove가 일어나면, 마지막 원소가 현재 칸으로
이동한다. 루프가 다음 index로 넘어가면 이동한 원소를 건너뛸 수 있다.

그래서 일반적인 해법은 다음과 같다.

```text
순회 중: “이 Entity를 나중에 삭제해줘”라고 기록
순회 후: 기록한 명령을 한꺼번에 Flush
```

### 8.2 구현돼 있는 것

`CCommandBuffer`에는 다음 메커니즘이 있다.

- EntityID/EntityHandle create와 destroy 예약
- 임의 command 예약
- 각 예약 벡터를 mutex로 보호
- `Flush`에서 짧게 lock을 잡고 로컬 벡터와 swap
- lock을 놓은 뒤 `ID creates -> handle creates -> commands -> ID destroys -> handle destroys` 실행

사용자 함수를 mutex를 잡은 채 실행하지 않는 점은 좋다. 여러 worker의 예약 수집과 실제 World
수정을 분리한다.

### 8.3 아직 확인되지 않은 것

2026-07-19 현재 프로덕션 코드 검색에서는 다음을 찾지 못했다.

- `CCommandBuffer::Flush(CWorld&)` 호출
- `CHealthSystem`의 실제 등록·생성

따라서 `CoreSystems.cpp`의 `DeferDestroy` 코드는 사용 가능한 예시 구현이지, 현재 게임 프레임에서
실제로 Flush까지 이어진다는 증거가 아니다.

면접에서의 정확한 표현은 다음과 같다.

> 순회 중 구조 변경을 지연하기 위한 thread-safe CommandBuffer 골격을 구현했습니다. 다만 현재
> 프로덕션 orchestration에서 Flush 배선은 확인되지 않아, 완결된 안전장치라고 주장하지 않고
> 남은 통합 과제로 관리하고 있습니다.

---

## 9. Checkpoint는 왜 sparse/dense 순서까지 저장하는가

근거: `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`

결정적 replay나 Chrono식 복원에서 “Component 값만 같음”으로는 부족할 수 있다. dense 순서와
free-list 상태가 달라지면 이후 EntityID 재사용 순서와 System 순회 순서가 달라질 수 있기 때문이다.

그래서 저장소는 raw sparse/dense/data를, EntityManager는 slot generation/freeHead/aliveCount를
복원할 수 있게 노출한다.

현재 keyframe version은 `5`이며 로드 시 다음도 검증한다.

- null slot 규칙
- freeHead 범위
- free-list cycle 또는 중복 방문
- free 슬롯 generation이 dead를 뜻하는 짝수인지
- live 슬롯 generation이 홀수인지
- 실제 live 개수와 aliveCount가 같은지

즉 손상된 allocator 상태를 그대로 받아들이지 않고 fail-closed한다.

---

## 10. 실제 프로젝트 검증 근거

### 10.1 투사체 generation 재사용 계약 — S018

근거: `.md/build/2026-07-13_S018_EZREAL_PROJECTILE_AUTHORITY_REPORT.md`

이즈리얼 기본 공격·스킬 투사체와 포탑 투사체가 source handle을 저장하고, targeted projectile은
target handle도 저장하도록 했다.

검증은 단순히 “다른 Entity를 만들었다”가 아니다.

```text
기존 target 삭제
-> replacement가 같은 EntityID 슬롯을 실제로 재사용
-> replacement handle은 이전 handle과 다름
-> 오래된 handle은 새 target으로 resolve되지 않음
-> 이전 NetEntityId binding도 새 대상에 남지 않음
```

기존 보고서에서 다음이 PASS다.

- GameRoom projectile integration
- skill/structure target generation 재사용
- serializer delayed-unbind
- Server projectile authority contract
- Shared dependency boundary

중요한 한계도 함께 말해야 한다. Client packet delivery를 포함한 다중 클라이언트 렌더 smoke는 그
세션에서 실행하지 않았다. 따라서 이 근거는 **서버 권위·수명 계약 검증**이지 전체 화면 경로의
end-to-end 증명은 아니다.

### 10.2 5v5 장기 lifecycle — S024

근거: `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md`

Release x64, seed 42에서 실제 `CGameRoom::Tick`을 run마다 54,000회, 두 run 총 108,000회 호출했다.

- simulation time: run당 1,800초
- deaths/respawns: 각 run 20/20
- entity initial/peak/final: 53/130/97
- zero-component entity: 0
- replay hash, raw world hash, final-state SHA-256: 두 run 일치
- 54,000 tick A/B 최종 gate: PASS/PASS

이 수치는 ECS 단독 microbenchmark가 아니다. “Component 접근이 몇 ns 빨라졌다”는 증거로 쓰면
안 된다. 대신 **실제 5v5 GameRoom에서 생성·사망·부활·복원 상태가 장시간 누수 없이 닫혔다**는
통합 lifecycle 근거로 사용한다.

---

## 11. 무엇을 이력서에 쓸 수 있고, 무엇은 아직 못 쓰는가

### 쓸 수 있는 주장

- sparse/dense/data 3배열 ComponentStore와 O(1) 조회·swap-remove 구현
- `uint64_t`에 32-bit EntityID와 32-bit generation을 패킹한 handle 구현
- odd/even generation과 free-list로 슬롯 생존·재사용 관리
- 같은 EntityID 슬롯 재사용 뒤 stale projectile source/target handle 무효화 검증
- 54,000 tick × 2의 5v5 장기 run에서 lifecycle·결정성 gate 통과
- local lifetime identity와 network identity 분리

### 조건을 붙여야 하는 주장

- “ECS가 cache-friendly하다”
  - `data`가 연속이라는 구조적 근거는 있음
  - OOP 대비 cache miss 또는 속도 개선을 별도 benchmark한 수치는 아직 제시하지 않음
- “CommandBuffer로 순회 안전성을 보장했다”
  - 자료구조와 Flush 구현은 있음
  - 프로덕션 Flush 배선은 확인되지 않아 현재는 보장 완료라고 말할 수 없음
- “Entity 참조는 모두 안전하다”
  - handle 경로는 안전성 계약이 있음
  - legacy EntityID 경로가 남아 있어 수명 중요 경로를 계속 구분해야 함

### 하면 안 되는 주장

- EntityHandle은 절대 충돌하지 않는다
- 모든 ECS 삭제가 자동으로 CommandBuffer를 거친다
- 108,000 tick이 ECS 단독 성능 benchmark다
- EntityHandle을 네트워크 ID로 그대로 보낸다

---

## 12. 이력서 문구

### 12.1 한 줄 압축형

> sparse-set ECS와 32-bit index·32-bit generation을 패킹한 `EntityHandle`을 구현해, 동일 EntityID
> 슬롯 재사용 뒤 stale 투사체 source/target 참조가 새 엔티티로 해석되지 않도록 차단했습니다.

### 12.2 수치 포함형

> C++ sparse/dense/data ComponentStore와 generation 기반 EntityHandle을 구현하고, 실제 GameRoom
> 투사체 probe에서 동일 EntityID·새 generation 재사용 시 이전 handle 무효화를 검증했습니다.
> 또한 Release 5v5 봇 시뮬레이션 54,000 tick × 2에서 entity 53→peak 130→final 97,
> 사망/부활 20/20, zero-component entity 0과 동일 final-state hash를 확인했습니다.

### 12.3 트레이드오프까지 포함한 형

> 연속 Component 순회를 위한 sparse-set ECS와 O(1) free-list·generation handle을 설계했습니다.
> 같은 슬롯이 재사용돼도 오래된 projectile 참조가 새 대상에게 연결되지 않는 계약을 통합 probe로
> 검증했으며, legacy EntityID 경로와 미배선 CommandBuffer는 완료로 포장하지 않고 수명 중요 경로의
> handle 전환 및 구조 변경 flush 통합 과제로 분리했습니다.

---

## 13. 면접 답변

### 13.1 30초 답변

> Winters ECS는 Component 타입마다 sparse, dense, data 세 배열을 둡니다. sparse로 Entity를 O(1)에
> 찾고 data를 연속 순회하며, 삭제는 swap-remove합니다. 단순 EntityID는 슬롯 재사용 시 오래된
> 참조가 새 엔티티를 가리킬 수 있어서, 32-bit ID와 32-bit generation을 묶은 EntityHandle을
> 추가했습니다. 실제 투사체 probe에서 같은 ID 슬롯을 재사용해도 이전 source와 target handle이
> 무효화되는 것을 검증했습니다.

### 13.2 1분 답변

> ECS를 사용한 이유는 대량의 동일 Component를 연속 메모리에서 처리하기 위해서입니다. Winters의
> ComponentStore는 sparse가 Entity에서 dense 위치를 찾고, dense와 data가 Entity 목록과 실제 값을
> 나란히 보관합니다. 조회와 swap-remove는 O(1)이지만 삭제 순서가 바뀌고, ForEach는 첫 Component가
> driver라 호출 순서가 성능에 영향을 주는 비용이 있습니다.
>
> 수명 문제는 generation handle로 막았습니다. Entity 7 generation 1이 삭제되면 2가 되고, 같은
> 슬롯이 재사용되면 generation 3이 됩니다. 이전 `(7,1)` 핸들은 현재 슬롯과 generation이 달라
> resolve되지 않습니다. 이 계약을 Ezreal·포탑 projectile 통합 probe에서 동일 슬롯 재사용으로
> 검증했습니다. 다만 CommandBuffer는 구현돼 있어도 프로덕션 Flush 연결은 현재 확인되지 않아,
> 순회 중 구조 변경 안전성이 완결됐다고는 주장하지 않습니다.

### 13.3 압박 질문: “그냥 shared_ptr 쓰면 안 되나요?”

> 가능하지만 목적과 비용이 다릅니다. ECS hot loop는 연속 배열과 작은 값 타입 index가 유리하고,
> 모든 Entity 참조를 heap object와 shared ownership으로 만들면 수명 정책이 흐려지고 atomic refcount
> 비용과 포인터 간접 참조가 생깁니다. Winters는 World가 수명을 소유하고 외부 참조는
> index+generation으로 유효성을 검사하는 방식을 택했습니다.

### 13.4 압박 질문: “그럼 ECS로 얼마나 빨라졌나요?”

> 연속 data 배열과 O(1) sparse lookup이라는 구조적 이점은 확인할 수 있지만, 현재 자료에는 OOP
> baseline과 cache miss를 비교한 독립 benchmark가 없습니다. 그래서 속도 향상 퍼센트를 만들지 않고,
> 실제로 검증한 동일 슬롯 stale-handle 차단과 108,000 tick lifecycle 안정성을 수치로 제시합니다.

### 13.5 압박 질문: “CommandBuffer까지 완성됐나요?”

> 메커니즘은 구현됐습니다. 예약 벡터를 mutex로 보호하고 Flush에서 로컬로 swap한 뒤 create,
> command, destroy 순서로 처리합니다. 하지만 현재 프로덕션 코드에서 Flush 호출과 HealthSystem
> 등록은 찾지 못했습니다. 따라서 완성됐다고 말하지 않고, scheduler phase 종료 지점 배선과
> 구조 변경 contract test가 남은 과제라고 답하겠습니다.

---

## 14. 내가 정말 이해했는지 확인하는 질문

다음 질문은 문장을 외우지 말고 그림을 그리듯 답한다.

1. `sparse[7] = 1`은 무슨 뜻인가?
2. `[2, 7, 10]`에서 7을 swap-remove하면 dense와 sparse가 어떻게 바뀌는가?
3. 왜 `(7,1)`과 `(7,3)`은 같은 Entity가 아닌가?
4. generation의 홀수와 짝수는 각각 무엇을 뜻하는가?
5. `EntityID`, `EntityHandle`, `NetEntityId`의 역할은 어떻게 다른가?
6. `ForEach<A,B>`와 `ForEach<B,A>`의 비용이 왜 달라질 수 있는가?
7. 54,000 tick × 2는 무엇을 증명하고, 무엇을 증명하지 못하는가?
8. 현재 CommandBuffer에 대해 어디까지 말할 수 있는가?

### 합격 기준

- 위 8개를 코드 용어 없이 먼저 설명할 수 있다.
- 이어서 `ComponentStore.h`, `Entity.h`, S018/S024 숫자로 근거를 붙일 수 있다.
- “완료”, “부분 완료”, “미검증”을 섞지 않는다.

---

## 15. 증거 지도

| 주장 | 코드·문서 근거 |
|---|---|
| EntityID/generation 타입과 64-bit 패킹 | `Engine/Public/ECS/Entity.h:10-49` |
| free-list와 generation 전환 | `Engine/Public/ECS/Entity.h:76-124`, `212-241` |
| stale handle 판정 | `Engine/Public/ECS/Entity.h:152-168` |
| sparse/dense/data와 swap-remove | `Engine/Public/ECS/ComponentStore.h:14-37`, `56-78` |
| 첫 Component가 ForEach driver | `Engine/Public/ECS/World.h:135-176` |
| World 전체 Component 제거·수명 종료 | `Engine/Private/ECS/World.cpp:24-65` |
| CommandBuffer 수집과 Flush 순서 | `Engine/Private/ECS/CommandBuffer.cpp:5-72` |
| 프로덕션 Flush 호출 미발견 | 2026-07-19 `Engine/Client/Server/Shared` 코드 검색 결과 |
| EntityHandle과 NetEntityId 분리 | `Shared/GameSim/Replication/EntityIdMap.h` |
| keyframe allocator 무결성 검사, v5 | `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp:74-124`, `419-443` |
| projectile 동일 슬롯 generation 재사용 | `.md/build/2026-07-13_S018_EZREAL_PROJECTILE_AUTHORITY_REPORT.md` |
| 54,000 tick × 2 lifecycle·결정성 | `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md` |

---

## 마지막 한 문장

> ECS의 본질은 Entity를 숫자로 바꾸는 것이 아니라, **같이 처리할 데이터를 연속으로 모으고,
> 빠른 슬롯 재사용 때문에 생기는 수명 오류를 generation 계약으로 막는 것**이다.
