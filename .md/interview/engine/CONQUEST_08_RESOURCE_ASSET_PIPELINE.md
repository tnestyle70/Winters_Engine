# CONQUEST 08 — Resource · Asset Pipeline

> 목표: “FBX를 자체 포맷으로 바꿨습니다”에서 멈추지 않고,
> 원본 에셋이 어떤 검증과 변환을 거쳐 CPU 메모리와 GPU 리소스가 되는지,
> Winters에서 실제로 구현된 범위와 아직 완성되지 않은 범위, 용량 수치를 정확한 분모와 함께 설명한다.
>
> 상태: `LEARNING` — 현재 코드·과거 변환 기록·현재 산출물 인벤토리 감사 및 면접 답변 작성 완료, 본인 말하기 확인 전
>
> 기준일: 2026-07-19
>
> 이번 감사 범위: 읽기 전용 코드·문서·파일 크기 확인. converter 재실행, 빌드, runtime 검증은 수행하지 않았다.

---

## 0. 가장 쉬운 결론부터

Winters의 현재 리소스·에셋 파이프라인을 한 문장으로 말하면 다음과 같다.

> FBX/GLB 같은 저작용 교환 포맷을 오프라인 converter에서 `.wmesh/.wskel/.wanim/.wmat`으로 cook하고, LoL 런타임의 `CModel`은 이 cooked 파일만 읽는다. 고정 레이아웃·상한선·스켈레톤 해시·캐시·메인 스레드 단계 로딩과 맵 CPU worker 분리까지 구현됐지만, 전수 freshness manifest, 신뢰할 수 있는 batch 실패 코드, 완전한 async IO/GPU upload budget, RHI 중립 resource 생성은 아직 남아 있다.

먼저 네 단어만 구분한다.

| 용어 | 쉬운 뜻 | Winters의 예 |
|---|---|---|
| Source asset | 사람이 만들고 교환하는 원본 | `.fbx`, `.glb`, `.png`, `.dds` |
| Cook | 게임이 쓰기 좋은 형태로 미리 변환 | Assimp 후처리 후 `.w*` 기록 |
| Cooked asset | 런타임 계약에 맞춘 디스크 파일 | `.wmesh`, `.wskel`, `.wanim`, `.wmat` |
| Runtime resource | 파일을 읽어 CPU/GPU에서 실제 사용할 객체 | `CModel`, `CMesh`, `CTexture`, vertex/index buffer |

이 네 개는 같은 것이 아니다.

```text
FBX 파일이 디스크에 있다
    != CModel이 메모리에 생성됐다
    != vertex/index buffer가 GPU에 생성됐다
    != 화면에 draw됐다
```

그리고 다음 두 문장도 다르다.

```text
런타임 CModel 경로에서 Assimp import를 호출하지 않는다
    != Engine 프로젝트에서 Assimp 링크 의존성을 완전히 제거했다

파일 내부 vertex/index blob을 다시 구조체 배열로 복사하지 않는다
    != 디스크부터 GPU까지 복사가 한 번도 없다
```

---

## 1. 왜 FBX를 게임에서 바로 읽지 않는가

FBX는 여러 DCC 툴 사이에서 데이터를 교환하기 위한 범용 컨테이너다. 게임 한 편의 런타임만을 위해 만들어진 포맷이 아니다.

FBX를 실행 중에 직접 읽으면 보통 다음 일을 반복해야 한다.

1. 복잡한 컨테이너와 노드 계층을 파싱한다.
2. 삼각형화, 좌표계 변환, normal/tangent 생성 같은 후처리를 한다.
3. 여러 형태의 재질·텍스처 경로를 게임 규칙에 맞게 해석한다.
4. 본 이름을 런타임 인덱스로 바꾸고 vertex influence를 제한한다.
5. 파싱 결과를 GPU input layout에 맞는 정점 배열로 다시 재배치한다.

이 작업은 매번 같은 답을 만든다. 그래서 Winters는 개발 도구에서 한 번 계산하고, 게임은 이미 정리된 답만 읽도록 나눴다.

```text
개발 PC, 변경 시 한 번
FBX/GLB -> 해석·정리·검증 -> Winters binary

사용자 PC, 실행할 때마다
Winters binary -> 검증 -> CPU view -> GPU buffer
```

핵심 목적은 단순한 파일 압축이 아니다.

- 런타임에서 복잡한 import·후처리를 없앤다.
- CPU와 GPU가 기대하는 레이아웃을 사전에 고정한다.
- 잘못된 에셋을 게임 중간보다 cook/로드 경계에서 빨리 거절한다.
- 소스 포맷과 런타임 구현의 결합을 줄인다.
- 같은 입력과 converter 버전에서 반복 가능한 산출물을 만든다.

---

## 2. 전체 데이터 흐름

```text
[저작/원본]
FBX / GLB
  |
  v
[오프라인 CLI]
WintersAssetConverter.exe
  |- skel     -> model.wskel
  |- mesh     -> model.wmesh + model.wmat
  |- anim     -> anims/*.wanim
  `- info     -> cooked metadata 출력
  |
  v
[배치 변환]
Tools/convert_all_assets.ps1
  |- source mtime 확인
  |- converter mtime 확인
  |- skeleton -> mesh -> animations 순서 보장
  `- map은 visual mesh와 collision/surface mesh를 별도 cook
  |
  v
[런타임 로더]
CWMeshLoader / CWSkelLoader / CWAnimLoader / CWMaterialLoader
  |- WINT header 검사
  |- payload magic·개수·stride·범위 검사
  `- pointer view 또는 runtime object 구성
  |
  v
[리소스 객체]
CResourceCache -> CModel -> CMesh / CTexture / CSkeleton / CAnimation
  |
  v
