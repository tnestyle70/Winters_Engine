Session - Debug WFX 도구로 요네 W 방향/위치와 애쉬 피격 FX의 정체를 확정하고, 티버의 시각 크기만 현재 대비 1.4배로 조정할 준비를 한다.
좌표: 없음 · 축 C5 예상치-오차, C8 검증이 병목
관련: `.md/plan/2026-07-19_CHAMPION_WORLD_LEVEL_FX_MINIMAP_UI_TUNER_PLAN.md`, `.md/plan/2026-07-24_ITEM_HEALTH_FOUNTAIN_PENTAGON_MELEE_AI_PLAN.md`

# 2026-07-24 요네 W · 애쉬 피격 FX · 티버 시각 크기 조정 계획

## 1. 결정 기록

```text
문제·수치·제약: 요네 W 메시/데칼은 시전 방향으로 회전하지만 Entity anchor offset은 방향 회전을 하지 않는다. 애쉬 W/BA 피격 뒤 보이는 서리 이미지는 삭제한 Q 바닥 빌보드와 다른 WFX이며, 티버의 현재 Client 시각 스케일은 0.010이다.
직진 대안·실패: 요네 WFX의 위치 숫자만 한 방향에서 맞추면 다른 방향에서 월드축으로 밀린다. Ashe_FxPresets.cpp의 Q diffuse 빌보드만 삭제해도 `ba_hit.wfx`/`w_hit.wfx` 및 화살 trail 빌보드는 그대로 남는다. 티버의 GameSim Transform/충돌 반경을 키우면 시각 요구가 gameplay 판정 변경으로 번진다.
메커니즘: 요네 W를 짧은 world-space cue로 만들고 raw cast direction은 위치 회전에, -90도 asset-axis 보정은 WFX emitter 회전에 둔다. 애쉬는 authoritative ProjectileHit의 `pszHitCue`/`pszAttachedCue`와 네 WFX emitter를 분리해서 검증한다. 티버는 Client 전용 `kTibbersVisualScale`만 0.010→0.014로 바꾼다.
대조: GameSim 피해·사거리·충돌체·서버 이벤트는 변경하지 않는다. WFX 편집 결과는 Client presentation asset만 바꾸며, 실제 BA/W 피격 경로는 서버 ProjectileHit 이벤트를 한 번만 소비한다.
대가: 요네 W는 시전 도중 챔피언을 따라 움직이지 않는 world-space FX가 된다. 지속시간이 0.42~0.72초인 전방 베기라서 방향 일관성을 우선하며, 추종이 필요하다는 시각 증거가 나오면 전용 local-frame anchor 방향으로 재검토한다.
예산: 바닥 70%=cue routing·축 분리·수명/중복 검증·Client build, 천장 30%=사용자의 Debug WFX 색·크기·위치 확정.
```

## 2. 현재 코드 증거와 정체

| 관찰 대상 | 실제 생성원 | 현재 의미 |
|---|---|---|
| 요네 W 회전 | `Yone_FxPresets.cpp::SpawnSpiritCleave` | raw 시전 방향을 -90도 돌린 값을 cue forward로 전달한다. 메시·데칼 회전은 이 값을 따른다. |
| 요네 W 위치 | `w_spirit_cleave.wfx` + `FxAnchorResolver.h` | `anchor.offset`이 Entity 위치에 월드축으로 더해져 마우스 방향으로 돌지 않는다. |
| 애쉬 BA 비행 중 판 | `ba_arrow.wfx::ba_arrow_trail` | projectile에 붙는 Billboard다. Q diffuse 삭제와 무관하다. |
| 애쉬 W 비행 중 판 | `w_arrow.wfx::w_arrow_trail` | 각 Volley projectile에 붙는 Billboard다. |
| 애쉬 BA 피격 서리 | `ba_hit.wfx::ba_hit_frost` | `ProjectileVisualCatalog`의 `pszAttachedCue`로 대상에 붙어 생성되며 0.36초 뒤 `CFxSystem`이 삭제한다. 연속 피격이면 겹쳐 계속 보일 수 있다. |
| 애쉬 W 피격 서리 | `w_hit.wfx::w_hit_frost` | `pszHitCue`로 충돌 월드 위치에 생성되며 0.34초 뒤 삭제한다. |
| 삭제된 애쉬 빌보드 | `Ashe_FxPresets.cpp::SpawnQBuffActive`의 Q diffuse 블록 | 이미 삭제된 것은 Q 버프용 비-billboard 바닥판이다. 위 네 emitter와 다른 경로다. |
| 티버 크기 | `Minion_Manager.cpp::kTibbersVisualScale` | 네트워크/로컬 미니언 생성에서 0.010을 강제하며 일반 미니언 배율을 우회한다. |

