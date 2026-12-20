# Winters Engine | 회원 정보와 전투 기록을 다시 불러올 수 있도록 설계했습니다

C++20과 DirectX 11로 리그 오브 레전드의 5대5 전투를 구현한 서버 권위 멀티플레이 엔진입니다. 플레이어가 다시 접속했을 때는 구매한 챔피언과 남은 재화가 맞아야 하고, 리플레이에서 전투 시점을 바꿨을 때는 그 순간의 체력과 피해 표시가 맞아야 합니다.

계정 서비스는 회원과 지갑을 함께 만들고, 상점 서비스는 구매 내역과 잔액을 함께 확정합니다. 게임 서버는 전투 상태와 그때 발생한 이벤트를 기록합니다. 클라이언트가 재접속과 리플레이 탐색 시 필요한 기록을 각각 다시 읽어 화면을 복원합니다.

[프로젝트 영상](https://geonbo-game-client.kind-bead-3249.chatgpt.site/#winters) · [노션 포트폴리오](https://shy-scorpio-3d0.notion.site/43bb8c3c75e281b8b791cdfcb9bf6da3) · [기술소개서 PDF](https://geonbo-game-client.kind-bead-3249.chatgpt.site/media/presentation.pdf) · [코드리뷰서 PDF](https://geonbo-game-client.kind-bead-3249.chatgpt.site/media/code-review.pdf)

**목차**　[회원 정보와 상점](#회원-정보와-상점) · [리플레이](#리플레이에서-처치-직전과-직후를-오갈-때) · [애니메이션](#재생-시각과-뼈대-계산을-분리했습니다) · [구조](#핵심-구조) · [검증](#검증된-범위) · [제약](#현재-한계)

**노션 코드 리뷰**　[07 리플레이](https://shy-scorpio-3d0.notion.site/43bb8c3c75e2813bb9d7e4137918e21d) · [08 최적화와 프로파일링](https://shy-scorpio-3d0.notion.site/43cb8c3c75e28177b247dea9c3e149d7) · [09 계정과 구매 데이터](https://shy-scorpio-3d0.notion.site/43cb8c3c75e2810a9379fc9e3387caa9)

[리그 오브 레전드 모작 시연](https://www.youtube.com/watch?v=AIJqRy_37U0) · [개인 플레이 영상](https://www.youtube.com/watch?v=cg4Zo1Rj9Ts)

![Winters Ezreal combat](docs/media/winters_ezreal_combat.gif)

## 회원 정보와 상점

처음 가입한 플레이어가 상점을 열면 자신의 잔액과 보유한 챔피언이 함께 보여야 합니다. 계정만 만들어지고 지갑 생성이 실패하는 경우를 막기 위해 [클라이언트의 가입 요청](Client/Private/Network/Backend/AuthClient.cpp#L70-L85)을 받은 서비스는 [회원과 로그인 식별자, 지갑, 전적, 초기 지급 내역](Services/internal/auth/repository.go#L110-L182)을 한 트랜잭션으로 생성합니다.

~~~text
회원 가입 → Go 계정 서비스 → PostgreSQL에 계정과 지갑 생성
로그인    → Go 계정 서비스 → Redis에 갱신 토큰 식별자와 만료 시간 기록
구매 요청 → Go 상점 서비스 → 지갑 잠금 → 보유 여부 검사 → 차감과 지급 확정
                                                      ↓
                                   클라이언트의 보유 목록과 잔액 갱신
~~~

[Redis에 저장하는 값](Services/internal/auth/repository.go#L189-L192)은 갱신 토큰 식별자에 대응하는 회원 ID입니다. 만료 시간도 함께 지정합니다.

~~~go
func (r *Repository) StoreRefreshToken(ctx context.Context, userId uuid.UUID, jti string,
    ttl time.Duration) error {
    return r.rdb.Set(ctx, "refresh:"+jti, userId.String(), ttl).Err()
}
~~~

같은 챔피언을 거의 동시에 두 번 구매하면 두 요청 모두 보유 전의 목록을 읽을 수 있습니다. [구매 처리](Services/internal/shop/repository.go#L189-L210)에서 회원의 지갑 행을 `FOR UPDATE`로 잠근 다음 보유 여부를 검사합니다. 같은 회원의 두 번째 구매는 첫 거래가 끝날 때까지 기다리지만, 첫 구매가 확정되면 갱신된 보유 목록을 기준으로 중복 지급을 막습니다.

~~~go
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

이미 보유했다면 잔액을 그대로 돌려줍니다. 새 구매라면 [잔액 차감과 챔피언 지급, 거래 기록](Services/internal/shop/repository.go#L216-L244)을 함께 확정합니다. [Kafka에 구매 이벤트를 보내는 단계](Services/internal/shop/service.go#L31-L56)는 구매 확정 뒤에 실행되며, 전송 실패는 로그에 남깁니다.

[클라이언트](Client/Private/ClientShell/ClientShellDataStore.cpp#L73-L97)는 상점 조회에 성공하면 상품 목록과 잔액을 한 번에 교체합니다. 로컬 검증에서는 1,000 RP로 50 RP 상품을 구매한 뒤 같은 상품을 다시 요청했습니다. 두 번째 응답은 `already_owned`였고 잔액은 950 RP로 유지됐습니다. 상점을 다시 조회했을 때도 보유한 챔피언으로 표시됐습니다.

## 리플레이에서 처치 직전과 직후를 오갈 때

리플레이에서 처치 직후로 이동하면 남은 체력만으로는 마지막 공격의 피해량을 알 수 없습니다. 서버가 한 번 갱신한 시점에 남긴 상태와 이벤트를 함께 읽어 그때 화면에 떴던 피해 숫자도 복원했습니다.

[SeekToTick](Client/Private/Replay/ReplayPlayer.cpp#L237-L265)은 복원할 스냅샷을 고른 뒤 서버가 같은 시점에 기록한 첫 항목까지 거슬러 올라갑니다. 스냅샷 앞에 기록한 피해 이벤트도 읽기 위해서입니다.

~~~cpp
size_t begin = snapshotIndex;
const u64_t snapshotTick = m_RecordIndex[snapshotIndex].header.serverTick;
while (begin > 0u && m_RecordIndex[begin - 1u].header.serverTick == snapshotTick)
    --begin;
~~~

[ApplyTickGroup](Client/Private/Replay/ReplayPlayer.cpp#L358-L407)은 같은 시점의 스냅샷부터 적용한 뒤 이벤트를 처리합니다. [남은 체력과 사망 여부](Client/Private/Network/Client/SnapshotApplier.cpp#L1165-L1172)는 스냅샷에서 복원합니다. [피해 숫자](Client/Private/Network/Client/EventApplier.cpp#L1898-L1938)는 이벤트의 피해량을 읽어 복원한 위치에 띄웁니다. 이미 반영된 피해가 체력에서 두 번 빠지지 않습니다.

## 재생 시각과 뼈대 계산을 분리했습니다

캐릭터의 동작은 계속 진행되지만, 매번 모든 뼈대의 위치를 읽는 것은 아닙니다. 재생 시각까지 멈추면 다시 그릴 때 자세가 뒤처지고, 매번 행렬을 만들면 사용하지 않는 결과까지 계산합니다.

[Update](Engine/Private/Resource/Animator.cpp#L42-L84)는 재생 시각을 갱신하고 자세를 다시 계산해야 한다고 표시합니다. [EnsurePoseEvaluated](Engine/Private/Resource/Animator.cpp#L86-L99)는 실제로 자세가 필요할 때 이 표시를 검사합니다.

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

첫 조회에서 계산 비용을 부담합니다. 이후 재생 시각이 바뀌기 전에는 같은 계산 결과를 다시 사용합니다.

## 핵심 구조

클라이언트가 입력을 GameCommand로 서버에 보내면 서버가 30Hz로 GameSim을 실행합니다. 클라이언트는 서버가 확정한 상태와 이벤트를 Snapshot과 Event로 받습니다.

~~~text
Client Input
→ GameCommand
→ Server GameSim
→ Snapshot / Event
→ Client prediction, interpolation, animation, FX, UI
~~~

- Shared/GameSim — 엔진·렌더러와 독립적으로 전투 규칙을 실행합니다.
- Server — 이동, 피해, 재사용 대기시간, 투사체, 경제, 승패를 판정하고 봇의 명령을 검증합니다.
- Client — 입력, 예측, 보간, 렌더링, 애니메이션, 이펙트, UI와 디버그 도구를 담당합니다.
- Engine — ECS, RHI, 렌더러, 리소스, 작업 분배와 UI 실행을 담당합니다.
- [Services](Services/StartBackend.ps1) — 계정·프로필·상점·매치·리플레이를 잇는 Go 로컬 백엔드

## 검증된 범위

- 봇 10개와 미니언·구조물·투사체·Snapshot/Event/Replay를 포함한 전투 방을 54,000회씩 두 번 갱신했습니다. 리플레이, 월드, 최종 상태의 해시가 각 실행에서 일치했습니다.
- 두 실행에서 갱신 시간의 99백분위는 3.440ms와 3.551ms였습니다. 30Hz 기준으로 한 번에 쓸 수 있는 시간은 33.333ms입니다. 첫 실행에서는 이 시간을 6회 초과했습니다.
- 성능 수치는 Release 구성으로 측정한 해당 구간에 한정됩니다.

## 현재 한계

- DX11이 기본 경로입니다. DX12는 같은 RHI 경계 뒤의 실험 구현으로 DX11과 기능이 완전히 일치하지 않습니다.
- 기본 전송은 TCP입니다. UDP IOCP는 로컬 통신에서 일부 경로만 검증했습니다. AEAD 적용, 혼잡 제어, 외부망 장시간 테스트는 남아 있습니다.
- 저장소의 `Client/Bin/Resource`에는 연습 모드의 설정 JSON 두 개만 있습니다. 같은 화면을 재현하려면 대용량 렌더링 리소스를 별도로 복원해야 합니다.
- Go·PostgreSQL·Redis 서비스는 로컬 학습 환경에서 검증했습니다.

## 문서 지도

- [아키텍처 Compass](.md/architecture/WINTERS_CODEBASE_COMPASS.md)
- [에이전트 작업 규칙](AGENTS.md)

## 에셋 고지

이 저장소는 학습·포트폴리오 목적의 비상업 프로젝트입니다. 서드파티 게임 에셋은 Git에 포함하지 않으며, 공개 미디어는 결과 설명용으로만 제공합니다.