[GPU]
DX11 resource + 일부 RHI resource 생성 -> Renderer -> Draw
```

### 2.1 converter가 실제로 하는 일

`WintersAssetConverter`는 별도 CLI 프로젝트이고 진입점은 `Engine/Private/Tools/AssetConverter/main.cpp`다.

Assimp import 시 현재 적용하는 기본 후처리는 다음 여섯 가지다.

| Assimp flag | 하는 일 |
|---|---|
| `Triangulate` | polygon을 GPU가 그릴 triangle로 변환 |
| `ConvertToLeftHanded` | Winters/DX 좌표계 방향으로 변환 |
| `GenNormals` | normal이 없으면 생성 |
| `CalcTangentSpace` | normal mapping용 tangent 계산 |
| `LimitBoneWeights` | 정점당 본 영향 수 제한 |
| `JoinIdenticalVertices` | 동일 정점을 합쳐 중복 감소 |

map처럼 노드 transform을 정점에 구워야 할 때는 `--pretransform`으로 `PreTransformVertices`도 적용한다.

추가 옵션은 단순 편의 기능이 아니라 실제 데이터 문제를 해결한다.

- `--skel`: 먼저 만든 `.wskel`의 bone index에 mesh를 맞춘다.
- `--mirror-x`: 좌우 반전된 소스 좌표를 보정한다.
- `--include-layers`: 기본 필터가 제외하는 overlay layer까지 포함한다.
- `--exclude-material`: 내비게이션 surface에서 foliage 같은 재질을 제거한다.
- `--material-remap`: 소스 재질명을 runtime texture 경로로 바꾼다.
- `--scale`: source unit을 runtime unit에 맞춘다.

스킨드 모델의 변환 순서가 중요한 이유는 다음과 같다.

```text
1. .wskel을 먼저 작성해 bone 이름 -> 고정 index 계약을 만든다.
2. .wmesh가 같은 index를 vertex bone index에 기록한다.
3. .wanim이 같은 skeleton hash를 trailer에 기록한다.
4. runtime이 mesh·skeleton·animation 조합이 맞는지 확인한다.
```

즉, 이름이 같은 파일을 우연히 한 폴더에 넣는 방식이 아니라, bone 순서와 hash로 묶는 계약이다.

### 2.2 map은 왜 두 벌로 cook하는가

현재 map 변환은 하나의 GLB에서 두 종류의 `.wmesh`를 만든다.

| 산출물 | 목적 | 현재 파일 크기 |
|---|---|---:|
| `sr_base_flip.wmesh` | 눈에 보이는 visual map | `42,126,580B` (`40.175MiB`) |
| `sr_base_flip_surface.wmesh` | 높이·walkable surface 계산 | `21,131,192B` (`20.152MiB`) |

surface mesh에서는 foliage material을 제외한다. 나무·풀 같은 시각 요소가 이동 가능한 지면 높이에 섞이면 안 되기 때문이다.

이것은 “한 데이터를 두 번 낭비해서 저장”한 것이 아니라, 렌더링과 내비게이션이 서로 다른 데이터 요구를 갖는다는 것을 cook 단계에서 분리한 사례다.

---

## 3. `.w*` 포맷은 무엇을 저장하는가

### 3.1 모든 파일 앞의 16-byte 공통 header

모든 `.w*` 파일은 `WintersFileHeader`로 시작한다.

| 필드 | 의미 |
|---|---|
| `magic[4]` | `WINT`인지 확인 |
| `version_major` | 호환되지 않는 큰 변경 구분 |
| `version_minor` | 작은 버전 변화용 슬롯 |
| `flags` | LZ4/SHA256 예약 flag |
| `content_size` | 뒤 payload의 byte 수 |

`#pragma pack(1)`과 `static_assert(sizeof(...) == 16)`으로 파일 레이아웃을 고정한다.

현재 loader의 실제 지원 범위는 좁다.

- `version_major == 1`만 허용한다.
- `flags == WF_NONE`만 허용한다.
- LZ4와 SHA256 flag는 이름만 예약돼 있고 구현되지 않았다.
- `version_minor`별 migration 분기는 없다.

따라서 “버전 필드가 없다”는 말은 틀리다. 정확한 평가는 **버전 필드는 있지만 minor migration과 압축·content hash 정책이 아직 없다**이다.

### 3.2 `.wmesh`

`.wmesh`는 draw에 직접 필요한 geometry를 저장한다.

- mesh metadata
- submesh table
- interleaved vertex blob
- 16-bit 또는 32-bit index blob
- bone table
- submesh bounds

주요 고정 크기는 다음과 같다.

| 구조체 | 크기 |
|---|---:|
| `MeshMetaHeader` | `36B` |
| `SubMeshDesc` | `48B` |
| `BoneEntry` | `128B` |
| `SubMeshBounds` | `40B` |
| `VertexStatic` | `48B` |
| `VertexSkinned` | `76B` |

스킨드 정점은 최대 네 개 bone index와 네 개 weight를 저장한다. converter도 정점마다 네 슬롯만 기록한다.

전체 vertex가 65,535개 이하라면 index를 16-bit로 저장하고, 그보다 크면 32-bit를 사용한다. 다만 현재 `CMesh`의 RHI buffer 생성에서는 16-bit index를 다시 32-bit로 확장한다. 디스크 절약과 GPU/RHI 경로의 실제 메모리 형태를 구분해야 한다.

### 3.3 `.wskel`

`.wskel`은 뼈대 계층과 rest transform을 저장한다.

| 구조체 | 크기 |
|---|---:|
| `SkelMetaHeader` | `32B` |
| `BoneNode` | `256B` |
| `GlobalRootMatrix` | `128B` |
| `SocketEntry` | `128B` |