애쉬 FX는 “삭제가 실패한 동일 빌보드”가 아니라 **서로 다른 다섯 번째 경로를 삭제하고 네 개의 projectile/hit emitter가 남아 있던 상태**다. `FxSystem.cpp`는 `fElapsed >= fLifetime`에서 Billboard entity를 파괴하므로 단일 BA 피격 FX가 무한 수명인 코드는 아니다. 실제로 오래 남는다면 연속 생성 중첩인지, 비행 trail인지, hit frost인지 Debug 캡처로 구분한다.

## 3. 범위와 확정 게이트

### 포함

- 요네 W의 방향 기준과 위치 기준을 분리한다.
- 애쉬 BA/W의 projectile trail과 hit frost를 각각 독립적으로 식별하고, 사용자가 확정한 emitter만 유지·수정·제거한다.
- 티버 시각 스케일을 `0.010f → 0.014f`로 변경한다.
- WFX JSON, 관련 정적 계약, Client Debug/Release build를 검증한다.

### 제외

- 요네 W 피해 판정, 범위, 보호막 산정
- 애쉬 W/BA 피해·둔화·projectile 판정
- 티버 collider, SpatialAgent radius, 공격 사거리
- 전역 `FxAnchorResolver` 동작 변경
- WFX Effect Tool UI 증축

### 실행 기준안과 사용자 미감 갱신

계획의 실행 기준안은 다음처럼 고정한다.

```text
1. 요네 W는 현재 화면상 유효 위치를 보존하는 5개 attach_offset을 정확한 초기값으로 사용한다.
2. 애쉬 BA/W의 화살 projectile trail은 유지한다.
3. 애쉬 BA/W가 맞은 뒤 생기는 ba_hit_frost/w_hit_frost reader만 끈다.
4. 티버 Client 시각 스케일은 0.014로 올린다.
```

사용자가 F7에서 “특정 hit frost는 유지” 또는 새로운 emitter 수치를 확정하면 구현 전에 해당 WFX/catalog/test 블록만 새 값으로 갱신하고 재비평한다. 현재 기준안 자체에는 미확정 구현값이 없다.

## 4. 반영해야 하는 코드

### 4-1. `C:/Users/user/Desktop/Winters/Client/Private/GameObject/Champion/Yone/Yone_FxPresets.cpp`

`SpawnSpiritCleave`의 기존 코드:

```cpp
void YoneFx::SpawnSpiritCleave(CWorld& world, Engine::CFxStaticMeshRenderer* pRenderer,
    EntityID caster, const Vec3& vOrigin, const Vec3& vForward)
{
    const Vec3 vVisualForward = WintersMath::RotateXZ(
        NormalizeForward(vForward),
        -WintersMath::kPi * 0.5f);
    PlayCue(world, kCueSpiritCleave,
        MakeCue(caster, pRenderer, vOrigin, vVisualForward));
}
```

아래로 교체:

```cpp
void YoneFx::SpawnSpiritCleave(CWorld& world, Engine::CFxStaticMeshRenderer* pRenderer,
    EntityID caster, const Vec3& vOrigin, const Vec3& vForward)
{
    (void)caster;
    const Vec3 vCastForward = NormalizeForward(vForward);
    PlayCue(world, kCueSpiritCleave,
        MakeCue(NULL_ENTITY, pRenderer, vOrigin, vCastForward));
}
```

의도:

- raw cast direction으로 `attach_offset`을 회전시킨다.
- 0.42~0.72초짜리 W 베기를 시전 순간의 월드 위치에 고정한다.
- FBX/texture 축 보정은 다음 WFX emitter가 소유하게 한다.

### 4-2. `C:/Users/user/Desktop/Winters/Data/LoL/FX/Champions/Yone/w_spirit_cleave.wfx`

구조 변경:

