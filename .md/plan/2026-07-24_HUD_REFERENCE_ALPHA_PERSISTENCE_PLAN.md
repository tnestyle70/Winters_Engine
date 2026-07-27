Session - HUD Reference Alpha 0.00 저장·재시작 복원
좌표: 신규 좌표 후보 · 축: C7 권위와 정합성, C8 검증이 병목

## 1. 결정 기록

① 문제·제약: `Save All` 뒤 JSON의 `reference.alpha`는 `0.00`인데 재실행 UI는 멤버 기본값 `0.10`을 표시한다. HUD Reference Alpha 한 필드만 고쳐 다른 UI Manager 저장 범위는 보존한다.
② 순진한 해법의 실패: JSON을 다시 `0.00`으로 쓰는 것만으로는 로드된 패널 값을 UI Manager가 읽지 않아 다음 프레임에 다시 `0.10`으로 덮어쓴다.
③ 메커니즘: 로드 완료 시 패널 값을 UI Manager draft로 hydrate하고, 편집·저장 경계에서 draft를 패널 persist owner에 동기화한다.
④ 대조: 패널 하나만 소유하게 전면 개편할 수도 있지만 현재 fallback overlay와 ImGui가 manager 값을 소비하므로 이번에는 1필드 경계 동기화가 가장 작은 안전 수정이다.
⑤ 대가: manager/panel 두 복사본은 남는다. 이후 HUD layout 전체를 manager에서 직접 편집하게 되면 공통 draft 객체로 통합해야 한다.

## 사용자 작업 계약

```text
사용자 작업: UI 작업자가 HUD Reference Alpha를 조절하고 Save All을 눌러, 클라이언트를 재시작한 뒤에도 같은 값이 표시·적용될 때까지 저장한다.
대상 범위: UI Manager > HUD > Reference Alpha 한 필드
필수 데이터: 0.00~1.00 alpha, hud_irelia_layout.json reference.alpha
핵심 행동: Reference Alpha 편집, Save All
제외: HUD element 위치/크기, Health Bars, Minimap, Cursor, 다른 저장 포맷, 화면 재설계
권위/저장: CUI_Manager draft -> CActorHudPanel persist owner -> hud_irelia_layout.json -> CActorHudPanel load/apply -> CUI_Manager hydrate -> 화면
완료 증거: Release 클라이언트에서 0.00 저장 -> 재시작 -> 슬라이더 0.00 및 reference image 투명 유지
```

| 명사 | 카테고리 | 편집/확인 경로 |
|---|---|---|
| Reference Alpha | HUD presentation 값 | UI Manager > HUD > Reference Alpha |
| Save All | persist 행동 | UI Manager 하단 Save All |
| 저장값 | asset source | `Client/Bin/Resource/UI/hud_irelia_layout.json`의 `reference.alpha` |
| 재시작 적용값 | runtime draft/apply | `CActorHudPanel::LoadLayout` 후 `CUI_Manager`에 hydrate |

기존 화면 분류:

- 필수: `Reference`, `Reference Alpha`, `Save All`, 저장 결과 한 줄.
- 중복/삭제: 없음. 이번 수정은 화면 요소를 추가하거나 제거하지 않는다.
- 진단: raw path와 내부 owner는 화면에 노출하지 않고 계획/RESULT에만 기록한다.

기본 화면 와이어프레임:

```text
┌─ UI Manager ────────────────────────────────────┐
│ [HUD] [Health Bars] [Cursor] [Minimap]          │
│                                                 │
│ [✓] Show HUD                                    │
│ [✓] Reference                                   │
│ Reference Alpha                    [ 0.00 ─── ] │
│ HUD Layout                                      │
│ ...기존 element 편집...                         │
│                                                 │
│ [Save All]                    Saved ...         │
└─────────────────────────────────────────────────┘
```