현재 loader 상한은 bone `1,024개`, socket `256개`다. `WMeshWriter`도 skeleton map이 `1,024`를 넘으면 실패한다.

### 3.4 `.wanim`

`.wanim`은 애니메이션 하나의 channel과 key를 저장한다.

| 구조체 | 크기 |
|---|---:|
| `AnimMetaHeader` | `32B` |
| `AnimChannel` | `40B` |
| `VectorKey` | `16B` |
| `QuatKey` | `20B` |
| `AnimEvent` | `32B` |

loader는 channel 최대 `1,024개`, 전체 key 최대 `1,000,000개`, `ticks_per_second > 0`을 확인한다. 각 channel의 position/rotation/scale span이 key block 안에 들어오는지도 검사한다.

파일 끝의 `WAnimTrailer::skel_hash`가 예상 skeleton hash와 다르면 animation을 거절한다. 이것이 “A 캐릭터 animation을 B skeleton에 잘못 붙이는” 사고를 막는 핵심 가드다.

현재 `AnimEvent` byte 영역은 읽어서 runtime event로 복원하지 않고 건너뛴다. 포맷 슬롯이 존재하는 것과 기능이 소비되는 것은 다르다.

### 3.5 `.wmat`

`.wmat`은 submesh material index와 diffuse texture path를 저장한다.

`MaterialEntry`는 `596B`이고 내부에 `wchar_t` 경로가 들어간다. 현재 Windows x64에서는 단순하고 빠르지만, cross-platform wire format으로는 endianness·문자 폭·ABI 독립성이 부족하다.

---

## 4. loader는 파일을 어디까지 믿지 않는가

런타임 파일은 내부 파일이라도 손상되거나 구버전일 수 있다. 따라서 loader는 신뢰 경계다.

현재 구현된 주요 방어는 다음과 같다.

| 검사 | 예 |
|---|---|
| 공통 header | `WINT`, major 1, `WF_NONE`, payload size |
| payload magic | `WMSH`, `WSKL`, `WANM`, `WMAT` |
| 상한선 | vertex 1천만, submesh 2,048, bone 1,024 |
| stride 정합성 | index 2/4B, vertex static 48B/skinned 76B |
| flag 교차 검사 | bone flag와 skinned stride 일치 |
| EOF 방어 | `CBinaryReader`의 `ReadBytes/Skip` 범위 검사 |
| animation span | offset+count가 key block 안인지 검사 |
| skeleton 호환 | `.wanim` trailer hash 비교 |

하지만 “손상된 파일로는 절대 문제가 생기지 않는다”라고 말하면 안 된다.

현재 `.wmesh` loader에는 다음 보강점이 남아 있다.

- `content_size` 이하인지만 확인한 뒤 mesh payload 전용 sub-reader가 아니라 전체 file reader를 계속 사용한다.
- submesh의 vertex/index offset과 count가 전체 blob 범위와 맞는지 교차 검증하지 않는다.
- bone parent는 상한만 검사하고 `-1`보다 작은 음수는 명시적으로 거절하지 않는다.
- payload 뒤 trailing byte와 정확한 `content_size` 일치를 강제하지 않는다.
- 공통 SHA256/content hash가 구현되지 않았다.

따라서 정확한 표현은 다음이다.

> magic·버전·상한·stride·EOF·animation span·skeleton hash 검증을 구현해 주요 malformed input을 실패로 바꿨지만, `.wmesh` offset 교차 검증과 content hash까지 포함한 완전한 hostile-input parser는 아직 아니다.

---

## 5. “zero-copy”를 정확히 이해하기

기존 문서의 “zero-copy GPU 업로드”는 너무 넓은 표현이다.

실제 disk load 경로는 다음과 같다.

```text
디스크 파일
  -> std::ifstream으로 std::vector<uint8_t> 전체 복사
  -> header/table은 작은 구조체/vector로 복사
  -> vertex/index는 같은 vector 내부를 pointer로 가리킴
  -> D3D/RHI CreateBuffer가 GPU resource로 다시 복사
```

복사를 피한 부분은 **파일 blob에서 별도 CPU vertex/index vector로 다시 풀어 쓰는 과정**이다.

```text
피한 복사:
file blob -> ParsedVertex[] / ParsedIndex[] 재구성

여전히 있는 복사:
disk -> RAM vector
RAM blob -> GPU buffer
16-bit index -> 32-bit RHI staging 변환
```

또한 `mmap`도 아니다. `m_vRawFile`이라는 이름과 주석에 mmap 흔적이 있지만, 현재 코드는 `std::ifstream`으로 파일 전체를 vector에 읽는다.

면접에서는 다음 표현이 가장 안전하다.

> `.wmesh`를 파일 전체 blob으로 읽은 뒤 vertex/index 구간을 별도 CPU 배열로 역직렬화하지 않고 blob 내부 pointer view로 사용했습니다. 디스크 읽기와 GPU buffer 생성 복사는 존재하므로, 이를 disk-to-GPU zero-copy라고 부르지는 않습니다.

`LoadFromMemory`에는 추가 수명 주의점도 있다. disk load는 `m_vRawFile`이 pointer view의 수명을 소유하지만, 외부 memory overload는 caller가 원본 메모리를 계속 살려 둬야 한다.

---

## 6. runtime `CModel`은 실제로 어떻게 만들어지는가

현재 `CModel::LoadModel`의 실제 흐름은 다음과 같다.

```text
요청 path가 .fbx/.glb여도 확장자를 .wmesh로 교체
  -> native DX11 device 확인
  -> .wmesh load
  -> bone data가 있으면 .wskel load + bone count/name 정합성 확인
  -> .wmat load, texture 생성
  -> static이면 combined mesh, skinned면 submesh별 CMesh 생성
  -> anims/*.wanim을 이름순으로 load + skel hash 확인
  -> CSkeleton + CAnimator 구성
```