- 모든 emitter의 `anchor.type`을 `Entity`에서 `World`로 바꾸고 `fallback`을 WFX 도구의 정식 직렬화 문자열인 `WorldPosition`으로 맞춘다.
- `w_core_arc_mesh`, `w_glow_arc_mesh`, `w_hit_slash`의 `rotation.y`에 `+1.5708`을 둔다.
- `w_ground_sumi`의 `yaw`에 `+1.5708`을 둔다.
- `w_shield_pop`은 원형이므로 yaw 보정을 추가하지 않는다.
- `w_core_arc_mesh`의 구조 변경 초기값은 현재 실제 Entity anchor 위치를 보존하도록 `attach_offset.z`를 `2.4400`에서 `1.2000`으로 맞춘다.

주의: 기존 C++은 `RotateXZ(raw, -PI/2)`라고 쓰여 있지만 이 프로젝트의 XZ 회전식과 `YawFromDirectionXZ(atan2(x,z))` 조합에서는 최종 yaw가 `raw yaw + PI/2`가 된다. 따라서 같은 화면 방향을 WFX rotation/yaw로 옮길 때 부호는 `+1.5708`이어야 한다.

메시 emitter의 기존 공통 블록:

```json
"rotation": [0.0000, 0.0000, 0.0000],
```

아래로 교체:

```json
"rotation": [0.0000, 1.5708, 0.0000],
```

`w_ground_sumi`의 기존 yaw:

```json
"yaw": 0.0000,
```

아래로 교체:

```json
"yaw": 1.5708,
```

구조 변경 기준값:

| emitter | `attach_offset` 및 `anchor.offset` |
|---|---|
| `w_core_arc_mesh` | `[0.0000, 0.1400, 1.2000]` |
| `w_glow_arc_mesh` | `[0.0000, 0.1800, 1.2200]` |
| `w_ground_sumi` | `[0.0000, 0.0500, 1.5500]` |
| `w_hit_slash` | `[0.0000, 0.5000, 1.7000]` |
| `w_shield_pop` | `[0.0000, 0.9500, 0.0000]` |

다섯 emitter 각각의 기존 anchor type/fallback:

```json
"type": "Entity",
"fallback": "Entity"
```

아래 형태로 교체:

```json
"type": "World",
"fallback": "WorldPosition"
```

`w_core_arc_mesh`의 기존 위치:

```json
"attach_offset": [0.0000, 0.1400, 2.4400],
"offset": [0.0000, 0.1400, 1.2000],
```

아래로 교체:

```json
"attach_offset": [0.0000, 0.1400, 1.2000],
"offset": [0.0000, 0.1400, 1.2000],
```

나머지 네 emitter는 `attach_offset == anchor.offset`이 이미 위 표의 값이므로 숫자를 바꾸지 않는다. 구조 변경 후 runtime 최초 위치 소스는 `attach_offset`이고 World anchor는 그 최초 `vWorldPos`를 유지한다. scale/color/lifetime은 현재 파일 값을 그대로 유지한다.

### 4-3. `C:/Users/user/Desktop/Winters/Client/Private/GameObject/Projectile/ProjectileVisualCatalog.cpp`

애쉬 BA hit frost의 `pszAttachedCue`는 대상에 붙는 위치 의미일 뿐 무한 수명 의미가 아니다. `ba_hit.wfx`의 0.36초 lifetime은 그대로 적용된다. 기준안은 비행 trail을 유지하고 BA/W 피격 frost reader만 끊는다.

기존 코드:

```cpp
    constexpr ProjectileVisualDesc kAsheBasicAttackVisual{
        "Ashe.BA.Arrow", nullptr, "Ashe.BA.Hit", nullptr, nullptr, nullptr,
        -WintersMath::kPi * 0.5f
    };
```

아래로 교체:

```cpp
    constexpr ProjectileVisualDesc kAsheBasicAttackVisual{
        "Ashe.BA.Arrow", nullptr, nullptr, nullptr, nullptr, nullptr,
        -WintersMath::kPi * 0.5f
    };
```

애쉬 W의 기존 코드:

```cpp
    constexpr ProjectileVisualDesc kAsheVolleyArrowVisual{
        "Ashe.W.Arrow", "Ashe.W.Hit", nullptr, nullptr, nullptr, nullptr,
        -WintersMath::kPi * 0.5f
    };
```

아래로 교체:

```cpp
    constexpr ProjectileVisualDesc kAsheVolleyArrowVisual{
        "Ashe.W.Arrow", nullptr, nullptr, nullptr, nullptr, nullptr,
        -WintersMath::kPi * 0.5f
    };
```

