# CONQUEST 05 — 객체 수명·소유권·메모리 관리

> 목표: “스마트 포인터를 썼습니다”에서 멈추지 않고, Winters에서 누가 객체를 만들고 누가 파괴하며,
> 비동기 작업과 GPU가 남아 있을 때 왜 즉시 파괴하면 안 되는지를 코드와 수치로 설명한다.
>
> 상태: `LEARNING` — 현재 코드·기존 검증 수치·면접 답변 작성 완료, 본인 말하기 확인 전
>
> 기준일: 2026-07-19

---

## 0. 이번 단원의 결론부터

메모리 관리의 본질은 `new`와 `delete`의 문법이 아니다.

```text
1. 누가 소유하는가?
2. 누가 잠깐 바라보기만 하는가?
3. 언제 파괴해도 되는가?
4. 어느 thread에서 파괴해야 하는가?
5. 반복 할당을 피할 만큼 실제로 자주 쓰는가?
```

Winters는 상황에 따라 다음 도구를 나눠 쓴다.

| 도구 | 뜻 | Winters 예시 |
|---|---|---|
| 값 객체 | 스코프나 부모 객체가 직접 소유 | `CResourceCache m_ResourceCache` |
| `unique_ptr` | 소유자 한 명 | Engine manager, 현재 Scene, renderer |
| `shared_ptr` | 마지막 사용자가 정해지지 않은 공유 소유 | Model cache, IOCP Session |
| raw pointer | 파괴 권한 없는 관찰자 | `Get_CurrentScene()`, cached Texture 반환 |
| generation handle | 주소 대신 index+generation을 검증 | Entity, RHI resource |
| pool/free-list | 이미 만든 슬롯·객체 재사용 | Entity slot, minion renderer |

핵심은 스마트 포인터 종류를 많이 쓰는 것이 아니라, **수명에 맞는 도구를 선택하고 종료 순서를
코드로 고정하는 것**이다.

---

## 1. 수명과 소유권을 아주 쉽게 이해하기

### 1.1 소유자는 “마지막에 불을 끄는 사람”이다

카페를 생각해 보자.

- 건물주: 카페 공간의 수명을 결정하는 owner
- 직원: 영업 중 카페를 사용하는 observer
- 손님: 더 짧게 사용하는 observer

직원이 퇴근하기 전에 건물주가 카페를 철거하면 문제가 생긴다. 반대로 아무도 건물을 철거하지 않으면
계속 비용이 든다.

C++에서도 똑같다.

```text
Owner가 먼저 죽음    -> observer는 dangling pointer
Owner가 아무도 없음  -> memory/resource leak
Owner가 둘 다 delete -> double free
```

### 1.2 수명은 메모리만의 문제가 아니다

게임 엔진의 resource는 다음처럼 다양하다.

- CPU heap memory
- GPU texture와 buffer
- socket과 pending IO
- thread와 fiber
- file/WinHTTP handle
- mutex lock
- profiler Push/Pop 같은 짝 호출

RAII는 이 자원의 반납을 객체 소멸자에 묶는다.

```text
객체 생성 -> resource 획득
객체 파괴 -> resource 반납
```

그래서 중간에 `return`해도 지역 `unique_ptr`, `vector`, lock guard가 자동 정리된다.

### 1.3 stack과 heap의 차이

- stack 객체: 현재 scope가 owner다. scope가 끝나면 자동으로 역순 파괴된다.
- heap 객체: 수명을 scope 밖으로 늘릴 수 있지만 owner를 따로 정해야 한다.
- `unique_ptr`: heap 객체의 단독 owner를 타입으로 표현한다.
- `shared_ptr`: 여러 owner가 reference count를 공유한다.

“heap은 나쁘다”가 결론이 아니다. 핫 루프의 반복 할당과 불명확한 owner가 문제다.

---

## 2. unique_ptr, shared_ptr, raw pointer를 구별하는 법

### 2.1 unique_ptr: 열쇠가 하나뿐인 집

`unique_ptr<T>`는 한 시점에 owner가 한 명이다. 복사는 안 되고 `std::move`로 소유권을 넘긴다.

```cpp
std::unique_ptr<IScene> next = CreateScene();
manager.Change_Scene(id, std::move(next));
```

이동 후 `next`는 비고, Manager가 새 owner가 된다. owner가 하나라 “누가 delete하나?”가 명확하다.

### 2.2 shared_ptr: 공동명의 집

`shared_ptr<T>`를 복사하면 control block의 strong count가 증가한다. 마지막 `shared_ptr`가 사라질 때
객체가 파괴된다.

장점은 여러 시스템이 독립적인 수명으로 같은 객체를 보관할 수 있다는 것이다. 비용도 있다.