중요한 현재 상태는 세 가지다.

### 6.1 정상 LoL 모델 경로는 cooked-only다

`CModel`은 요청 확장자를 `.wmesh`로 바꾸고 cooked file이 없으면 실패한다. 정상 LoL runtime path에서 FBX를 Assimp로 즉석 import하는 fallback은 없다.

다만 일부 Elden 정적 에셋은 `.wskel`이 없을 때 static combined로 내리는 제한된 fallback이 있다. 이것을 모든 모델의 일반 fallback이라고 확대하면 안 된다.

### 6.2 runtime import 호출은 없지만 Assimp binary 분리는 미완성이다

현재 normal `CModel` load path는 Assimp importer를 호출하지 않는다. 그러나 `Engine.vcxproj` 자체가 아직 다음을 포함한다.

- Assimp include/lib path
- Debug/Release Assimp library 링크
- `WMeshWriter/WMaterialWriter/WSkelWriter/WAnimWriter` compile item

즉, **런타임 파싱 비용은 경로에서 제거했지만 Engine binary의 build/link 의존성까지 tool 전용으로 완전히 분리하지는 못했다.**

### 6.3 resource path는 아직 DX11에 묶여 있다

`CModel`, `CMesh`, `CTexture`는 시작 시 `GetNativeDX11Device`가 없으면 실패한다. `CMesh`는 legacy DX11 buffer와 RHI buffer를 둘 다 만들지만, native DX11 resource 생성이 선행 조건이다. `CTexture`도 DirectXTK WIC/DDS DX11 loader와 immediate context를 사용한다.

따라서 RHI와 DX12 device가 존재해도 model/resource pipeline은 완전히 backend-neutral하지 않다. 이 지점은 Renderer 도메인의 DX12 미완성 경계와 직접 연결된다.

---

## 7. `CResourceCache`는 무엇을 해결하는가

같은 texture/model을 여러 entity가 쓴다고 매번 파일과 GPU resource를 새로 만들면 메모리와 load time이 낭비된다.

현재 cache는 path를 slash·lowercase 기준으로 정규화해 같은 자원을 합친다.

| 종류 | cache 소유 | 호출자에게 반환 | 의미 |
|---|---|---|---|
| Texture | `unique_ptr<CTexture>` | raw pointer | cache가 lifetime owner |
| Model | `shared_ptr<CModel>` | `shared_ptr` | cache와 renderer/component가 공유 |

texture cache key에는 필요한 경우 color-space suffix도 붙는다. 같은 파일이라도 shader-local sRGB와 ignore-sRGB 해석이 다르면 별도 resource로 취급해야 하기 때문이다.

mutex가 있어 map access 자체는 동시 호출로부터 보호된다. 그러나 mutex를 file load와 GPU resource 생성이 끝날 때까지 잡고 있으므로 다음 한계가 있다.

- 서로 다른 모델 load도 cache mutex에서 직렬화된다.
- `pYield`로 message를 pump하는 동안에도 lock이 유지된다.
- thread-safe map이라고 해서 parallel loader는 아니다.
- callback이 다시 cache에 진입하면 reentrancy 위험이 있다.

수명도 현재는 전역에 가깝다.

- `CResourceCache::Clear()`는 `CEngineApp` shutdown에서 호출된다.
- scene 전환 시 불리는 `CGameInstance::Clear_Resources`는 현재 빈 확장 지점이다.
- scene별 eviction, reference budget, LRU, streaming unload는 없다.

그래서 raw texture pointer가 당장 dangling이 되지 않는 이유는 “raw pointer가 안전해서”가 아니라 cache가 거의 device lifetime 동안 owner이기 때문이다. scene unload를 도입하면 이 계약도 함께 바꿔야 한다.

---

## 8. texture loading의 현재 특징

`CTexture`는 DX11 DirectXTK를 사용한다.

- DDS는 `DDSTextureLoader`, 일반 image는 WIC loader를 사용한다.
- world tiling은 anisotropic `Wrap`, UI/decal은 linear `Clamp` sampler를 사용한다.
- shader가 sRGB를 직접 처리하는 경로는 loader의 sRGB 자동 해석을 끈다.
- WIC 1-mip texture는 첫 `Bind` 때 full mip resource로 교체하고 `GenerateMips`를 호출한다.

첫 Bind lazy mip은 startup load 비용을 뒤로 미룬다. 장점은 쓰지 않는 texture의 mip을 만들지 않는 것이고, 비용은 처음 보이는 프레임에 GPU resource 재생성과 `GenerateMips`가 나타날 수 있다는 것이다.

“lazy라서 무조건 빠르다”가 아니라 **비용의 시점을 바꾼 정책**이다. 실제 채택 여부는 첫 표시 hitch와 전체 startup time을 함께 측정해야 한다.

---

## 9. 현재 loading 병렬화는 어디까지 되었는가

이 부분은 JobSystem 도메인과 직접 연결된다.

### 9.1 InGame loading은 한 worker와 메인 단계 큐로 나뉜다

`CLoader`는 InGame 진입 때 두 경로를 동시에 준비한다.

```text
JobSystem worker
  -> map surface .wmesh 읽기
  -> 모든 정점을 world 좌표로 변환
  -> triangle을 512 x 512 surface grid에 rasterize
  -> prepared sampler 게시

Main thread, TickMainThreadLoad
  -> FX directory
  -> roster champion model/texture/portrait
  -> 구조물 6종
  -> jungle visual 11종
  -> minion team 2 x type 5
  -> ambient/FX mesh/map texture
  -> map GPU model
  -> minion visual
```