### 4-4. 애쉬 Debug WFX 확정 대상

```text
C:/Users/user/Desktop/Winters/Data/LoL/FX/Champions/Ashe/ba_arrow.wfx
  - ba_arrow_trail: BA 비행 중 Billboard

C:/Users/user/Desktop/Winters/Data/LoL/FX/Champions/Ashe/w_arrow.wfx
  - w_arrow_trail: W 비행 중 Billboard

C:/Users/user/Desktop/Winters/Data/LoL/FX/Champions/Ashe/ba_hit.wfx
  - ba_hit_frost: BA 피격 Billboard

C:/Users/user/Desktop/Winters/Data/LoL/FX/Champions/Ashe/w_hit.wfx
  - w_hit_frost: W 피격 Billboard
```

기준안에서는 네 WFX 파일 자체를 삭제하거나 빈 cue로 만들지 않는다. `ProjectileVisualCatalog`의 BA/W hit reader만 `nullptr`로 끊어 normal runtime 피격 재생을 제거하고, `Ashe.BA.Arrow`/`Ashe.W.Arrow` spawn cue와 두 trail emitter는 유지한다. 사용자가 F7에서 특정 frost 유지나 수치 변경을 확정하면 그 저장본을 반영하기 전에 이 절과 4-6의 계약을 함께 갱신한다.

### 4-5. `C:/Users/user/Desktop/Winters/Client/Private/Manager/Minion_Manager.cpp`

기존 코드:

```cpp
    static constexpr f32_t kTibbersVisualScale = 0.01f;
```

아래로 교체:

```cpp
    static constexpr f32_t kTibbersVisualScale = 0.014f;
```

이 변경은 Client render scale만 바꾼다. `AnnieGameSim.cpp`의 `SpatialAgentComponent::radius`, `ColliderComponent`, 공격 거리 및 서버 Transform은 건드리지 않는다.

### 4-6. `C:/Users/user/Desktop/Winters/Tools/LoLData/Test-F4BalanceContracts.py`

현재 애쉬 W width/height `1.2` 고정 검사를 제거하고, Q diffuse 삭제·BA/W hit reader 제거·projectile trail 보존·티버 0.014를 다음처럼 검증한다.

기존 코드:

```python
    ashe_fx = (root /
        "Client/Private/GameObject/Champion/Ashe/Ashe_FxPresets.cpp").read_text(
            encoding="utf-8")
    require("kPathQDiffuseTex" not in ashe_fx,
            "opaque Ashe Q diffuse ground plane removed")
    ashe_w_hit = load_json(root / "Data/LoL/FX/Champions/Ashe/w_hit.wfx")
    require_close(ashe_w_hit["emitters"][0]["width"], 1.2, "Ashe W hit width")
    require_close(ashe_w_hit["emitters"][0]["height"], 1.2, "Ashe W hit height")
```

아래로 교체:

```python
    ashe_fx = (root /
        "Client/Private/GameObject/Champion/Ashe/Ashe_FxPresets.cpp").read_text(
            encoding="utf-8")
    require("kPathQDiffuseTex" not in ashe_fx,
            "opaque Ashe Q diffuse ground plane removed")

    projectile_visuals = (root /
        "Client/Private/GameObject/Projectile/ProjectileVisualCatalog.cpp").read_text(
            encoding="utf-8")
    require('"Ashe.BA.Arrow", nullptr, nullptr, nullptr, nullptr, nullptr' in
            projectile_visuals,
            "Ashe BA keeps projectile cue and removes hit frost reader")
    require('"Ashe.W.Arrow", nullptr, nullptr, nullptr, nullptr, nullptr' in
            projectile_visuals,
            "Ashe W keeps projectile cue and removes hit frost reader")

    ashe_ba_arrow = load_json(root / "Data/LoL/FX/Champions/Ashe/ba_arrow.wfx")
    ashe_w_arrow = load_json(root / "Data/LoL/FX/Champions/Ashe/w_arrow.wfx")
    require(any(row["name"] == "ba_arrow_trail"
                for row in ashe_ba_arrow["emitters"]),
            "Ashe BA projectile trail remains authored")
    require(any(row["name"] == "w_arrow_trail"
                for row in ashe_w_arrow["emitters"]),
            "Ashe W projectile trail remains authored")

    minion_manager = (root /
        "Client/Private/Manager/Minion_Manager.cpp").read_text(encoding="utf-8")
    require("kTibbersVisualScale = 0.014f" in minion_manager,
            "Tibbers client visual scale is 1.4x the previous 0.010")
```