- control block이 필요하다.
- 복사·파괴 시 reference count 연산이 필요하다.
- 서로 shared_ptr로 물고 있으면 cycle leak이 생길 수 있다.
- reference count가 thread-safe여도 객체 내부 접근까지 thread-safe인 것은 아니다.

그래서 기본은 `unique_ptr`, 실제 공유 수명이 필요할 때만 `shared_ptr`가 맞다.

### 2.3 raw pointer: 소유하지 않는 주소 메모

raw pointer가 항상 나쁜 것은 아니다. 파괴 권한이 없는 observer라는 계약이면 가볍고 유용하다.

문제는 타입만 보고 owner와 observer를 구분할 수 없다는 것이다.

```cpp
IScene* p = sceneManager.Get_CurrentScene();
```

이 포인터는 SceneManager가 current Scene을 교체하기 전까지만 유효하다. 저장해 두고 다음 Scene에서
사용하면 dangling이 된다.

### 2.4 handle: 주소 대신 “번호+발급 회차”를 보관

Entity와 RHI resource는 raw address를 오래 보관하지 않고 generation handle을 사용한다.
슬롯이 재사용돼도 generation이 다르면 조회가 실패하므로 stale reference를 값 수준에서 검출한다.

`unique_ptr/shared_ptr`가 **누가 수명을 소유하는가**를 표현한다면, generation handle은
**이미 죽었을 수도 있는 대상을 안전하게 조회하는 방법**이다.

---

## 3. Winters의 실제 소유권 트리

현재 Client/Engine의 큰 소유 관계를 단순화하면 다음과 같다.

```text
CEngineApp
├─ unique_ptr<IRHIDevice>
├─ CResourceCache                 값 멤버
├─ unique_ptr<shared shader/pipeline들>
├─ CImGuiLayer / Window           값 멤버
└─ non-owning IWintersApp*

CGameInstance
├─ unique_ptr<TimerManager>
├─ unique_ptr<SceneManager>
│  └─ unique_ptr<current IScene>
├─ unique_ptr<SoundManager>
├─ unique_ptr<UIManager>
├─ unique_ptr<Profiler>
├─ unique_ptr<JobSystem>
└─ unique_ptr<FxAssetRegistry>

current Scene
├─ CWorld                         Entity/Component owner
├─ unordered_map<EntityID, unique_ptr<ModelRenderer>>
└─ 각 gameplay/presentation subsystem
```

근거:

- `Engine/Public/Framework/CEngineApp.h:56-84`
- `Engine/Include/GameInstance.h:172-180`
- `Engine/Public/Scene/Scene_Manager.h:20-27`

이 트리에서 raw getter는 대부분 owner가 아니라 **관찰 창구**다.

---

## 4. 종료 순서가 곧 수명 설계다

### 4.1 왜 “소멸자가 알아서 하겠지”로는 부족한가

C++ 멤버는 선언 역순으로 자동 파괴된다. 하지만 worker가 manager를 사용 중이거나 GPU resource가
Device를 필요로 한다면, 단순 역순만 믿지 말고 종료 protocol을 명시해야 한다.

### 4.2 CEngineApp 종료 순서

근거: `Engine/Private/Framework/CEngineApp.cpp:588-624`

현재 `Shutdown()`은 중복 호출을 `m_bShutdown`으로 막고 다음 순서로 진행한다.

```text
1. Product App::OnShutdown()
2. UI_Shutdown()
3. ResourceCache::Clear()
4. shared shader/pipeline release
5. ImGui shutdown
6. CGameInstance::Shutdown_Engine()
7. RHI Device reset
8. Window destroy
```

핵심은 GPU resource를 가진 Scene/Manager/Cache가 Device보다 먼저 정리된다는 것이다.

`ResourceCache::Clear()` 후에도 외부 `shared_ptr<CModel>`이 남아 있을 수 있다. 그 객체는 마지막
shared owner가 사라질 때까지 생존한다. 그래서 current Scene과 GameInstance를 Device보다 먼저
내리는 전체 종료 순서가 중요하다.

다만 현재는 `CGameApp::OnShutdown()`의 null Scene 전환이 거부되므로 current Scene이 먼저 닫히지 않고,
`ResourceCache::Clear()` 뒤 `CGameInstance::Shutdown_Engine()`에서야 파괴된다. 이 사이에는 다음 frame이
없지만, Scene의 raw Texture observer는 cache clear 순간 무효가 된다. 안전한 종착점은
**current Scene OnExit/파괴 → cache clear → Device 파괴** 순서를 API로 확정하는 것이다.

현재 legacy resource bootstrap은 DX11 runtime 분기 안에 묶여 있다. DX12 전체 제품 경로가 같은
수명 protocol을 완전히 사용하는 상태라고 넓혀 말하면 안 된다.