- 유형: C. Presentation / asset authoring Tuner.
- Primary action: `Save All` 1개.
- Secondary action: HUD 내부 `Save Layout` 1개(기존 경로 유지).
- 지원 최소 해상도/DPI: `CONFIRM_NEEDED` — 제품 기준 수치가 문서화되어 있지 않다.
- 실행 경로: `Client/Bin/Release/WintersGame.exe` → 인게임 → `F8` → `UI Manager > HUD`.
- 예상 캡처: `.md/build/artifacts/2026-07-24_HUD_REFERENCE_ALPHA_RELEASE_0_00.png`; 실패 상태는 `.md/build/artifacts/2026-07-24_HUD_REFERENCE_ALPHA_SAVE_FAILURE.png`.
- 실패 상태를 안전하게 만들 수 없으면 RESULT에 `UNVERIFIED`로 남긴다.

## 2. 반영해야 하는 코드

### 2-1. C:/Users/user/Desktop/Winters/Engine/Private/Manager/UI/ActorHUDPanel.h

`CActorHudPanel`의 public setter 영역에서:

기존 코드:

```cpp
        void SetReferenceAlpha(f32_t fAlpha) { m_fReferenceAlpha = fAlpha; }
        void SetShowReference(bool_t bShow) { m_bShowReference = bShow; }
```

아래로 교체:

```cpp
        void SetReferenceAlpha(f32_t fAlpha) { m_fReferenceAlpha = fAlpha; }
        f32_t GetReferenceAlpha() const { return m_fReferenceAlpha; }
        void SetShowReference(bool_t bShow) { m_bShowReference = bShow; }
```

기존 코드:

```cpp
        f32_t m_fReferenceAlpha = 0.10f;
```

아래로 교체:

```cpp
        f32_t m_fReferenceAlpha = 0.f;
```

### 2-2. C:/Users/user/Desktop/Winters/Engine/Public/Manager/UI/UI_Manager.h

`CUI_Manager`의 HUD presentation state에서:

기존 코드:

```cpp
    f32_t                     m_fHUDReferenceAlpha = 0.10f;
```

아래로 교체:

```cpp
    f32_t                     m_fHUDReferenceAlpha = 0.f;
```

### 2-3. C:/Users/user/Desktop/Winters/Engine/Private/Manager/UI/UI_Manager.cpp

`CUI_Manager::LoadActorHUDAssets()`에서:

기존 코드:

```cpp
    if (!m_pActorHudPanel->LoadLayout(kPathHUDLayout) &&
        !m_pActorHudPanel->LoadLayout(kPathHUDLayoutFallback))
    {
        OutputDebugStringA("[UI_Manager] hud_irelia_layout.json load failed - using built-in HUD layout\n");
    }
```

아래로 교체:

```cpp
    if (!m_pActorHudPanel->LoadLayout(kPathHUDLayout) &&
        !m_pActorHudPanel->LoadLayout(kPathHUDLayoutFallback))
    {
        OutputDebugStringA("[UI_Manager] hud_irelia_layout.json load failed - using built-in HUD layout\n");
    }
    m_fHUDReferenceAlpha = m_pActorHudPanel->GetReferenceAlpha();
```

`CUI_Manager::OnImGui_Tuner(...)`의 HUD tab에서:

기존 코드:

```cpp
                DrawLabeledSliderFloat(
                    "Reference Alpha",
                    &m_fHUDReferenceAlpha,
                    0.f,
                    1.f,
                    "%.2f");
                if (m_pActorHudPanel)
                    m_pActorHudPanel->DrawLayoutTunerImGui();
```

아래로 교체:

```cpp
                const bool_t bReferenceAlphaChanged =
                    DrawLabeledSliderFloat(
                        "Reference Alpha",
                        &m_fHUDReferenceAlpha,
                        0.f,
                        1.f,
                        "%.2f");
                if (m_pActorHudPanel)
                {
                    if (bReferenceAlphaChanged)
                        m_pActorHudPanel->SetReferenceAlpha(m_fHUDReferenceAlpha);
                    m_pActorHudPanel->DrawLayoutTunerImGui();
                }
```