main queue는 중복 path를 `unordered_set`으로 제거하고 한 tick에 한 `LoadStep`을 처리한다. roster fingerprint가 중간에 바뀌면 required asset queue를 다시 만든다. map GPU model은 CPU surface worker가 끝나고 sampler가 ready인 뒤에 진행한다.

### 9.2 왜 map surface는 worker job으로 의미가 있는가

이 job은 작은 함수 하나가 아니다.

- 현재 기본 surface file은 `20.152MiB`다.
- 전체 vertex를 순회해 world transform을 적용한다.
- 모든 triangle을 읽어 `512 x 512 = 262,144` cell grid에 rasterize한다.
- cancellation도 vertex/index 약 4,096개 단위로 확인한다.

따라서 job 제출·atomic·worker wake 같은 고정비보다 계산량이 충분히 클 가능성이 높은 coarse-grained workload다. 작은 ECS system 두 개를 job으로 쪼갰을 때와 성격이 다르다.

```text
좋은 병렬화 후보:
20MiB parse + 전체 vertex transform + 전체 triangle rasterize

나쁜 병렬화 후보:
수십 microsecond짜리 작은 resource lookup을 asset마다 job으로 제출
```

### 9.3 왜 GPU resource 생성은 worker로 보내지 않았는가

현재 model/texture 생성은 native DX11 device와 immediate context, cache ownership에 묶여 있다. 특히 lazy mip은 render thread의 first Bind에서 immediate context를 쓴다.

그래서 현재 구조는 다음 원칙을 따른 1차 분리다.

```text
worker: file parse, CPU transform, CPU grid build
main/render owner: DX11 model/texture/GPU resource 생성
```

이 방향 자체는 맞다. 다만 완성형 streaming은 아니다.

- async file IO queue가 없다.
- decode worker pool과 priority queue가 없다.
- GPU upload queue가 없다.
- frame당 upload job/byte/ms budget이 없다.
- 한 `LoadStep`이 매우 크면 그 tick은 여전히 오래 걸릴 수 있다.
- cache mutex가 full load 동안 유지돼 parallel resource load를 막는다.

즉, “비동기 로딩 시스템 완성”이 아니라 **map의 큰 CPU workload를 worker로 분리하고 GPU owner 작업을 main step으로 점진 처리한 상태**다.

---

## 10. 수치를 정확히 읽는 법

### 10.1 과거의 `27종 FAIL 0`

`27종 FAIL 0`은 2026-04-24 세션에서 기록된 당시 batch 범위다.

```text
챔피언 5 + 맵 1 + 구조물 6 + 정글 7 + 미니언 8 = 27
```

이 수치는 과거 실제 변환 실적의 증거다. 하지만 현재 script 범위는 챔피언 17종, 더 많은 jungle/FX/legacy tree로 커졌으므로 `27`을 현재 전체 에셋 수라고 말하면 안 된다.

더 중요한 현재 결함이 있다.

- `maps` mode는 `FAIL > 0`이면 exit code 1을 반환한다.
- `minions` mode는 FAIL을 출력한 뒤에도 무조건 exit code 0이다.
- default/champions 최종 경로도 FAIL을 출력한 뒤 무조건 exit code 0이다.
- `OK`는 실제 재변환한 건만 증가하고 `UP-TO-DATE`는 포함하지 않는다.

따라서 지금 script의 process exit code만 보고 “현재 전수 FAIL 0”을 증명할 수 없다. 재현 가능한 이력서 gate로 쓰려면 실패 코드와 manifest/report부터 고쳐야 한다.

### 10.2 현재 workspace의 cooked 산출물 인벤토리

2026-07-19 읽기 전용 파일 집계는 다음과 같다.

| 확장자 | 파일 수 | 총 byte | 총 MiB |
|---|---:|---:|---:|
| `.wmesh` | `534` | `374,529,914` | `357.180` |
| `.wskel` | `63` | `2,003,280` | `1.910` |
| `.wanim` | `1,171` | `312,027,404` | `297.573` |
| `.wmat` | `534` | `3,712,784` | `3.541` |

이 숫자가 증명하는 것은 **현재 workspace에 그만큼의 cooked 파일이 존재한다**는 사실뿐이다.

다음을 증명하지는 않는다.

- 모든 파일이 loader validation을 통과한다.
- 모든 source보다 최신이다.
- 중복 파일이 없다.
- 모두 production runtime에서 참조된다.
- 현재 batch가 전부 성공했다.

### 10.3 Irelia `60MB -> 1.2MB`를 정확히 분해하기

현재 파일 기준 실제 byte는 다음과 같다.

| 항목 | 크기 |
|---|---:|
| source `irelia_fixed.fbx` | `60,002,668B` |
| geometry `.wmesh` | `1,248,418B` |
| skeleton `.wskel` | `38,320B` |
| material `.wmat` | `2,408B` |
| animations `68개` | `17,769,604B` |
| mesh+skel+mat | `1,289,146B` |
| mesh+skel+mat+animations | `19,058,750B` |

비교 결과는 다음과 같다.

| 비교 | 결과 | 해석 |
|---|---:|---|
| source / `.wmesh` | `48.063x` | geometry file만 비교 |
| source / core(mesh+skel+mat) | `46.545x` | animation 제외 |
| source / full cooked set | `3.148x` | animation 68개 포함, texture 제외 |
| geometry 감소율 | `97.919%` | source와 mesh-only 비교 |
| full cooked 감소율 | `68.237%` | source와 animation 포함 cooked 비교 |

따라서 가장 정직한 문장은 다음이다.

> Irelia source FBX `60,002,668B`에서 runtime geometry `.wmesh`를 `1,248,418B`로 줄여 geometry payload가 `48.1배` 작아졌고, skeleton·material·68개 animation까지 포함한 cooked 세트는 `19,058,750B`로 source 대비 `3.15배` 작았습니다. Texture는 비교에서 제외했습니다.