### 4.3 CGameInstance는 worker부터 멈춘다

근거: `Engine/Private/GameInstance.cpp:23-29`, `150-168`

```text
JobSystem::Shutdown -> worker wake/join
Sound stop
UI shutdown
Profiler/FX/Scene/UI/Sound/Timer reset
JobSystem reset
```

worker가 Manager를 사용할 가능성이 있으므로 worker join이 manager 파괴보다 먼저다.
`std::thread`를 join/detach하지 않고 파괴하면 `std::terminate`이기도 하다.

### 4.4 불완전 타입과 out-of-line 소멸자

`GameInstance.h`는 Manager들을 전방 선언하고 `unique_ptr`로 보관한다. `unique_ptr`의 deleter는 실제
delete 지점에서 완전한 타입을 알아야 한다.

그래서 `~CGameInstance()`를 header에 `= default`로 쓰지 않고, 모든 Manager 정의를 include한
`GameInstance.cpp`에 둔다. 코드 13~20행에 그 이유와 실패했던 `default_delete<T>` static_assert까지
주석으로 남아 있다.

이것은 단순 컴파일 요령이 아니라 header dependency를 줄이면서 owner를 유지하는 pimpl과 같은 원리다.

---

## 5. Scene 수명: 교체 순간 현재 객체가 바로 죽는다

근거:

- `Engine/Public/Scene/Scene_Manager.h`
- `Engine/Private/Scene/Scene_Manager.cpp`
- `Client/Private/Scene/Scene_Loading.cpp:43-48`

현재 `CScene_Manager`는 `unique_ptr<IScene> m_pCurrentScene` 하나를 소유한다.

전환 순서는 다음과 같다.

```text
old Scene::OnExit
-> Clear_Resources(old id)
-> old unique_ptr reset, 즉시 소멸
-> new unique_ptr move
-> new Scene::OnEnter
```

### 5.1 self-destruction 문제

Scene의 `OnUpdate()` 안에서 `Change_Scene()`을 호출하면, 호출 중인 `this` 자체가 reset되어 파괴된다.
그 뒤 멤버에 접근하면 use-after-free다.

현재 `Scene_Loading`은 다음 규율로 버틴다.

- 전환 직전 `m_bTransitioned = true`
- `Change_Scene()` 호출
- “이 지점 이후 this 파괴 가능” 주석
- 호출 뒤 멤버 접근 없이 함수 종료

동작은 가능하지만 type system이 강제하는 해결은 아니다. 더 안전한 종착점은 전환 요청만 queue에 넣고
프레임 끝의 안전한 지점에서 current Scene을 교체하는 것이다.

### 5.2 현재 발견된 종료 계약 불일치

`CGameApp::OnShutdown()`은 null Scene으로 전환해 current를 비우려 하지만, 현재 `Change_Scene()`은
null을 `E_INVALIDARG`로 거부한다. 결국 actual cleanup은 이후 `CGameInstance::Shutdown_Engine()`이
SceneManager를 파괴하며 소멸자에서 `OnExit()`를 호출하는 데 의존한다.

즉 종료는 되지만, Product의 명시적 cleanup 요청과 Engine API 계약이 어긋나 있다. 완료된 설계로
포장하면 안 되는 현재 부채다.

### 5.3 Scene별 resource unload는 아직 없다

`CGameInstance::Clear_Resources(sceneID)`는 현재 본문이 비어 있다. ResourceCache의 model/texture는
Scene 전환마다 내려가지 않고 App 종료 시 `Clear()`된다.

장점은 재진입 시 cache hit가 쉽다는 것이고, 단점은 여러 Scene에서 서로 다른 resource를 계속 읽으면
cache가 단조 증가할 수 있다는 것이다. Scene-scope cache와 persistent cache의 정책 분리가 남아 있다.

---

## 6. ResourceCache: resource 성격에 따라 owner가 다르다

근거:

- `Engine/Public/Resource/ResourceCache.h:18-43`
- `Engine/Private/Resource/ResourceCache.cpp:14-80`

### 6.1 Texture는 cache 단독 소유

```cpp
unordered_map<wstring, unique_ptr<CTexture>> m_mapTextures;
```

호출자에게는 `CTexture*` raw observer를 반환한다. 같은 정규화 경로를 다시 요청하면 같은 pointer를
돌려준다.

계약은 명확하다.

```text
Cache가 살아 있는 동안 -> Texture* observer 유효
Cache::Clear 이후       -> 저장해 둔 Texture*는 전부 무효
```

raw pointer 자체는 이 계약을 강제하지 못한다. 호출자가 cache보다 오래 보관하지 않아야 한다.

### 6.2 Model은 cache와 renderer가 공유 소유

