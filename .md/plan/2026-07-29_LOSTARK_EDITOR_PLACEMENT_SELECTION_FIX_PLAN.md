Session - LostArk 에셋 배치 입력 충돌과 피벗 앵커를 닫고 Debug 빌드로 인계한다.

목표: 없음 · 축 C2 이동→계산, C8 검증이 병목
관련: `Client/Private/Scene/Editor/Scene_Editor.cpp`, `Client/Public/Scene/Editor/Scene_Editor.h`, `Client/Bin/Resource/LostArk/AssetCatalog.json`

## 1. 문제·제약과 결정

- 문제: LostArk 배치 모드의 좌클릭이 기존 오브젝트 AABB 피킹을 먼저 실행한다. 배치된 바닥 메시가 늘어나면 클릭이 기존 선택으로 소비되고 `PlaceAsset`도 `Idle`로 취소되어 Hierarchy 수가 증가하지 않는다.
- 관측: 사용자 캡처에서 Palette는 `Armed BG_RAD_VALTAN_CRYSTAL01_SM`, Hierarchy는 기존 `BG_RAD_VALTAN_STATUE01_SM` 선택, 배치 수는 4로 유지됐다.
- 제약: 기존 미커밋 LostArk catalog/placement/save-load 구현은 사용자 작업으로 보존한다. Engine/Shared/Server에는 손대지 않는다. 런타임 리소스는 `Client/Bin/Resource`만 사용한다.
- 결정: 기존 LostArk 오브젝트 선택은 Hierarchy만 소유한다. 뷰포트 좌클릭은 `PlaceAsset`일 때 오직 ground placement만 수행한다. 월드 오브젝트 ray/AABB 피킹 함수는 제거한다.
- 결정: 새 배치의 클릭점은 catalog가 지정한 `BottomCenter` 앵커와 일치시킨다. 저장된 placement를 다시 로드할 때는 이미 보정된 Transform을 그대로 사용하여 중복 보정하지 않는다.
- 결정: `Ready/Tex`는 경로 준비 상태로 유지하되, 실제 생성 실패는 모델/애니메이션/텍스처/앵커 단계별 상태 문자열과 Debug trace로 표시한다.
- 애니메이션: 스카우터 기본 클립과 발탄 `anims/*.wanim` 전수는 각각 `.wskel`과 skeleton hash, nonzero channel/duration을 다시 검사한다. 이 검사는 `cooked clip이 베이크되어 hash-compatible`임만 증명하며 실제 픽셀/시간 전진은 사용자 시각 검증으로 남긴다.

가장 단순한 대안은 피킹 순서만 뒤집는 것이다. 그러나 배치 이후 선택과 배치가 다시 한 좌클릭에 결합되고 큰 바닥 AABB가 편집 UX를 계속 방해하므로 기각한다.

## 2. 작업 계약과 화면

사용자 작업: Palette에서 에셋 하나 선택 → 뷰포트 땅 한 번 클릭 → 새 Hierarchy 항목 자동 선택 → Inspector에서 Transform 조정.

범위 안:

- LostArk 배치 모드에서 기존 월드 오브젝트 피킹 제거
- Hierarchy 선택 시 배치 모드 취소 및 상태 동기화
- 생성 단계별 실패 사유 표시
- catalog `placementAnchor` 검증과 `BottomCenter` 적용
- 발탄/스카우터 cooked animation 정적 검증 및 Debug Client 빌드

범위 밖:

- triangle-level picking, gizmo, undo/redo
- map source 재추출 또는 애니메이션 리타겟/재베이크
- Final_LostArk/EldenRing 경로 수정

```text
Palette                               Viewport                 Hierarchy / Inspector
┌ LostArk Asset ───────────────────┐  ┌─────────────────────┐ ┌─────────────────────┐
│ Status: Armed MN_RPBF_01         │  │ left click ground   │ │ MN_RPBF_01 [5]      │
│ Valtan boss          RuntimeReady│─▶│ place only          │─▶│ selected automatically│
│ Scouter              RuntimeReady│  │ no object selection │ │ transform controls  │
└──────────────────────────────────┘  └─────────────────────┘ └─────────────────────┘
```

Primary action은 Palette row 선택과 땅 클릭이다. Secondary action은 Hierarchy 선택과 Inspector 조정이다. 기존 오브젝트 선택 mutation은 Hierarchy 한 경로만 가진다.

## 3. 구현 변경

### 3-1. `Client/Public/Scene/Editor/Scene_Editor.h`