이것은 LZ4 같은 압축 알고리즘 성과가 아니다. 현재 flag는 `WF_NONE`이다. 불필요한 source 정보 제거, GPU용 고정 레이아웃 재패킹, skeleton/animation 분리의 결과다.

### 10.4 `17.8ms -> 9ms`는 asset format 성과가 아니다

과거 Debug `17.8ms -> 9ms` 회복은 주로 다음 변경의 합산 결과였다.

- 중복 `Update/Render` 호출 제거
- 정적 entity의 animation update skip

`.wmesh` 도입과 같은 시기였다는 이유만으로 asset loader speedup으로 귀속하면 안 된다. 현재 자료에는 FBX runtime load와 `.wmesh` load를 같은 조건에서 격리 비교한 load-time benchmark가 없다.

따라서 asset pipeline의 현재 안전한 수치는 파일 크기·파일 수·format limit·과거 batch 결과다. load time 개선 수치는 별도 측정 전까지 주장하지 않는다.

---

## 11. 현재 구현 상태 지도

| 영역 | 현재 상태 | 완료라고 말할 수 있는 것 | 아직 말하면 안 되는 것 |
|---|---|---|---|
| 오프라인 converter | 실제 사용 | mesh/skel/anim/material/info CLI와 batch 존재 | fully isolated toolchain |
| runtime cooked path | LoL 기본 | `CModel`이 `.wmesh` 등 custom loader 사용 | Engine binary의 Assimp 의존 완전 제거 |
| format layout | 구현 | 16B header, pack(1), static size, major version | cross-platform portable schema |
| validation | 일부 강함 | magic/major/flags/size/상한/stride/span/hash | hostile input 완전 안전 |
| geometry parse | pointer view | 별도 CPU vertex/index 역직렬화 제거 | disk-to-GPU zero-copy |
| skeleton compatibility | 구현 | `.wanim` skeleton hash mismatch 거절 | general content-addressed asset graph |
| cache | 구현 | normalized path dedup, texture/model 공유 | scene eviction/LRU/streaming budget |
| InGame loader | 부분 분리 | map CPU worker + main GPU step queue | 완전 async streaming |
| resource backend | 이행 중 | DX11 resource와 일부 RHI buffer 동시 생성 | DX12-only model/texture load |
| batch validation | 과거 실적 | 2026-04 당시 27종 FAIL 0 기록 | 현재 전체가 exit code로 증명됨 |
| current inventory | 존재 확인 | 534 wmesh, 1,171 wanim 등 파일 집계 | 전부 valid/fresh/referenced |

---

## 12. 완성도를 높이는 실행 계획

지금은 계획만 세우고 구현·빌드·runtime 검증은 하지 않는다.

### 단계 1. 숫자를 믿을 수 있는 cook gate로 만들기

- 모든 mode에서 `FAIL > 0`이면 non-zero exit code를 반환한다.
- `converted/up-to-date/skipped/failed`를 분리 집계한다.
- source path, source hash, converter version/hash, output list·size·hash를 manifest에 기록한다.
- batch 종료 시 machine-readable JSON report를 만든다.
- missing/stale/orphan output을 별도 실패로 분류한다.

성공 기준:

```text
같은 revision에서 one-command cook audit
-> exit code 0
-> failed 0
-> stale 0
-> loader-invalid 0
-> manifest와 실제 output 일치
```

### 단계 2. parser 신뢰 경계를 닫기

- `.wmesh`를 `content_size` 제한 sub-reader로 파싱한다.
- 모든 submesh vertex/index span을 total blob과 교차 검증한다.
- parent index를 `-1 <= parent < bone_count`로 검증한다.
- overflow-safe multiplication/addition helper를 공통화한다.
- trailing byte 허용 정책을 명시한다.
- truncated/oversized/invalid-offset fuzz corpus를 loader test로 고정한다.
- 지원하지 않는 flags/minor version의 실패 메시지를 구조화한다.

### 단계 3. tool/runtime binary 경계를 실제로 분리한다

- Assimp writer 구현을 Engine runtime project에서 converter/tool library로 이동한다.
- Engine runtime vcxproj에서 Assimp include/lib/dependency를 제거한다.
- loader와 format POD만 runtime Engine에 남긴다.
- converter와 runtime이 동일 format header를 공유하도록 단방향 계약을 유지한다.

성공 기준:

```text
Engine/Client/Server Release link dependency에 Assimp 0
Converter만 Assimp link
기존 cooked asset runtime load parity 유지
```

### 단계 4. resource 생성의 RHI 중립성을 닫기

- `CModel/CMesh/CTexture`의 native DX11 선행 조건을 제거한다.
- CPU decoded/staging data와 backend GPU resource 생성 단계를 분리한다.
- legacy DX11 buffer와 RHI buffer 이중 생성을 한 owner path로 통합한다.
- texture decode와 sampler description을 backend-neutral data로 만든다.
- DX11/DX12 동일 cooked asset load 결과를 strict backend identity와 screenshot으로 검증한다.

### 단계 5. async streaming을 coarse-grained pipeline으로 만든다

```text
Request
 -> priority queue
 -> async file read
 -> decode/validate worker
 -> CPU-ready resource
 -> render-owner GPU upload queue
 -> ready handle publish
```

필수 정책:

- request priority: player/near combat/map critical > nearby > cosmetic/far
- cancellation과 scene generation
- 동일 key 요청 coalescing
- cache lock 밖에서 IO/decode
- frame당 upload job 수·byte 수·blocking ms 예산
- required asset failure와 optional fallback 분리
- first-use lazy mip hitch 계측

JobSystem에는 파일 하나당 아주 작은 job을 무작정 넣지 않는다. map parse, texture decode batch, animation block decode처럼 고정비를 넘는 coarse workload만 worker로 보낸다.