```cpp
unordered_map<string, shared_ptr<CModel>> m_mapModels;
```

Model은 renderer와 cache가 동시에 들 수 있어 `shared_ptr`를 반환한다. Cache가 map을 clear해도 renderer가
가지고 있으면 Model은 계속 살아 있다.

현재 `CModel::Create()`가 `unique_ptr`를 반환한 뒤 cache가 `release()`하여 새 shared_ptr로 넘긴다.
동작하지만 `shared_ptr(std::move(unique_ptr))` 변환 생성자를 쓰면 custom deleter까지 보존하는 의도가
더 명확할 수 있다.

### 6.3 cache key 정규화도 메모리 정책이다

Texture와 Model 경로는 slash와 case를 정규화한다. 그렇지 않으면 다음 두 문자열이 다른 key가 되어
동일 resource를 중복 로드할 수 있다.

```text
Texture/Champion.dds
texture\champion.dds
```

중복 로드를 막는 것은 속도뿐 아니라 GPU/CPU memory 중복 상주를 막는 일이다.

### 6.4 현재 lock 범위의 비용

`LoadTexture`와 `LoadModel`은 mutex를 잡은 상태로 실제 file/resource load까지 수행한다. 중복 생성 race는
간단히 막지만, 한 thread의 긴 load 동안 다른 cache 요청도 막힌다.

현재는 correctness를 우선한 단순한 정책이다. 실제 동시 load contention이 측정되면 per-key state 또는
두 단계 lookup/commit으로 좁힐 수 있다. 아직 이 lock 비용의 독립 측정 수치는 없다.

---

## 7. GPU resource: pointer 소유와 thread 소유가 함께 필요하다

근거: `Engine/Public/RHI/CRHIResourceTable.h`

`CRHIResourceTable`은 slot 안의 raw `TResource*`를 직접 delete하는 owner다. 외부에는 index와 generation을
담은 strong-typed handle을 준다.

```text
Insert -> slot owner가 resource 보관
Lookup -> handle generation이 같을 때만 observer 반환
Erase  -> resource delete, slot을 free-list에 반환
Clear  -> 모든 slot resource delete
```

### 7.1 lock 대신 render-thread owner 계약

ResourceTable은 mutex를 사용하지 않는다. 생성 시 현재 thread id를 기록하고 Debug에서 모든 접근마다
`AssertRenderThread()`를 검사한다.

이 선택의 의미는 다음과 같다.

- 장점: 매 Lookup마다 lock/atomic 비용이 없다.
- 비용: 생성·조회·파괴를 반드시 render owner thread에서 해야 한다.
- 위반 시: Debug assert로 즉시 드러나고, Release에서는 호출자가 계약을 지켜야 한다.

즉 memory ownership만 맞아도 thread ownership이 틀리면 안전하지 않다.

---

## 8. 로딩 사고에서 배운 thread ownership

근거: `Client/Private/Scene/Loader.cpp`

과거에는 worker job이 resource preload까지 수행해 `CRHIResourceTable`의 render-thread assert를 건드린
경로가 있었다. 현재 InGame loader는 일을 두 종류로 나눈다.

```text
Worker
  -> 약 42 MB map WMesh 읽기
  -> CMapSurfaceSampler CPU 데이터 구성

Main/render owner
  -> Model/Texture/FX/MinionVisual LoadStep
  -> RHI resource 생성·등록
```

이 설계의 본질은 “GPU 작업은 무조건 main thread”가 아니다. CPU-only 준비는 worker로 보내고,
RHI table과 immediate-context 계약을 건드리는 finalization만 owner thread에 남긴 것이다.

### 8.1 Loader 자신은 언제 파괴해도 되는가

worker lambda는 raw `CLoader*`를 capture한다. 그대로 Loader를 파괴하면 use-after-free다.

그래서 `~CLoader()`는 다음 protocol을 지킨다.

```text
cancel flag store
-> JobCounter가 미완료면 WaitForCounter
-> worker가 더는 this를 사용하지 않을 때 소멸 완료
```

JobSystem이 없을 때는 10 ms sleep polling을 사용한다. 안전성 fallback은 있지만 세련된 wait primitive는
아니라는 부채도 함께 인정해야 한다.

---

## 9. 비동기 객체는 “연결 종료”만으로 파괴할 수 없다

### 9.1 IOCP Session

근거:

- `Server/Public/Network/Session.h:16-82`
- `Server/Private/Network/Session.cpp:51-216`
- `Server/Private/Network/Session_Manager.cpp:47-151`

Socket을 닫아도 kernel이 `OVERLAPPED`와 buffer를 참조하는 pending IO가 남아 있을 수 있다.

`CSession`은 다음으로 수명을 관리한다.