요네 W에 대해서는 같은 위치에 다음 구조 계약을 추가한다.

```python
    yone_w = load_json(root / "Data/LoL/FX/Champions/Yone/w_spirit_cleave.wfx")
    yone_w_by_name = {row["name"]: row for row in yone_w["emitters"]}
    for emitter_name in (
            "w_core_arc_mesh",
            "w_glow_arc_mesh",
            "w_ground_sumi",
            "w_hit_slash",
            "w_shield_pop"):
        require(yone_w_by_name[emitter_name]["anchor"]["type"] == "World",
                f"Yone W {emitter_name} uses world anchor")
        require(yone_w_by_name[emitter_name]["anchor"]["fallback"] == "WorldPosition",
                f"Yone W {emitter_name} uses world-position fallback")
    for emitter_name in ("w_core_arc_mesh", "w_glow_arc_mesh", "w_hit_slash"):
        require_close(yone_w_by_name[emitter_name]["rotation"][1], 1.5708,
                      f"Yone W {emitter_name} asset yaw")
    require_close(yone_w_by_name["w_ground_sumi"]["yaw"], 1.5708,
                  "Yone W ground decal asset yaw")
    expected_yone_w_offsets = {
        "w_core_arc_mesh": [0.0, 0.14, 1.2],
        "w_glow_arc_mesh": [0.0, 0.18, 1.22],
        "w_ground_sumi": [0.0, 0.05, 1.55],
        "w_hit_slash": [0.0, 0.5, 1.7],
        "w_shield_pop": [0.0, 0.95, 0.0],
    }
    for emitter_name, expected_offset in expected_yone_w_offsets.items():
        actual_offset = yone_w_by_name[emitter_name]["attach_offset"]
        require(all(abs(actual - expected) <= 1.0e-4
                    for actual, expected in zip(actual_offset, expected_offset)),
                f"Yone W {emitter_name} cast-local offset")

    yone_fx = (root /
        "Client/Private/GameObject/Champion/Yone/Yone_FxPresets.cpp").read_text(
            encoding="utf-8")
    require("MakeCue(NULL_ENTITY, pRenderer, vOrigin, vCastForward)" in yone_fx,
            "Yone W uses world-space cue with raw cast direction")
    spirit_cleave_body = yone_fx.split(
        "void YoneFx::SpawnSpiritCleave", 1)[1].split(
        "void YoneFx::SpawnSoulOut", 1)[0]
    require("RotateXZ" not in spirit_cleave_body,
            "Yone W no longer rotates cast direction before offset placement")
```

## 5. Debug 확인 절차

### 5-1. 요네 W

1. Debug Client에서 F7로 `WFX Effect Tool`을 연다.
2. `Data/LoL/FX/Champions/Yone/w_spirit_cleave.wfx`를 Load한다.
3. `Preview Use Mouse Direction`을 켜고 `Attach Preview To Player`는 끈 뒤 북·동·남·서 네 방향을 각각 확인한다.
4. 구조 변경 전 F7 preview는 raw mouse direction을 쓰지만 실제 W는 C++에서 `RotateXZ(-PI/2)`를 추가한다. 따라서 구조 변경 전에는 emitter 구성·크기·색·대략적인 거리만 확정하고, preview와 실제 W의 최종 회전 일치를 주장하지 않는다.
5. 사용자가 저장한 WFX와 4-1의 C++ 변경을 함께 반영한 빌드에서 실제 W도 같은 네 방향으로 사용한다.
6. 다음 두 조건이 동시에 맞아야 한다.

```text
- 부채꼴 정면이 커서를 따른다.
- 챔피언과 이펙트 중심 사이 거리가 네 방향에서 동일하다.
```

한 방향에서만 맞춘 값은 확정하지 않는다. 60fps 영상에서 첫 visible frame의 중심점과 정면축을 비교한다.

F7에서 `+1.5708` 회전/World anchor까지 먼저 저장한 같은 프로세스에서 실제 W를 사용하면 아직 남아 있는 C++ 보정과 합쳐져 회전이 두 번 적용될 수 있다. 이는 중간 authoring 상태이며, C++ 구조 변경과 짝을 이룬 빌드에서만 최종 판정한다.