### 단계 6. Release/Debug 검증 행렬을 닫는다

향후 구현 시 필요한 gate는 다음과 같다.

| Gate | Debug | Release |
|---|---|---|
| converter build | 필수 | 필수 |
| Engine/Client build | 필수 | 필수 |
| full cook audit | 필수 | 필수 |
| loader corpus/fuzz regression | 필수 | 필수 |
| DX11 required-asset smoke | 필수 | 필수 |
| DX12 strict backend smoke | 필수 | 필수 |
| roster/map activation barrier | 필수 | 필수 |
| memory/cache count report | 진단 중심 | 성능 기준 |
| loading median/p95/max | 참고 | 채택 기준 |
| main-thread max stall | 참고 | 채택 기준 |
| GPU upload bytes/jobs/ms | 진단 | budget gate |

Release 성능 측정에는 최소 다음 counter가 필요하다.

- file read bytes/ms
- parse/decode worker ms
- main/render upload ms
- largest single load step ms
- cache hit/miss/coalesced request
- resident CPU/GPU bytes
- evicted/cancelled/failed count
- scene activation wait ms

---

## 13. 이력서 문장으로 환전하기

### 13.1 현재 당장 쓸 수 있는 가장 안전한 버전

> Assimp 기반 오프라인 CLI converter와 16-byte versioned header를 갖는 `.wmesh/.wskel/.wanim/.wmat` 포맷을 구현해 runtime model 경로에서 FBX import·후처리를 제거했습니다. 고정 POD 레이아웃, vertex `1,000만`·submesh `2,048`·bone `1,024` 상한, animation span 및 skeleton hash 검증을 적용했고, Irelia 기준 geometry payload를 `60,002,668B -> 1,248,418B(48.1배 감소)`, 68개 animation을 포함한 전체 cooked 세트를 `19,058,750B(3.15배 감소)`로 구성했습니다.

### 13.2 pipeline과 병렬 loading 중심 버전

> 스킨드 asset을 skeleton→mesh→animation 순서로 cook해 bone index와 skeleton hash를 고정하고, normalized-path resource cache와 roster 기반 required-asset preload barrier를 구축했습니다. InGame loading에서는 `20.152MiB` map surface의 vertex 변환·triangle rasterization·`512x512` grid 생성을 JobSystem worker로 분리하고, DX11 GPU resource 생성은 main-thread 단계 큐에 남겨 CPU 작업과 GPU owner 경계를 분리했습니다.

### 13.3 과거 변환 실적까지 넣는 버전

> 2026-04 batch 범위의 FBX/GLB `27종`을 자체 `.w*` 포맷으로 변환해 당시 FAIL `0`을 기록했습니다. 이후 현재 workspace에는 `.wmesh 534개`, `.wanim 1,171개`까지 cooked 산출물이 확장됐으며, 이 수치는 존재 인벤토리로만 관리하고 최신 전수 유효성은 manifest/exit-code gate 보강 전까지 별도 주장하지 않습니다.

### 13.4 한 문장 압축형

> Assimp 오프라인 converter와 versioned `.w*` binary, bounded loader·skeleton hash·resource cache를 구현해 runtime FBX 파싱을 cooked path로 전환하고, Irelia geometry를 `48.1배`, animation 포함 전체 cooked 세트를 `3.15배` 작게 구성했으며, `20.152MiB` map surface CPU build를 JobSystem worker로 분리했습니다.

### 13.5 아직 쓰면 안 되는 문장

- “60MB 모델 전체를 1.2MB로 50배 압축”
- “LZ4로 50배 압축”
- “disk-to-GPU 완전 zero-copy”
- “runtime/Engine에서 Assimp 의존성 완전 제거”
- “현재 전체 에셋 전수 변환 FAIL 0”
- “현재 534개 wmesh가 모두 최신·유효”
- “자체 포맷으로 frame time 17.8ms에서 9ms 개선”
- “완전한 async streaming과 background GPU upload 구현”
- “DX11/DX12 공통 resource pipeline 완성”
- “malformed asset은 어떤 경우에도 안전”

---

## 14. 면접에서 30초·2분으로 답하기

### 14.1 30초 답변

> FBX는 저작용 교환 포맷이라 실행 때마다 import와 후처리를 반복하지 않도록 Assimp CLI converter에서 `.wmesh/.wskel/.wanim/.wmat`으로 cook했습니다. runtime은 16-byte versioned header와 고정 POD layout, 개수 상한, animation span, skeleton hash를 검증한 뒤 geometry blob을 별도 CPU 배열로 다시 풀지 않고 GPU buffer source로 씁니다. Irelia는 geometry만 보면 60,002,668B에서 1,248,418B로 48.1배 작고, 68개 animation까지 포함하면 19,058,750B로 3.15배 작습니다. 완전 zero-copy나 완전 async streaming이라고는 표현하지 않습니다.

### 14.2 2분 답변