- `shared_ptr<CSession>`으로 handler와 Manager가 공유 소유
- IO post 직전에 `pendingIoCount +1`
- completion에서 `-1`
- disconnect 시 `closing = true`
- `closing && pendingIoCount == 0`일 때 closing list에서 제거 가능

Manager는 active map에서 뺀 Session을 바로 delete하지 않고 `m_closingSessions`에 옮긴 뒤 reap한다.

또 send queue를 무한히 키우지 않도록 다음 상한이 있다.

- 최대 `256 packets`
- 최대 `8 MiB`

이것은 느린 client 하나가 server memory를 무한히 잡아먹지 못하게 하는 bounded-memory 정책이다.

### 9.2 HTTP future

근거: `Client/Private/Network/Backend/CHttpClient.cpp:100-168`

과거 `std::async(std::launch::async, ...)`의 반환 future를 버렸을 때 임시 future 소멸자가 완료까지
기다려 호출이 사실상 동기화됐다.

현재는 `m_PendingRequests`가 future를 소유하고, `~CHttpClient()`가 모든 future를 wait한다. worker lambda가
`this`의 callback queue를 사용하는 동안 객체가 먼저 죽지 않는다.

다만 WinHTTP의 세 raw `HINTERNET` handle은 아직 실패 분기마다 수동으로 닫는다. RAII custom deleter로
묶으면 예외나 새 return 경로에서도 더 안전해진다는 남은 개선점이 있다.

---

## 10. 반복 할당을 줄이는 실제 구조

### 10.1 ECS slot free-list

앞 단원에서 본 것처럼 삭제된 Entity slot을 intrusive free-list로 연결해 O(1)에 재사용한다.
새 Entity마다 별도 node를 할당하지 않는다.

### 10.2 Minion ModelRenderer pool

근거: `Client/Private/Manager/Minion_Manager.cpp`

네트워크 미니언 visual은 사라질 때 renderer를 delete하지 않고 team/type별 pool로 돌려보낸다.

현재 warm target은 team마다 다음과 같다.

```text
Melee 9 + Ranged 9 + Siege 3 + Super 3 + Tibbers 1 = 25
Blue/Red 두 team = 최대 warm target 50 renderers
```

새 visual bind는 프레임당 최대 `3`개를 처리하고, 다음 counter를 남긴다.

- `MinionVisual::PoolHit`
- `MinionVisual::ColdCreate`
- `MinionVisual::Queue`
- `MinionVisual::Created/Skipped/Failed`

중요한 현재 판정은 다음과 같다.

- pool/prewarm/프레임 budget 코드: 구현됨
- 실제 first-wave capture로 `ColdCreate=0`과 frame 개선 입증: 결과 문서 없음

따라서 “pool로 히치를 제거했다”고 이력서에 쓰면 안 된다. 현재는 “pool과 계측 기준을 구현했다”까지다.

### 10.3 FX ParticlePool

`CParticlePool`과 `CFxParticlePool`은 position, velocity, color 등을 column별 vector로 미리 resize하고,
active prefix와 swap-back removal로 재사용한다.

그러나 2026-07-19 검색에서는 두 타입의 production 생성·호출부를 찾지 못했다. 즉 구현 골격은 있지만
실제 FX runtime에 연결됐다는 증거가 없다. resume 성과로 쓰기 전에 wiring과 capture가 필요하다.

### 10.4 범용 allocator는 아직 없다

현재 repo에는 production general-purpose frame arena, `std::pmr` memory resource, 범용 object allocator가
확인되지 않는다. specialized reuse는 있지만 “자체 메모리 allocator를 구축했다”고 말하면 과장이다.

---

## 11. 메모리를 덜 쓰는 구조적 최적화

### 11.1 512 × 512 NavGrid bit packing

근거: `Engine/Public/Manager/Navigation/NavGrid.h:11-23`

셀 수는 다음과 같다.

```text
512 × 512 = 262,144 cells
```

셀당 `uint8_t` 1 byte라면 262,144 bytes = 256 KiB가 필요하다. Winters는 walkable 여부를 1 bit로
저장하므로 다음만 필요하다.

```text
262,144 bits / 8 = 32,768 bytes = 32 KiB
```

정확히 `8배` 작은 raw payload다. 메모리 절약과 함께 더 많은 grid 데이터가 cache에 들어간다.

### 11.2 Pathfinder scratch 재사용

근거: `Engine/Private/Manager/Navigation/Pathfinder.cpp:461-481`

A*는 262,144칸에 대해 다음 thread-local 배열을 한 번 만들고 재사용한다.

```text
gScore     f32    4 bytes
parent     int32  4 bytes
closed     uint8  1 byte
generation uint32 4 bytes
합계              13 bytes/cell
```