- `eLostArkPlacementAnchor { Origin, BottomCenter }`와 단계별 `eLostArkAddResult`를 추가한다.
- catalog entry에 앵커를 저장한다.
- `AddLostArkPlacedAsset`은 결과 enum을 반환하고, 신규 배치에서만 사용할 optional ground anchor를 받는다.
- 더 이상 쓰지 않는 `HandleLostArkAssetPick`과 `PickLostArkAsset` 선언을 제거한다.
- 월드 AABB picking 제거 후 쓰이지 않는 `<DirectXCollision.h>`와 `<limits>` include도 제거한다.

의도된 핵심 시그니처:

```cpp
enum class eLostArkPlacementAnchor { Origin, BottomCenter };
enum class eLostArkAddResult
{
    Success,
    InvalidRequest,
    ModelLoadFailed,
    AnimationNotFound,
    AnimationStartFailed,
    TextureMissing,
    PlacementAnchorUnavailable
};

eLostArkAddResult AddLostArkPlacedAsset(
    const LostArkAssetCatalogEntry& entry,
    u64_t uPlacementId,
    CTransform transform,
    bool_t bVisible,
    const Vec3* pGroundAnchor = nullptr);
```

### 3-2. `Client/Private/Scene/Editor/Scene_Editor.cpp`

`Handle_MousePlacement`의 LostArk 분기를 기존 오브젝트 피킹보다 먼저 두는 수준이 아니라, LostArk 모드에서는 placement만 호출하고 반환한다.

```cpp
if (m_eAddMode == eAddMode::LostArkAsset)
{
    HandleLostArkAssetPlacement();
    return;
}
```

`AddLostArkPlacedAsset`은 애니메이션 이름 발견과 재생 실패를 구분한다. `BottomCenter` 신규 배치에서는 renderer의 cooked local AABB로 local anchor를 만들고 현재 SRT를 통과시킨 world anchor와 ground의 차이를 Transform 위치에 더한다.

```cpp
if (!renderer->HasValidAABB())
    return eLostArkAddResult::PlacementAnchorUnavailable;
const Vec3 minimum = renderer->GetLocalAABBMin();
const Vec3 maximum = renderer->GetLocalAABBMax();
const Vec3 localAnchor{
    (minimum.x + maximum.x) * 0.5f,
    minimum.y,
    (minimum.z + maximum.z) * 0.5f
};
const Vec3 worldAnchor = transform.GetWorldMatrix().TransformPoint(localAnchor);
transform.SetPosition(transform.GetPosition() + (*pGroundAnchor - worldAnchor));
```

Hierarchy 항목을 선택하면 pending palette 선택을 지우고 배치 상태를 `Idle`로 바꾸며 `Selected <id>`를 표시한다. 신규 배치 성공은 `Placed <id>`를, 실패는 결과 enum의 구체 사유를 표시한다. 별도 월드 AABB 선택 함수 본문은 삭제한다.

클릭 및 상태 전이는 다음처럼 완결한다.

| 입력/결과 | 다음 상태 | pending | 표시 상태 |
|---|---|---|---|
| Palette available row 선택 | `PlaceAsset` | 선택 id | `Armed <id>` |
| `PlaceAsset`이 아닌 좌클릭 | 변화 없음 | 변화 없음 | 변화 없음 |
| ground ray 실패 | `PlaceAsset` 유지 | 선택 id 유지 | `Ground pick failed; still armed <id>` |
| entry missing/unavailable | `Idle` | clear | `Placement request invalid` |
| model/animation/texture/anchor 실패 | `Idle` | clear | `<id>: <concrete failure>` |
| 배치 성공 | `Idle` | clear | `Placed <id>` |
| Hierarchy 선택 | `Idle` | clear | `Selected <id>` |
| AddMode 변경 | `Idle` | clear | LostArk 모드면 `Select an asset`, 아니면 기존 도구 상태 유지 |
| Catalog reload 성공/실패 | `Idle` | clear | `Catalog ready` 또는 구체 catalog 오류 |

따라서 `Armed`는 row 선택 전이에서만 생성되고, 모든 취소/실패/선택 전이가 상태 문자열을 함께 갱신한다. `PlaceAsset` 상태에서는 안내 suffix `click ground once`를 유지하되 실제 오류 문자열을 덮어쓰지 않는다.

저장된 placement 로드는 JSON/Transform 구조 오류와 런타임 asset load 오류를 분리한다.