### 5-2. 애쉬

각 cue를 하나씩 Load/Preview하고 실제 전투에서는 공격 속도를 낮춰 단발로 확인한다.

```text
1. ba_arrow.wfx  -> 비행 중 trail 여부
2. ba_hit.wfx    -> BA 충돌 뒤 frost 여부와 0.36초 삭제
3. w_arrow.wfx   -> W 화살별 trail 여부
4. w_hit.wfx     -> W 충돌 뒤 frost 여부와 0.34초 삭제
```

판정:

- 단발 후 0.5초가 지나도 동일 entity가 남으면 lifetime/registry 재생 문제다.
- 단발은 사라지지만 연타 중 계속 보이면 정상 수명 FX의 중첩 문제다.
- 피격 전부터 보이면 hit가 아니라 arrow trail이다.

### 5-3. 티버

- 아군/적군 티버를 각각 소환한다.
- 기존 캡처와 같은 카메라 거리에서 높이와 폭이 약 1.4배인지 비교한다.
- 클릭 판정·충돌 간격·공격 사거리는 이전과 동일해야 한다.

## 6. 자동 검증

```powershell
python -m json.tool Data/LoL/FX/Champions/Yone/w_spirit_cleave.wfx > $null
python -m json.tool Data/LoL/FX/Champions/Ashe/ba_arrow.wfx > $null
python -m json.tool Data/LoL/FX/Champions/Ashe/ba_hit.wfx > $null
python -m json.tool Data/LoL/FX/Champions/Ashe/w_arrow.wfx > $null
python -m json.tool Data/LoL/FX/Champions/Ashe/w_hit.wfx > $null
python Tools/LoLData/Test-WfxTintRegression.py
python Tools/LoLData/Test-F4BalanceContracts.py
python Tools/LoLData/Build-LoLDefinitionPack.py --check
```

Client build:

```powershell
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio/Installer/vswhere.exe'
$msbuild = & $vswhere -latest -products * -requires Microsoft.Component.MSBuild -find 'MSBuild\**\Bin\MSBuild.exe' | Select-Object -First 1
& $msbuild Client/Include/Client.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1 /v:minimal
& $msbuild Client/Include/Client.vcxproj /t:Build /p:Configuration=Release /p:Platform=x64 /m:1 /v:minimal
git diff --check
```

## 7. 성공 기준과 미검증

성공 기준:

- 요네 W의 회전과 전방 위치가 네 방향에서 동일한 local-frame 관계를 가진다.
- 애쉬의 남는 판이 네 emitter 중 어느 것인지 캡처로 식별되고, 제거 대상으로 확정한 cue는 normal BA/W 경로에서 생성되지 않는다.
- 유지한 애쉬 hit FX는 단발 기준 0.5초 안에 사라지고 연속 중첩 수가 의도와 맞는다.
- 티버가 양 팀 모두 현재 대비 1.4배로 보이며 gameplay 반경은 변하지 않는다.
- Debug/Release Client build와 데이터 계약이 통과한다.

미검증:

- 계획 작성 시점에는 사용자의 최종 WFX 수치와 애쉬 제거 대상이 확정되지 않았다.
- 실제 인게임 4방향/단발 영상 검증은 사용자의 Debug 확인 뒤 완료한다.

## 8. 서브 에이전트 비평

비평 주체: `ai_authority_critic` (read-only)

### 1차 비평

- P0: 없음.
- P1 수용 — 요네 W의 다섯 `attach_offset`과 구조 계약이 `CONFIRM_NEEDED`라 바로 실행할 수 없었다.
  - 처분: 현재 Entity anchor가 실제로 사용하던 위치를 보존하는 정확한 다섯 기준값을 4-2에 고정했다.
  - 처분: `MakeCue(NULL_ENTITY)`, `RotateXZ` 제거, World/WorldPosition anchor, `+1.5708` asset yaw, 다섯 offset을 4-6에서 검증하도록 추가했다.
- P1 수용 — 애쉬 시각 선택 뒤 catalog/test의 정확한 최종 상태가 분기만 있고 확정되지 않았다.
  - 처분: 기준안을 “BA/W projectile trail 유지 + BA/W hit frost reader 제거”로 고정했다.
  - 처분: 두 catalog initializer와 trail 보존 계약을 정확한 코드 블록으로 고정했다.