raw element payload는 다음과 같다.

```text
262,144 × 13 = 3,407,872 bytes = 약 3.25 MiB / 사용 thread
```

장점은 경로 탐색마다 수 MiB를 다시 할당하지 않는다는 것이다. generation stamp를 올리고 실제로 방문한
cell만 초기화해 매 탐색 전체 `memset`도 피한다.

비용도 있다. `thread_local`이므로 pathfinding을 사용하는 thread 수만큼 약 3.25 MiB payload가 생긴다.
Job worker 전부가 이 경로를 호출하면 memory가 worker 수에 비례한다. time과 memory의 교환이다.

---

## 12. 실제 장기 memory 수치 — S024

근거: `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md`

Release x64, seed 42, 5v5 봇 GameRoom을 run마다 54,000 tick씩 두 번 실행했다.

| 항목 | Run 1 | Run 2 |
|---|---:|---:|
| simulation time | 1,800 sec | 1,800 sec |
| prepared private | 43.359 MiB | 43.949 MiB |
| peak private | 46.262 MiB | 46.543 MiB |
| prepared→peak growth | 2.902 MiB | 2.594 MiB |
| peak RSS | 53.293 MiB | 53.215 MiB |
| post-stop private | 27.750 MiB | 27.879 MiB |
| steady handle delta | 9 | 9 |
| entity initial/peak/final | 53/130/97 | 53/130/97 |
| death/respawn | 20/20 | 20/20 |

두 run의 replay/world/final-state hash도 일치했다.

### 이 수치가 증명하는 것

- 해당 accelerated headless GameRoom scope에서 memory와 handle이 시간에 비례해 무한 증가하지 않았다.
- minion/projectile/death/respawn/replay lifecycle이 54,000 tick 동안 닫혔다.
- 같은 seed 두 run에서 memory와 final state가 유사하게 재현됐다.

### 이 수치가 증명하지 않는 것

- Client GPU resource leak 0
- TCP/UDP/IOCP fanout 포함 server memory 안정성
- 30분 wall-clock real-time client/server match
- 모든 code path의 leak 0

보고서 자체가 Client rendering, socket/IOCP, JobSystem/Fiber를 제외한다고 명시한다.

---

## 13. Debug leak 도구는 증거인가

`Client/Private/main.cpp:124-126`은 Debug에서 CRT leak check flag를 켠다. `Engine_Defines.h`는 debug `new`에
file/line을 붙인다.

이것은 **누수 진단 장치가 켜져 있다는 증거**다. 하지만 현재 학습 자료에는 대표 Client run 종료 후
CRT leak dump가 0이었다는 독립 artifact가 없다.

따라서 다음처럼 구분한다.

- 가능: “Debug CRT leak tracking을 연결했습니다.”
- 불가: “Client memory leak 0을 검증했습니다.”

또 `#define new DBG_NEW`는 placement new를 쓰는 Tracy/third-party header를 깨뜨릴 수 있어 해당 include
주변에서 push/undef/pop으로 격리한다. 진단 기능도 공짜는 아니다.

---

## 14. 현재 완료·부분 완료·미완료 판정

### 완료 또는 실제 근거가 있는 것

- Engine root와 Manager의 `unique_ptr` owner graph
- worker join 및 resource-before-device 명시적 종료 순서
- Scene current 단일 소유와 즉시 파괴 순서
- Texture unique/raw, Model shared의 이원 cache 수명
- Entity/RHI generation handle
- Loader CPU worker와 RHI main-owner finalization 분리
- IOCP pending IO 기반 deferred destruction
- 54,000 tick × 2 GameRoom memory boundedness
- NavGrid 256 KiB → 32 KiB bit packing
- Pathfinder 약 3.25 MiB/thread scratch 재사용

### 부분 완료

- Minion renderer pool: 구조와 counter는 있음, first-wave 성능 capture 없음
- Debug CRT leak tracking: 장치는 있음, zero-leak artifact 없음
- Scene resource lifetime: App 종료 순서는 있음, Scene별 cache unload 없음
- 종료 세부 순서: Device보다 먼저 내리지만 current Scene보다 cache가 먼저 clear되는 계약 불일치가 있음
- CommandBuffer: 구현은 있음, production Flush wiring 없음

### 미완료 또는 주장 금지

- 범용 frame allocator/pmr allocator 구현
- FX ParticlePool production wiring
- 모든 raw observer의 수명 자동 검증
- Scene transition deferred queue
- OnEnter 실패 rollback/fallback
- Client/Server 전체 경로 zero leak

---

## 15. 이력서 문구

### 15.1 Engine 수명 설계형