같은 함수의 `Save All` block에서:

기존 코드:

```cpp
        std::vector<const char*> failedScopes;
        const bool_t bHudSaved =
            m_pActorHudPanel && m_pActorHudPanel->SaveLayout();
```

아래로 교체:

```cpp
        std::vector<const char*> failedScopes;
        if (m_pActorHudPanel)
            m_pActorHudPanel->SetReferenceAlpha(m_fHUDReferenceAlpha);
        const bool_t bHudSaved =
            m_pActorHudPanel && m_pActorHudPanel->SaveLayout();
```

## 3. 검증

예측:

- 현재 JSON `reference.alpha = 0.00`을 로드하면 재실행 직후 slider와 RHI/fallback reference draw가 모두 `0.00`을 사용한다.
- slider를 바꾼 같은 프레임에 `Save All`을 눌러도 panel serializer가 최신 manager draft를 기록한다.
- HUD element layout, Health Bars, Minimap 저장 결과는 변하지 않는다.
- `UI_Manager.h`는 `UpdateLib.bat`의 `*_Manager.h` 제외 대상이므로 SDK header artifact가 아니다. Engine Release 빌드 후 Client Release 재링크와 runtime DLL 배포를 확인한다.

검증 명령:

- `git diff --check -- Engine/Private/Manager/UI/ActorHUDPanel.h Engine/Public/Manager/UI/UI_Manager.h Engine/Private/Manager/UI/UI_Manager.cpp`
- 관련 Engine/Client 구성 `/m:1` 빌드. 실행 중인 Release exe가 출력물을 잠그면 비실행 구성 compile gate를 먼저 수행하고 Release 재빌드는 종료 후 수행한다.
- `$layout = Get-Content -Raw Client/Bin/Resource/UI/hud_irelia_layout.json | ConvertFrom-Json; if ([double]$layout.reference.alpha -ne 0.0) { throw "reference.alpha is not 0.0" }`
- Alpha Release: UI Manager > HUD에서 `0.00` 확인, `0.37`로 변경 후 Save All, 재시작해 `0.37` 확인, 다시 `0.00` 저장·재시작.

미검증:

- 계획 시점에는 실행 중 Release 클라이언트를 종료하지 않았으므로 재시작 시각 검증과 실패 상태 캡처를 수행하지 않았다.

확인 필요:

- 공식 최소 해상도/DPI 기준.
- 실행 중 Release 프로세스가 빌드 산출물을 잠그는지 여부.

## 서브 에이전트 비평

비평 주체: `/root/hud_reference_alpha_plan_critic` (read-only)

- 최종 판정: `PASS`, P0 0건, P1 0건.
- 원인·경계 판정: JSON은 이미 `0.00`을 저장했고, `LoadLayout()` 뒤 manager의 `0.10`이 panel을 덮는 hydration 단절이라는 진단을 확인했다. 재시작 및 same-frame `Save All` 동기화 계획이 모두 유효하다.
- P2 SDK 설명: **수용**. `*_Manager.h`는 SDK 배포 제외이므로 SDK header sync 문구를 Engine/Client Release build·runtime DLL 확인으로 교체했다.
- P2 수동 QA 계약: **수용**. executable, `F8` 경로, 성공/실패 artifact 경로와 실패 캡처 불가 시 `UNVERIFIED` 처리를 명시했다.
- P2 dirty worktree 경계: **수용**. `UI_Manager.cpp/.h`와 `ActorHUDPanel.cpp`의 타 세션 변경을 보존하며 정확한 anchor만 수정한다. `ActorHUDPanel.cpp`는 이번 소스 변경 대상이 아니다.
- P2 데이터 검증: **수용**. 문자열 검색을 JSON 파싱 후 숫자 비교로 강화했다.

P2 반영은 코드 범위·권위 계약을 바꾸지 않으므로 재비평 대상이 아니다. 잔존 P0/P1은 0건이다.
