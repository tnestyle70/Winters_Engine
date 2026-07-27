Session - 바론 사망 애니메이션 종료 후 시각 제거와 장로·바론 처치 배지 atlas 복구
좌표: 없음 · 축: C4 수명은 선언된다, C7 권위와 정합성
관련: 2026-07-17_MINION_KILL_FEED_AND_CRITICAL_ATLAS_INDICATOR_PLAN.md

## 1. 결정 기록

① 문제·제약: 현재 정글 사체 표시 시간은 1.5초 상수지만 `sru_baron_death.wanim` 실측은 5000 ticks / 1000 TPS = 5.0초다. 처치 알림의 Dragon/Baron target badge는 texture 경로가 없어 영문 문자열로 폴백한다.
② 순진한 해법의 실패: 바론만 5초로 다시 하드코딩하면 asset 재생속도·클립 교체와 수명이 재분리된다. 새 PNG를 만들면 이미 배포되는 512×512 `objectivealignment_atlas.png`와 중복 자산이 된다.
③ 메커니즘: `ModelRenderer::GetAnimationDurationSecondsByName`으로 실제 death clip 수명을 visual state에 저장하고, 기존 kill-feed SRV lazy cache에 objective atlas와 장로/바론 UV를 연결한다.
④ 대조: Animator 완료 여부 직접 조회는 `CAnimator` 공개 의존과 Update 순서 결합을 늘린다. 현재 1.0 playback 경로에서는 renderer가 계산한 초 단위 duration timer가 더 좁은 변경이다.
⑤ 대가: death playback speed가 1.0이 아니게 되면 timer도 같은 배율 보정이 필요하다. atlas 재배치 시 UV 숫자도 갱신해야 하며, 로드 실패 때는 기존 Dragon/Baron 텍스트 폴백을 유지한다.

## 2. 반영해야 하는 코드

### 2-1. C:/Users/user/Desktop/Winters/Client/Public/Manager/Jungle_Manager.h

`JungleVisualState`의 기존 코드:

```cpp
        f32_t actionTimer = 0.f;
        f32_t animUpdateAccumulator = 0.f;
        f32_t fDeathElapsedSec = 0.f;
        bool_t bAction = false;
```

아래로 교체:

```cpp
        f32_t actionTimer = 0.f;
        f32_t animUpdateAccumulator = 0.f;
        f32_t fDeathElapsedSec = 0.f;
        f32_t fCorpseVisibleSec = 0.f;
        bool_t bAction = false;
```

### 2-2. C:/Users/user/Desktop/Winters/Client/Private/Manager/Jungle_Manager.cpp

기존 코드:

```cpp
    constexpr f32_t kJungleCorpseVisibleSec = 1.5f;
```

아래로 교체:

```cpp
    constexpr f32_t kJungleCorpseFallbackVisibleSec = 1.5f;
```

`Apply_NetworkAnimation`의 기존 사망 분기:

```cpp
    if (bDeadByHealth || bDeadBySnapshot)
    {
        if (!visual.bDead)
        {
            if (const char* pDeath = Resolve_PlayableAnimation(renderer, anims.death, nullptr))
                renderer.PlayAnimationByNameAdvanced(pDeath, false, false, 1.f);
            visual.bDead = true;
            visual.bAction = false;
            visual.actionTimer = 0.f;
            visual.baseAnimId = 0u;
            visual.fDeathElapsedSec = 0.f;
        }
        visual.fDeathElapsedSec += std::max(0.f, dt);
        if (!visual.bCorpseHidden &&
            visual.fDeathElapsedSec >= kJungleCorpseVisibleSec &&
            m_pWorld->HasComponent<RenderComponent>(entity))
        {
            m_pWorld->GetComponent<RenderComponent>(entity).bVisible = false;
            visual.bCorpseHidden = true;
        }
        return;
    }
```

아래로 교체:

```cpp
    if (bDeadByHealth || bDeadBySnapshot)
    {
        if (!visual.bDead)
        {
            visual.fCorpseVisibleSec = kJungleCorpseFallbackVisibleSec;
            if (const char* pDeath = Resolve_PlayableAnimation(renderer, anims.death, nullptr))
            {
                renderer.PlayAnimationByNameAdvanced(pDeath, false, false, 1.f);
                const f32_t deathDurationSec =
                    renderer.GetAnimationDurationSecondsByName(pDeath);
                if (deathDurationSec > 0.01f)
                    visual.fCorpseVisibleSec = deathDurationSec;
            }
            visual.bDead = true;
            visual.bAction = false;
            visual.actionTimer = 0.f;
            visual.baseAnimId = 0u;
            visual.fDeathElapsedSec = 0.f;
        }
        if (!visual.bCorpseHidden &&
            visual.fDeathElapsedSec >= visual.fCorpseVisibleSec &&
            m_pWorld->HasComponent<RenderComponent>(entity))
        {
            auto& render = m_pWorld->GetComponent<RenderComponent>(entity);
            if (render.bVisible)
            {
                render.bVisible = false;
                visual.bCorpseHidden = true;
            }
        }
        visual.fDeathElapsedSec += std::max(0.f, dt);
        return;
    }
```

기존 생존 전환 초기화:

```cpp
    visual.fDeathElapsedSec = 0.f;
    visual.bCorpseHidden = false;
```

아래로 교체:

```cpp
    visual.fDeathElapsedSec = 0.f;
    visual.fCorpseVisibleSec = 0.f;
    visual.bCorpseHidden = false;
```

### 2-3. C:/Users/user/Desktop/Winters/Engine/Public/Manager/UI/UI_Manager.h

기존 helper 선언:

```cpp
    void    DrawKillFeedCircleImage(ImDrawList* pDraw, const ImVec2& vCenter,
        f32_t fRadius, void* pSRV, ImU32 iTintColor, ImU32 iBorderColor);
```

아래로 교체:

```cpp
    void    DrawKillFeedCircleImage(ImDrawList* pDraw, const ImVec2& vCenter,
        f32_t fRadius, void* pSRV, ImU32 iTintColor, ImU32 iBorderColor,
        const ImVec2& vUVMin = ImVec2(0.f, 0.f),
        const ImVec2& vUVMax = ImVec2(1.f, 1.f));
```

기존 kill-feed SRV field:

```cpp
    void* m_pSRV_KillFeedInhibitorRed = nullptr;
```

아래에 추가:

```cpp
    void* m_pSRV_KillFeedObjectiveAtlas = nullptr;
```

### 2-4. C:/Users/user/Desktop/Winters/Engine/Private/Manager/UI/UI_Manager.cpp

기존 atlas path 상수:

```cpp
    constexpr const wchar_t* kPathStatsPanelAtlas = L"Resource/Texture/UI/HUD/statspanel_atlas.png";
```

아래에 추가:

```cpp
    constexpr const wchar_t* kPathObjectiveAlignmentAtlas =
        L"Resource/Texture/UI/HUD/objectivealignment_atlas.png";
```

`Shutdown`의 기존 코드:

```cpp
    ReleaseSRV(m_pSRV_KillFeedInhibitorRed);
    m_KillFeedPortraits.clear();
```

아래로 교체:

```cpp
    ReleaseSRV(m_pSRV_KillFeedInhibitorRed);
    ReleaseSRV(m_pSRV_KillFeedObjectiveAtlas);
    m_KillFeedPortraits.clear();
```

`FindOrLoadKillFeedObjectIcon`의 objective 분기 바로 아래에 추가:

```cpp
    else if (iObjectKind == kKillFeedObjectDragon ||
        iObjectKind == kKillFeedObjectBaron)
    {
        ppSRV = &m_pSRV_KillFeedObjectiveAtlas;
        pPath = kPathObjectiveAlignmentAtlas;
    }
```

기존 helper 정의:

```cpp
void CUI_Manager::DrawKillFeedCircleImage(ImDrawList* pDraw, const ImVec2& vCenter,
    f32_t fRadius, void* pSRV, ImU32 iTintColor, ImU32 iBorderColor)
```

아래로 교체:

```cpp
void CUI_Manager::DrawKillFeedCircleImage(ImDrawList* pDraw, const ImVec2& vCenter,
    f32_t fRadius, void* pSRV, ImU32 iTintColor, ImU32 iBorderColor,
    const ImVec2& vUVMin, const ImVec2& vUVMax)
```

같은 helper의 기존 UV 인자:

```cpp
            ImVec2(0.f, 0.f),
            ImVec2(1.f, 1.f),
```

아래로 교체:

```cpp
            vUVMin,
            vUVMax,
```

`DrawKillFeedBanners`의 기존 object icon 분기:

```cpp
        if (banner.iObjectKind == kKillFeedObjectStructure ||
            banner.iObjectKind == kKillFeedObjectObjective)
        {
            if (void* pObjectIcon = FindOrLoadKillFeedObjectIcon(
                    banner.iObjectKind,
                    banner.iTargetTeam))
            {
                DrawKillFeedCircleImage(
                    pDraw,
                    targetCenter,
                    kRadius,
                    pObjectIcon,
                    tintColor,
                    banner.bSourceAlly ? enemyColor : allyColor);
                continue;
            }
        }
```

아래로 교체:

```cpp
        if (banner.iObjectKind == kKillFeedObjectStructure ||
            banner.iObjectKind == kKillFeedObjectObjective ||
            banner.iObjectKind == kKillFeedObjectDragon ||
            banner.iObjectKind == kKillFeedObjectBaron)
        {
            if (void* pObjectIcon = FindOrLoadKillFeedObjectIcon(
                    banner.iObjectKind,
                    banner.iTargetTeam))
            {
                ImVec2 uvMin(0.f, 0.f);
                ImVec2 uvMax(1.f, 1.f);
                if (banner.iObjectKind == kKillFeedObjectDragon)
                {
                    uvMin = UI_StatsPanelAtlasUV(284.f, 164.f);
                    uvMax = UI_StatsPanelAtlasUV(352.f, 232.f);
                }
                else if (banner.iObjectKind == kKillFeedObjectBaron)
                {
                    uvMin = UI_StatsPanelAtlasUV(436.f, 240.f);
                    uvMax = UI_StatsPanelAtlasUV(504.f, 308.f);
                }
                const ImU32 objectBorderColor =
                    (banner.iObjectKind == kKillFeedObjectDragon ||
                        banner.iObjectKind == kKillFeedObjectBaron)
                    ? neutralColor
                    : (banner.bSourceAlly ? enemyColor : allyColor);
                DrawKillFeedCircleImage(
                    pDraw,
                    targetCenter,
                    kRadius,
                    pObjectIcon,
                    tintColor,
                    objectBorderColor,
                    uvMin,
                    uvMax);
                continue;
            }
        }
```

## 3. 검증

예측:

- 바론 death clip은 5.0초 동안 끝까지 보이고 crossing frame에서 animator가 final pose로 clamp된 상태로 한 번 렌더된 뒤 다음 frame부터 `RenderComponent::bVisible=false`가 된다. 부활/재바인딩으로 dead flag가 해제되면 manager가 숨김을 소유한 경우에만 visibility를 복구하고 timer를 초기화한다.
- 장로 처치 target badge는 atlas `(284,164)-(352,232)`, 바론은 `(436,240)-(504,308)` 원형 아이콘으로 보인다. atlas 로드 실패 때만 기존 Dragon/Baron 텍스트 badge가 보인다.
- 변경은 Client presentation과 Engine UI에만 머물며 서버 kill event, objective buff, 점수, 피해 권위는 바뀌지 않는다.
- helper 기본 UV로 기존 챔피언·포탑·억제기·미니언 kill-feed와 critical atlas 표시는 동일하다.