> `unique_ptr` 기반 Engine→Manager→Scene 단일 소유 그래프와 명시적 shutdown protocol을 설계해,
> JobSystem worker join과 Scene·resource cache·shader 해제를 RHI Device 파괴보다 앞세웠습니다.

### 15.2 비동기 thread ownership형

> 인게임 로더를 약 42 MB WMesh CPU 파싱 worker와 main/render-owner RHI finalization으로 분리하고,
> Loader 소멸 시 JobCounter drain을 보장해 비동기 raw `this` capture와 GPU resource thread ownership의
> 수명 충돌을 차단했습니다.

### 15.3 장기 memory 수치형

> Release 5v5 GameRoom을 54,000 tick × 2 실행해 entity 53→peak 130→final 97과 사망/부활 20/20을
> 검증했으며, prepared→peak private memory 증가를 2.902/2.594 MiB, steady handle delta를 9/9로
> 제한하고 두 run의 final-state hash 일치를 확인했습니다.

### 15.4 자료구조 memory형

> 512×512 NavGrid를 1-bit walkability map으로 저장해 raw payload를 256 KiB에서 32 KiB로 8배
> 축소하고, A* scratch 약 3.25 MiB/thread를 thread-local 재사용과 generation stamp로 관리해 반복
> allocation과 전체 초기화를 피했습니다.

### 아직 쓰지 않을 문구

> “Minion renderer pool로 first-wave hitch를 제거했다.”

이 주장은 `PoolHit`, `ColdCreate`, Frame capture 결과가 없으므로 보류한다.

---

## 16. 면접 답변

### 16.1 30초 답변

> Winters의 메모리 관리는 스마트 포인터 사용보다 owner와 종료 순서를 정하는 데 초점을 뒀습니다.
> Engine manager와 Scene은 unique_ptr 단일 소유, 여러 renderer가 공유하는 Model과 비동기 Session은
> shared_ptr, 오래 저장될 수 있는 Entity와 RHI resource는 generation handle을 사용합니다. 종료할 때는
> worker를 먼저 join하고 Scene과 GPU resource를 Device보다 먼저 내립니다.

### 16.2 1분 답변

> 소유권을 세 종류로 나눴습니다. Manager와 current Scene처럼 owner가 하나면 unique_ptr, cache와
> renderer가 함께 보관하는 Model이나 pending IO가 남는 Session은 shared_ptr, 소유하지 않는 조회는
> raw pointer 또는 generation handle입니다. raw pointer는 owner보다 오래 살면 위험하므로 Entity와 RHI는
> index+generation으로 stale 접근을 검출합니다.
>
> 종료 순서도 명시했습니다. JobSystem worker를 먼저 join하고, Scene·UI·resource cache·shader를 내린
> 뒤 RHI Device를 파괴합니다. 서버 GameRoom은 54,000 tick 두 run에서 private memory 증가가
> 2.902/2.594 MiB였고 steady handle delta는 9/9였습니다. 다만 이 soak는 Client rendering과 IOCP를
> 제외하므로 전체 제품 zero-leak 증거라고 넓히지는 않습니다.

### 16.3 “왜 전부 shared_ptr로 하지 않았나요?”

> shared_ptr는 편하지만 소유 관계를 흐릴 수 있고 control block과 reference count 비용이 있습니다.
> owner가 한 명인 Manager와 Scene에는 필요 없습니다. 마지막 사용자를 정적으로 결정할 수 없는 Model이나
> IOCP Session에만 사용하고, Entity hot path는 refcount 대신 generation handle을 선택했습니다.

### 16.4 “raw pointer를 쓰면 위험하지 않나요?”

> 소유권 없는 observer로 제한하면 사용할 수 있습니다. 예를 들어 Texture pointer는 ResourceCache가
> 살아 있는 동안만 유효합니다. 다만 타입이 계약을 강제하지 않는 약점이 있어 장수 참조에는 handle을
> 사용합니다. 현재 Scene getter와 Texture observer 같은 raw 계약은 남은 위험으로 인지하고 있습니다.

### 16.5 “메모리 풀을 구현했나요?”

> 범용 allocator를 만들었다고 말하지는 않습니다. Entity free-list와 minion renderer pool,
> pathfinding scratch 재사용 같은 workload별 재사용 구조는 있습니다. Minion pool은 50 renderer warm target과
> 프레임당 3개 bind budget, PoolHit/ColdCreate counter까지 구현했지만 실제 hitch 개선 capture가 없어 성능
> 성과로는 아직 채택하지 않았습니다.

### 16.6 “메모리 누수가 없다고 증명했나요?”

> 전체 제품에 대해서는 아닙니다. Debug CRT leak tracking은 켜져 있지만 zero-leak artifact는 아직 없습니다.
> 현재 강한 근거는 headless GameRoom 54,000 tick 두 run에서 private growth 2.902/2.594 MiB와 handle delta
> 9/9를 확인한 것입니다. Client GPU와 socket IOCP를 포함하지 않은 scope라고 명확히 제한합니다.