- JSON/중복 id/유효하지 않은 Transform은 기존처럼 `m_bLostArkPlacementDocumentInvalid = true`로 처리한다.
- `AddLostArkPlacedAsset != Success`는 이전 in-memory placement를 복원하고 구체 add 결과를 status/Debug trace에 남기되 문서를 malformed로 표시하지 않는다.
- load 경로는 `pGroundAnchor == nullptr`만 전달하므로 저장된 보정 Transform에 앵커를 두 번 적용하지 않는다.
- 두 호출부 모두 enum을 명시적으로 비교한다: 신규 placement와 saved placement load가 각각 `== eLostArkAddResult::Success`를 확인한다.

### 3-3. `Client/Bin/Resource/LostArk/AssetCatalog.json`

모든 현재 Map/Character entry에 다음 authoring 계약을 명시한다.

```json
"placementAnchor": "BottomCenter"
```

parser는 `Origin`과 `BottomCenter` 외 값을 catalog invalid로 거부한다.

## 4. 검증

예상:

- 기존 LostArk 오브젝트가 장면을 덮어도 새 배치 좌클릭은 Hierarchy 수를 1 증가시킨다.
- Hierarchy 선택만 기존 배치 선택을 변경하고 Palette 배치 상태를 취소한다.
- 바닥/캐릭터의 AABB bottom-center가 클릭한 ground와 일치한다.
- 모델/애니메이션 실패는 `Armed`로 남지 않고 구체 사유를 표시한다.
- 스카우터와 발탄의 `.wskel/.wanim` hash가 각각 일치한다.

검증 명령:

```powershell
& 'Tools/Bin/Debug/WintersAssetConverter.exe' info 'Client/Bin/Resource/LostArk/Character/SK_GSC_BST_00/SK_GSC_BST_00.wskel'
& 'Tools/Bin/Debug/WintersAssetConverter.exe' info 'Client/Bin/Resource/LostArk/Character/SK_GSC_BST_00/anims/sk_transformationattack.wanim'
& 'Tools/Bin/Debug/WintersAssetConverter.exe' info 'Client/Bin/Resource/LostArk/Character/MN_RPBF_01/MN_RPBF_01.wskel'
Get-ChildItem 'Client/Bin/Resource/LostArk/Character/SK_GSC_BST_00/anims' -Filter '*.wanim' | ForEach-Object { & 'Tools/Bin/Debug/WintersAssetConverter.exe' info $_.FullName }
Get-ChildItem 'Client/Bin/Resource/LostArk/Character/MN_RPBF_01/anims' -Filter '*.wanim' | ForEach-Object { & 'Tools/Bin/Debug/WintersAssetConverter.exe' info $_.FullName }
& '<MSBuild>' Client/Include/Client.vcxproj /p:Configuration=Debug /p:Platform=x64 /m:1
```

실행 시 스카우터 1개/발탄 27개라는 기대 count, converter exit code 0, character별 단일 공통 skeleton hash, 모든 clip의 channel/duration/key nonzero를 집계 assert한다.

수동 시각 검증은 최신 `Client/Bin/Debug/WintersGame.exe`에서 Map 2종 → Valtan → Scouter 순으로 배치하고 Hierarchy 수 증가, 클릭점 정렬, `Animation: ... / Advancing`을 확인한다. 이 단계는 사용자가 직접 수행하며 RESULT에는 미검증으로 정직하게 남긴다.

## 5. 독립 서브 에이전트 비평

비평 1차: FAIL — P0 0, P1 3, P2 1.

- P1 상태/오류 전이 누락: 수용. ground retry, invalid request, add 실패, 성공, Hierarchy 선택, mode/catalog reload 전이를 표로 고정했다.
- P1 enum 반환형 두 호출부 및 load 의미 혼합: 수용. 두 호출부의 `Success` 비교와 document invalid/runtime load failed 분리를 명시했다.
- P1 애니메이션 증명 범위: 수용. 기본 clip 단정에서 두 character `anims/*.wanim` 전수 hash/channel/duration 검사로 확대하고 runtime advancing과 분리했다.
- P2 AABB/include/reload 세부: 수용. `HasValidAABB` guard, unused include 제거, mode/catalog reload 상태 초기화를 반영했다.

재비평: PASS — P0 0, P1 0, P2 2.

- P2 `HasValidAABB()` guard를 실제 구현 블록에 명시: 수용, min/max 접근 전에 실패 결과를 반환한다.
- P2 전수 출력 육안 확인 대신 count/hash/nonzero/exit code 집계 assert: 수용, 검증 명령의 판정 기준으로 추가했다.

상태: 구현 가능.