> 파이프라인을 source, cooked asset, runtime resource로 나눴습니다. source FBX/GLB는 converter에서 삼각형화, 좌표계 변환, normal/tangent 생성, bone influence 제한, 중복 정점 병합을 하고, skeleton을 먼저 써서 고정 bone index를 만든 다음 mesh와 animation을 그 계약에 맞춥니다. animation 파일 끝에는 skeleton hash를 넣어 다른 캐릭터 뼈대와 잘못 결합되면 runtime에서 거절합니다.
>
> 모든 파일에는 16-byte `WINT` header가 있고 major version, flags, payload size를 검사합니다. `.wmesh`는 static 48B, skinned 76B 정점 layout을 `static_assert`로 고정하고 vertex 1천만, submesh 2,048, bone 1,024 같은 상한을 둡니다. 파일은 vector로 한 번 읽고 vertex/index는 그 blob 내부 pointer view를 사용하므로 별도 CPU 역직렬화는 피하지만, disk read와 GPU upload 복사는 있으므로 disk-to-GPU zero-copy는 아닙니다.
>
> runtime cache는 정규화된 path로 texture와 model을 dedup합니다. InGame 진입에서는 roster에 필요한 자원을 중복 제거해 main-thread step queue로 prewarm하고, 20.152MiB map surface의 vertex transform과 triangle rasterization, 512x512 grid build만 JobSystem worker로 분리했습니다. GPU resource는 native DX11과 immediate context 소유권 때문에 main thread에 남아 있습니다. 따라서 현재 완성도는 cooked runtime path와 CPU/GPU 책임 분리까지이고, 다음 단계는 Assimp tool binary 분리, parser offset 검증, reliable cook manifest, RHI-neutral resource creation, upload budget 기반 async streaming입니다.

---

## 15. 스스로 답해야 하는 확인 문제

다음 질문에 코드를 보지 않고 답할 수 있으면 이 도메인의 1차 이해가 끝난다.

1. source asset, cooked asset, runtime resource의 차이를 각각 한 문장으로 설명할 수 있는가?
2. FBX를 runtime에서 직접 읽는 대신 cook하는 목적 네 가지를 말할 수 있는가?
3. 왜 skeleton을 mesh보다 먼저 변환하는가?
4. `.wmesh`, `.wskel`, `.wanim`, `.wmat`이 각각 무엇을 소유하는가?
5. 공통 header 16B에는 어떤 정보가 있고, 현재 실제 지원되지 않는 flag는 무엇인가?
6. `48B`와 `76B` 정점은 무엇이 다른가?
7. animation의 skeleton hash가 막는 실제 사고는 무엇인가?
8. Winters의 “zero-copy parsing”에서 피한 복사와 남은 복사는 각각 무엇인가?
9. normal runtime path에서 Assimp import를 안 하는데도 “Assimp 완전 제거”라고 말할 수 없는 이유는 무엇인가?
10. `CResourceCache`의 texture raw pointer가 현재 살아 있는 이유는 무엇이며 scene eviction이 생기면 무엇이 바뀌어야 하는가?
11. cache에 mutex가 있는데도 parallel loader라고 부를 수 없는 이유는 무엇인가?
12. map surface worker job은 작은 ECS system job과 비교해 왜 손익분기점을 넘기 쉬운가?
13. 현재 loading이 완전 async streaming이 아닌 이유를 세 가지 말할 수 있는가?
14. `27종 FAIL 0`은 언제의 어떤 범위이며, 왜 현재 전수 상태와 같지 않은가?
15. `60MB -> 1.2MB`와 `60MB -> 19.1MB`는 각각 어떤 분모·분자를 비교하는가?
16. 왜 이 크기 감소를 LZ4 압축률이라고 부르면 안 되는가?
17. `17.8ms -> 9ms`를 asset format 성과로 쓰면 안 되는 이유는 무엇인가?
18. 현재 workspace의 534개 `.wmesh`가 증명하는 것과 증명하지 않는 것은 무엇인가?
19. resource path가 아직 DX11에 묶여 있다는 코드상 증거는 무엇인가?
20. 완성형 streaming에서 worker와 render-owner thread는 각각 어떤 단계를 맡아야 하는가?

---

## 16. 코드·수치 근거 지도

| 주제 | 근거 |
|---|---|
| converter command/Assimp flags | `Engine/Private/Tools/AssetConverter/main.cpp` |
| mesh cook, 4 influence, 1,024 bone, 16/32-bit index | `Engine/Private/AssetFormat/Mesh/WMeshWriter.cpp` |
| common 16B header/version/flags | `Engine/Public/AssetFormat/Common/WintersFileHeader.h` |
| `.wmesh` layout | `Engine/Public/AssetFormat/Mesh/WMeshFormat.h` |
| skeleton/animation/material layout | `Engine/Public/AssetFormat/Anim/WSkelFormat.h`, `WAnimFormat.h`, `Engine/Public/AssetFormat/Material/WMaterialFormat.h` |
| file-to-vector read | `Engine/Private/AssetFormat/Common/BinaryReader.cpp` |
| `.wmesh` pointer view와 validation | `Engine/Private/AssetFormat/Mesh/WMeshLoader.cpp`, `.h` |
| skeleton/animation validation/hash | `Engine/Private/AssetFormat/Anim/WSkelLoader.cpp`, `WAnimLoader.cpp` |
| cooked-only model path/DX11 dependency | `Engine/Private/Resource/Model.cpp` |
| legacy+RHI mesh buffer | `Engine/Private/Resource/Mesh.cpp` |
| WIC/DDS/lazy mip | `Engine/Private/Resource/Texture.cpp` |
| path cache/lock/lifetime | `Engine/Private/Resource/ResourceCache.cpp`, `Engine/Private/Framework/CEngineApp.cpp`, `Engine/Private/GameInstance.cpp` |
| InGame load step/worker/barrier | `Client/Private/Scene/Loader.cpp` |
| map 512 grid build | `Engine/Private/Manager/Navigation/MapSurfaceSampler.cpp`, `.h` |
| map visual/surface path | `Client/Private/Data/Generated/LoLVisualDefinitions.generated.cpp` |
| batch scope/incremental/exit bug | `Tools/convert_all_assets.ps1` |
| Engine의 현재 Assimp 링크 | `Engine/Include/Engine.vcxproj` |
| 과거 27종 FAIL 0 | `.md/archive/SESSION_LOG_2026-04.md` |
| 현재 크기/개수 | `Client/Bin/Resource` 읽기 전용 2026-07-19 집계 |