---

## 17. 내가 정말 이해했는지 확인하는 질문

1. owner와 observer의 차이를 카페 비유로 설명할 수 있는가?
2. Manager에는 unique_ptr, Model에는 shared_ptr를 쓴 이유는 무엇인가?
3. ResourceCache::Clear 후 Texture raw pointer와 Model shared_ptr는 각각 어떻게 되는가?
4. 왜 worker join을 Manager 파괴보다 먼저 해야 하는가?
5. 왜 GPU resource는 memory owner뿐 아니라 thread owner도 필요한가?
6. Scene이 자기 Update 중 Change_Scene을 호출하면 무엇이 위험한가?
7. socket을 닫았는데도 Session을 바로 delete하면 안 되는 이유는 무엇인가?
8. NavGrid가 256 KiB에서 32 KiB가 되는 계산을 직접 할 수 있는가?
9. Pathfinder scratch 3.25 MiB가 thread 수만큼 늘 수 있는 이유는 무엇인가?
10. S024 memory 수치가 증명하지 못하는 범위를 세 가지 말할 수 있는가?

### 합격 기준

- “스마트 포인터라 안전합니다”라는 한 문장으로 끝내지 않는다.
- owner, observer, destruction point, thread owner를 순서대로 말한다.
- 수치를 말할 때 반드시 측정 scope와 제외 범위를 붙인다.
- 현재 미완성인 Scene unload, FX pool wiring, Client zero-leak를 숨기지 않는다.

---

## 18. 증거 지도

| 주장 | 코드·문서 근거 |
|---|---|
| EngineApp owner와 shutdown 순서 | `Engine/Public/Framework/CEngineApp.h:56-84`, `Engine/Private/Framework/CEngineApp.cpp:588-624` |
| GameInstance unique owner와 worker-first shutdown | `Engine/Include/GameInstance.h:172-180`, `Engine/Private/GameInstance.cpp:23-29`, `150-168` |
| incomplete type 소멸자 이유 | `Engine/Private/GameInstance.cpp:12-20` |
| current Scene 단일 소유·즉시 교체 | `Engine/Public/Scene/Scene_Manager.h:20-27`, `Engine/Private/Scene/Scene_Manager.cpp:12-41` |
| self-destruction 경고 | `Client/Private/Scene/Scene_Loading.cpp:43-48` |
| shutdown null transition 불일치 | `Client/Private/GameApp.cpp:88-94`, `Engine/Private/Scene/Scene_Manager.cpp:14-18` |
| Clear_Resources no-op | `Engine/Private/GameInstance.cpp:199-204` |
| Texture unique/raw, Model shared | `Engine/Public/Resource/ResourceCache.h:18-43`, `Engine/Private/Resource/ResourceCache.cpp:14-80` |
| RHI resource slot owner와 render-thread assert | `Engine/Public/RHI/CRHIResourceTable.h:23-135` |
| Loader CPU/main 분리와 drain | `Client/Private/Scene/Loader.cpp:68-106`, `108-209`, `498-569` |
| IOCP deferred destruction과 queue bound | `Server/Public/Network/Session.h:44-82`, `Server/Private/Network/Session.cpp:10-12`, `Server/Private/Network/Session_Manager.cpp:47-151` |
| HTTP future 소유·소멸 drain | `Client/Private/Network/Backend/CHttpClient.cpp:100-168` |
| Minion pool 50 target·3/frame·counter | `Client/Private/Manager/Minion_Manager.cpp:39-40`, `1295-1450`, `1514-1560` |
| FX pool 구현과 production call 미발견 | `Engine/Public/FX/ParticlePool.h`, `Engine/Public/FX/Exec/FxParticlePool.h`, 2026-07-19 코드 검색 |
| NavGrid 1-bit, 512×512 | `Engine/Public/Manager/Navigation/NavGrid.h:11-23` |
| Pathfinder thread-local scratch | `Engine/Private/Manager/Navigation/Pathfinder.cpp:461-481` |
| 54,000 tick × 2 memory 수치 | `.md/build/2026-07-14_S024_5V5_BOT_30MIN_STABILITY_REPORT.md:183-210` |
| Client CRT leak tracker | `Client/Private/main.cpp:122-127`, `Engine/Public/Engine_Defines.h:32-41` |

---

## 마지막 한 문장

> 메모리 관리의 본질은 `delete`를 잊지 않는 것이 아니라, **owner와 observer를 구분하고 모든 사용자가
> 끝난 뒤 올바른 thread에서 파괴되도록 수명 순서를 설계하는 것**이다.