- P2 수용 — 티버 0.014 회귀 계약이 없었다.
  - 처분: `Test-F4BalanceContracts.py`에서 `kTibbersVisualScale = 0.014f`를 검증한다.

1차 판정: FAIL. 위 수정을 반영했으며 같은 범위의 재비평으로 P0/P1 잔존 여부를 다시 확인한다. 재비평 통과 전에는 구현하지 않는다.

### 2차 비평

- 판정: PASS.
- 잔존 P0/P1: 없음.
- 확인: 요네 W의 다섯 정확한 offset, World/WorldPosition anchor, raw cast direction, `+1.5708` asset yaw와 자동 계약이 일치한다.
- 확인: 애쉬는 BA/W projectile trail 유지와 두 hit frost reader 제거가 catalog/test에 정확히 고정됐다.
- 확인: 티버는 Client 전용 `0.014f` 변경과 회귀 계약으로 gameplay 경계를 침범하지 않는다.

비평 게이트는 통과했다. 이 문서는 계획만 확정하며, 사용자의 Debug 확인/수정 요청 전에는 소스와 WFX를 적용하지 않는다.

## 9. 2026-07-24 후속 확정 — 현재 표시 방향에서 180도 반전

사용자 확인:

```text
애쉬 R과 요네 W의 현재 표시 방향을 각각 180도(+PI) 반전한다.
게임플레이 투사체 진행 방향, 스킬 판정 방향, 사거리에는 손대지 않는다.
```

각도 해석:

- `1.4 rad`는 약 `80.2도`이므로 180도 값이 아니다.
- 180도 회전량은 `WintersMath::kPi` (`3.14159... rad`)다.
- 현재 표시 방향에 `+PI`를 더하므로 `-PI/2`였던 두 표시 보정은 최종 `+PI/2`가 된다.

현재 코드 증거와 소유 지점:

- 애쉬 R의 replicated projectile mesh yaw는
  `CEventApplier::EnsureProjectilePresentation()`이 매 프레임
  `direction yaw + ProjectileVisualDesc::fYawOffset`으로 덮어쓴다.
  따라서 `r_arrow.wfx`의 mesh rotation이 아니라
  `kAsheCrystalArrowVisual.fYawOffset`이 실제 런타임 소유 지점이다.
- 요네 W는 `YoneFx::SpawnSpiritCleave()`가 gameplay cast direction을 복사해
  시각 cue에만 `RotateXZ()` 보정을 적용한다. 현재 `-PI/2`를 `+PI/2`로
  바꾸면 스킬 판정은 유지하면서 현재 표시만 정확히 반 바퀴 회전한다.

정확한 변경:

```cpp
constexpr ProjectileVisualDesc kAsheCrystalArrowVisual{
    "Ashe.R.Arrow", "Ashe.R.Hit", nullptr, nullptr, nullptr, nullptr,
    WintersMath::kPi * 0.5f
};
```

```cpp
const Vec3 vVisualForward = WintersMath::RotateXZ(
    NormalizeForward(vForward),
    WintersMath::kPi * 0.5f);
```

검증:

```text
1. 애쉬 R projectile position/velocity와 서버 판정 방향은 변경 전과 같다.
2. 애쉬 R mesh 표시만 변경 전 대비 180도 반전된다.
3. 요네 W 피해 판정 방향은 마우스 cast direction을 유지한다.
4. 요네 W cue 표시만 변경 전 대비 180도 반전된다.
5. 사용자가 Debug에서 저장한 WFX 크기 값은 덮어쓰지 않는다.
```

후속 비평 게이트: `ai_authority_critic` PASS.

- P0/P1 없음.
- 두 `-PI/2 -> +PI/2` 변경은 현재 표시 방향에 정확히 `+PI`를 더한다.
- 애쉬 R은 Release replicated projectile 표시 소유 지점만 바꾸며 GameSim 진행/판정은 유지한다.
- 요네 W는 visual cue 방향만 바꾸며 GameSim 공격 방향과 사용자의 WFX 크기 튜닝은 유지한다.
- 애쉬 legacy `SpawnRCrystalArrowMesh`는 호출처가 없고 요네 W에도 병렬 시각 경로가 없어 추가 변경은 필요 없다.
