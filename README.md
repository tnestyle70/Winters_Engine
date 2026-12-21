# Winters Engine

C++20과 DirectX 11로 리그 오브 레전드의 5대5 전투를 구현한 멀티플레이 게임 엔진입니다.

플레이어가 이동할 때마다 서버의 응답을 기다리면 입력이 화면에 늦게 반영됩니다. 클라이언트는 이동을 예측해 먼저 보여 주고, 서버는 각 플레이어의 명령을 모아 이동과 피해를 판정합니다.

[프로젝트 영상](https://geonbo-game-client.kind-bead-3249.chatgpt.site/#winters) · [노션 포트폴리오](https://shy-scorpio-3d0.notion.site/43bb8c3c75e281b8b791cdfcb9bf6da3) · [기술소개서 PDF](https://geonbo-game-client.kind-bead-3249.chatgpt.site/media/presentation.pdf) · [코드리뷰서 PDF](https://geonbo-game-client.kind-bead-3249.chatgpt.site/media/code-review.pdf)

| README 목차 | 노션 코드 리뷰 |
| --- | --- |
| [게임 아키텍처](#게임-아키텍처) | [ECS · 컴포넌트 구성 · 시야 판정](https://shy-scorpio-3d0.notion.site/43cb8c3c75e2814fb991d5b2cd78565a) |
| [전투 기록](#전투-기록) | [시점 탐색 · 스냅샷 복원 · 피해 표시](https://shy-scorpio-3d0.notion.site/43cb8c3c75e281b19dc3f097d13878f1) |
| [계정과 구매 데이터](#계정과-구매-데이터) | [회원과 지갑 · 상품 소유권 · 구매 처리](https://shy-scorpio-3d0.notion.site/43cb8c3c75e2812ab95ddc21ba733097) |

[애니메이션](#애니메이션) · [프로젝트 구성](#프로젝트-구성) · [검증](#검증) · [개발 환경과 공개 범위](#개발-환경과-공개-범위)

[게임 시연](https://www.youtube.com/watch?v=AIJqRy_37U0) · [개인 플레이 영상](https://www.youtube.com/watch?v=cg4Zo1Rj9Ts)

![리그 오브 레전드 전투 장면](docs/media/winters_ezreal_combat.gif)

## 게임 아키텍처

### 입력과 서버 판정

여러 플레이어가 같은 전투에 참여하면 스킬 사용 가능 여부와 피해량을 공통 기준으로 판단해야 합니다. 서버에서 재사용 대기시간과 전투 상태를 관리해 각 클라이언트가 같은 결과를 받도록 했습니다.

클라이언트는 입력을 `GameCommand`로 보냅니다. [서버](Server/Private/Game/GameRoomTick.cpp#L147-L156)는 명령을 처리하고 전투 상태를 갱신한 뒤, 피해처럼 한 번 발생하는 이벤트와 위치처럼 계속 유지되는 상태를 나누어 전송합니다.

~~~text
플레이어 입력 → GameCommand → 서버 전투 판정
                                ├─ Event     → 피해 표시와 이펙트
                                └─ Snapshot  → 위치와 체력 갱신
~~~

### 객체와 컴포넌트

챔피언과 맵에 설치하는 와드는 모두 주변을 밝혀 줍니다. 시야 기능을 공유하려고 와드에 챔피언 클래스를 상속시키면 이동과 전투 기능까지 따라옵니다.

객체마다 필요한 데이터만 조합할 수 있도록 ECS를 사용했습니다. 시야 판정에는 위치와 시야 반경이 필요하므로 [`CWorld::ForEach`](Engine/Public/ECS/World.h#L146-L160)에서 두 컴포넌트를 모두 가진 객체를 찾습니다.

~~~cpp
template<typename T1, typename T2, typename Fn>
void ForEach(Fn&& fn)
{
    auto* s1 = TryGetStore<T1>();
    auto* s2 = TryGetStore<T2>();
    if (!s1 || !s2)
        return;

    for (uint32_t i = 0; i < s1->Count(); ++i)
    {
        EntityID e = s1->Entities()[i];
        if (s2->Has(e))
            fn(e, s1->Data()[i], s2->Get(e));
    }
}
~~~

위치 목록을 순회하면서 같은 객체 ID가 시야 목록에도 있을 때만 판정 함수를 호출합니다. 시야를 제공하는 새 장치를 추가해도 같은 두 컴포넌트를 갖추면 기존 판정에 참여할 수 있습니다.

## 전투 기록

전투를 다시 볼 때 특정 시점의 체력만 복원하면 직전에 받은 피해량은 알 수 없습니다. 반대로 이미 피해가 반영된 체력에서 같은 피해를 다시 빼면 당시 결과와 달라집니다.

서버는 위치와 체력을 스냅샷에, 피해량을 이벤트에 기록합니다. 같은 시각의 이벤트가 스냅샷보다 먼저 저장될 수 있어 [`SeekToTick`](Client/Private/Replay/ReplayPlayer.cpp#L237-L265)은 복원할 스냅샷을 찾은 뒤 같은 시각의 첫 기록까지 거슬러 올라갑니다.

~~~cpp
size_t begin = snapshotIndex;
const u64_t snapshotTick = m_RecordIndex[snapshotIndex].header.serverTick;
while (begin > 0u && m_RecordIndex[begin - 1u].header.serverTick == snapshotTick)
    --begin;
~~~

[`ApplyTickGroup`](Client/Private/Replay/ReplayPlayer.cpp#L358-L407)은 같은 시각의 기록을 두 번 순회합니다. 먼저 스냅샷으로 [남은 체력과 사망 여부](Client/Private/Network/Client/SnapshotApplier.cpp#L1165-L1172)를 복원하고, 이어서 이벤트를 읽어 [피해량을 화면에 표시](Client/Private/Network/Client/EventApplier.cpp#L1898-L1938)합니다. 파일에 기록된 순서와 관계없이 체력에는 피해가 한 번만 반영됩니다.

## 계정과 구매 데이터

### 회원 가입과 로그인

가입 직후 상점을 열려면 회원 정보와 초기 잔액이 함께 준비되어야 합니다. [가입 요청](Client/Private/Network/Backend/AuthClient.cpp#L70-L85)을 받은 계정 서비스는 PostgreSQL에서 [회원 정보와 지갑, 초기 지급 내역](Services/internal/auth/repository.go#L110-L182)을 하나의 트랜잭션으로 저장합니다. 지갑 생성에 실패하면 회원 등록도 함께 취소됩니다.

로그인할 때는 갱신 토큰으로 회원을 찾을 수 있도록 [Redis](Services/internal/auth/repository.go#L189-L192)에 토큰 식별자와 회원 ID를 연결하고 만료 시간을 지정합니다.

~~~go
func (r *Repository) StoreRefreshToken(ctx context.Context, userId uuid.UUID, jti string,
    ttl time.Duration) error {
    return r.rdb.Set(ctx, "refresh:"+jti, userId.String(), ttl).Err()
}
~~~

### 구매와 소유권

같은 챔피언을 구매하는 요청이 동시에 도착하면 두 요청이 모두 구매 전의 보유 목록을 읽을 수 있습니다. [상점 서비스](Services/internal/shop/repository.go#L189-L210)는 회원의 지갑을 `FOR UPDATE`로 잠근 뒤 보유 여부를 확인합니다. 같은 회원의 다음 요청은 앞선 거래가 끝날 때까지 기다립니다.

~~~go
var balance int64
err = tx.QueryRow(ctx,
    `SELECT balance FROM wallets WHERE user_id = $1 FOR UPDATE`, userId,
).Scan(&balance)
if err != nil {
    if errors.Is(err, pgx.ErrNoRows) {
        return nil, apperr.ErrNotFound
    }
    return nil, fmt.Errorf("get balance: %w", err)
}

var owned bool
err = tx.QueryRow(ctx,
    `SELECT EXISTS(SELECT 1 FROM inventory WHERE user_id = $1 AND item_id = $2)`,
    userId, itemId,
).Scan(&owned)
if err != nil {
    return nil, fmt.Errorf("check ownership: %w", err)
}
if owned {
    return &PurchaseResponse{Status: "already_owned", RemainingCoins: balance, Owned: true}, nil
}
~~~

이미 보유한 챔피언이면 잔액을 그대로 반환합니다. 새 구매라면 [잔액 차감과 챔피언 지급, 거래 기록](Services/internal/shop/repository.go#L216-L244)을 함께 확정한 뒤 [Kafka에 구매 이벤트를 전송](Services/internal/shop/service.go#L31-L56)합니다. [클라이언트](Client/Private/ClientShell/ClientShellDataStore.cpp#L73-L97)는 상점 조회에 성공하면 잔액과 보유 목록을 함께 교체합니다.

## 애니메이션

캐릭터의 동작이 진행되는 동안 뼈대의 위치를 매번 사용할 필요는 없습니다. 자세를 읽지 않는 동안 재생 시각까지 멈추면 다시 화면에 그릴 때 동작이 뒤처집니다.

[`CAnimator::Update`](Engine/Private/Resource/Animator.cpp#L42-L84)는 재생 시각을 갱신하고 자세를 다시 계산해야 한다는 표시를 남깁니다. [`EnsurePoseEvaluated`](Engine/Private/Resource/Animator.cpp#L86-L99)는 실제로 자세를 요청받을 때 이 표시를 확인합니다.

~~~cpp
void CAnimator::EnsurePoseEvaluated() const
{
    if (!m_bPoseDirty || !m_pCurrentAnim || !m_pSkeleton)
        return;

    const u32_t n = m_pSkeleton->GetBoneCount();
    m_pCurrentAnim->Evaluate(m_dCurrentTime, m_vecLocalTransforms, n, m_pSkeleton);
    m_pSkeleton->ComputeFinalTransformsWithScratch(
        m_vecLocalTransforms,
        m_vecFinalMatrices,
        m_vecGlobalScratch,
        &m_vecGlobalMatrices);
    m_bPoseDirty = false;
}
~~~

첫 조회에서 뼈대 행렬을 계산한 뒤 `m_bPoseDirty`를 해제합니다. 자세가 다시 바뀌기 전까지는 같은 결과를 사용합니다.

## 프로젝트 구성

| 모듈 | 역할 |
| --- | --- |
| Engine | ECS, 렌더링, 리소스 관리와 작업 분배를 담당합니다. |
| Client | 입력을 받아 움직임을 예측하고 서버에서 받은 상태를 화면에 반영합니다. |
| Shared/GameSim | 렌더링 코드와 독립적으로 전투 규칙을 실행합니다. |
| Server | 이동과 피해, 투사체, 재사용 대기시간과 승패를 판정합니다. |
| [Services](Services/StartBackend.ps1) | Go로 계정, 상점, 매치와 전투 기록을 관리합니다. |

[아키텍처 문서](.md/architecture/WINTERS_CODEBASE_COMPASS.md) · [저장소 작업 규칙](AGENTS.md) · [노션 최적화와 프로파일링](https://shy-scorpio-3d0.notion.site/43cb8c3c75e2810fb6d1ff27c6b757e8)

## 검증

같은 조건에서 봇 전투를 반복했을 때 전투 기록과 월드 상태, 최종 결과의 해시가 일치했습니다. 상점에서는 이미 구매한 챔피언을 다시 요청해도 잔액과 보유 목록이 그대로 유지됐습니다.

## 개발 환경과 공개 범위

- 기본 렌더링 경로는 DirectX 11입니다. DirectX 12는 일부 기능을 구현한 실험 단계입니다.
- 기본 통신은 TCP입니다. UDP IOCP는 로컬에서 일부 경로를 확인했으며 암호화 적용, 혼잡 제어와 외부망 장시간 검증이 남아 있습니다.
- Go, PostgreSQL, Redis를 사용하는 서비스는 로컬 개발 환경에서 검증했습니다.
- `Client/Bin/Resource`에는 연습 모드 설정만 포함했습니다. 시연 화면을 재현하려면 렌더링 리소스가 별도로 필요합니다.

이 저장소는 학습·포트폴리오 목적의 비상업 프로젝트입니다. 서드파티 게임 에셋은 Git에 포함하지 않으며, 공개 미디어는 결과 설명용으로만 제공합니다.