검증 명령:

```powershell
Tools\Bin\Release\WintersAssetConverter.exe info Client\Bin\Resource\Texture\Object\Jungle\Baron\anims\sru_baron_death.wanim
python -c "from PIL import Image; p=r'Client/Bin/Resource/Texture/UI/HUD/objectivealignment_atlas.png'; a=Image.open(p).convert('RGBA').getchannel('A'); assert a.size == (512,512); assert a.crop((284,164,352,232)).getbbox() == (0,0,68,68); assert a.crop((436,240,504,308)).getbbox() == (0,0,68,68); assert a.crop((280,160,356,236)).getbbox() == (4,4,72,72); assert a.crop((432,236,508,312)).getbbox() == (4,4,72,72); print('objective atlas crops: PASS')"
if ((Get-FileHash Client\Bin\Resource\Texture\UI\HUD\objectivealignment_atlas.png).Hash -ne (Get-FileHash Client\Bin\Resource\Texture\UI\ux\lol\objectivealignment_atlas.png).Hash) { throw 'objective atlas copies differ' }
git diff --check -- Client/Public/Manager/Jungle_Manager.h Client/Private/Manager/Jungle_Manager.cpp Engine/Public/Manager/UI/UI_Manager.h Engine/Private/Manager/UI/UI_Manager.cpp .md/plan/2026-07-23_BARON_DEATH_LIFETIME_OBJECTIVE_KILL_FEED_ATLAS_PLAN.md .md/plan/2026-07-23_BARON_DEATH_LIFETIME_OBJECTIVE_KILL_FEED_ATLAS_RESULT.md
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe' Engine\Include\Engine.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe' Client\Include\Client.vcxproj /t:Build /p:Configuration=Debug /p:Platform=x64 /m:1
```

미검증:

- 계획 시점에는 실제 F5 처치 장면과 16:9 HUD 픽셀 결과를 캡처하지 않았다. 빌드 성공을 시각 성공으로 간주하지 않는다.
- `Client/Bin/Resource`는 저장소 추적 밖의 runtime resource이므로 clean clone에서 atlas를 복원하는 상위 asset 배포 경로는 이번 시각 배선 변경만으로 증명하지 않는다.

확인 필요:

- 없음.

## 서브 에이전트 비평

비평 주체: `/root/objective_fix_plan_critique` (read-only, 실제 dirty source·asset 대조).

- P1 마지막 death pose 선렌더 불확실 — **수용**. 숨김 판정을 이전 누적시간으로 먼저 수행하고 그 뒤 이번 `dt`를 누적하도록 바꿔 crossing frame의 animator update/render를 보장했다.
- P1 중립 오브젝트 테두리의 팀색 회귀 — **수용**. Dragon/Baron은 `neutralColor`, Structure/Objective만 기존 ally/enemy 반대색을 사용하도록 분리했다.
- P2 visibility 복구 소유권 혼재 — **수용**. 실제 `bVisible=true→false` 전환을 수행한 경우에만 `bCorpseHidden=true`로 기록해 생존 전환 복구를 제한했다.
- P2 atlas 검증이 비공백만 확인 — **수용**. 68×68 alpha 경계와 4px 주변 여백을 함께 assert하도록 검증을 강화했다.
- P2 clean runtime 배포 provenance — **보류 아님/범위 외 제약 기록**. 두 runtime 사본 hash 동등성은 게이트에 넣되, 기존 ignore된 Resource 복원 파이프라인은 이번 배선 변경에서 새로 소유하지 않고 미검증에 명시했다.
- 재비평 P2 duration과 누적시간이 정확히 같은 frame의 1-frame 지연 — **수용**. 선판정 순서는 유지하고 비교를 `>=`로 바꿔 이미 final pose가 렌더된 다음 frame에 즉시 숨긴다.

수정분 재비평: **PASS — 수용/보류 P0/P1 잔존 0건.**
