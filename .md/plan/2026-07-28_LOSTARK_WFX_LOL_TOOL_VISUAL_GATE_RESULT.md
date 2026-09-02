Session - Lost Ark 수동 WFX를 LoL 기존 CFxSystem 경로에서 실제 픽셀로 검증한 결과
Date: 2026-07-28
Status: PASS
Related plan: `2026-07-28_LOSTARK_WFX_LOL_TOOL_VISUAL_GATE_PLAN.md`

## 1. 예측 vs 실측

| Gate | 예측 | 실측 |
|---|---|---|
| authoring copy 동일성 | Elden runtime pilot과 byte-identical | PASS. 양쪽 SHA-256이 `FC6E7CACEE6FAE868C7B7C3321C49F13C80C2147238EE01F9907B8BEC287D65A`로 일치했다. |
| 정적 WFX 구성 | emitter 3, Billboard 2 + GroundDecal 1, DDS missing 0 | PASS. `MagicCircle`, `FireBurst`, `Sparks` 3개와 각 DDS 경로를 assert했다. |
| F7 document load | Lost Ark authoring path가 `Loaded` 상태 | PASS. `Loaded: Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx`. |
| runtime preview | `Preview spawned` 및 최소 1 emitter의 실제 픽셀 | PASS. 기본 distance `3.0`, anchor Y `0.0`에서 `Preview spawned: LostArk_BFX_Pilot`를 확인했고, 주황색 fire atlas와 붉은 magic-circle 픽셀이 LoL 월드 위에 표시됐다. |
| 동일 활성 구간 profiler | aggregate `Fx::Drawn > 0` | PASS. 300 sample에서 `Fx::Drawn` min `0`, max/last `3`; `Fx::CullSkipped` min/max/last `0`. |
| Limgrave 진단 preview rollback | 직전 세션의 두 소스 추가분만 제거 | PASS. header blob `8715db58efc23be08681955d4f9da67eb2714a11`, cpp blob `a128358c03e32844137cd185d6694a989aae2cdd`로 HEAD와 일치하고 전용 심볼 검색은 0건이다. runtime WFX/HUD 자산과 무관 dirty worktree는 보존했다. |
| EldenRingClient Debug x64 | 롤백 후 재빌드 성공 | PASS. `WintersElden.exe`가 link됐고 경고 0, 오류 0이다. |

증거:

- load 상태: `.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_loaded.png`
- 실제 픽셀: `.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_visible.png`
- F12 capture: `.md/build/lostark-wfx-lol-tool-visual-gate/lostark_wfx_lol_tool_profiler.json`

`Preview spawned` 문구는 첫 entity 생성만, profiler의 `3`은 aggregate draw submission을 의미한다. 캡처에서 fire와 magic circle은 구분되지만 sparks를 독립적으로 식별할 수는 없으므로 "3 emitter 각각의 시각 동등성"은 증명하지 않는다.

## 2. 판결

**PASS — 실행 경로 선택은 확정한다.** 수동 재구성한 Lost Ark pilot WFX는 별도 Elden 축약 renderer가 아니라 LoL의 기존 `WfxDocument -> CFxAssetRegistry -> CFxCuePlayer -> CFxSystem` 경로에서 실제 픽셀을 냈다. 따라서 Limgrave 진단 preview 코드는 약속대로 제거했고, WFX·DDS·HUD 아틀라스·증거는 보존했다.

이 결과가 증명하지 않는 범위는 그대로다: UE3 Cascade 원본 graph/curve/event 동등성, Cascade 자동 변환, Niagara parity, 전체 Lost Ark FX 호환성, gameplay cue 연결. 현재 성과는 **원본 DDS를 사용한 단일 3-emitter 수동 재구성본의 LoL runtime visual gate 통과**다.

## 3. ⑤ 갱신

- 정본 authoring WFX: `Data/LoL/FX/LostArk/BFX_Pilot/lostark_bfx_pilot.wfx`
- 검증 정본: `2026-07-28_LOSTARK_WFX_LOL_TOOL_VISUAL_GATE_PLAN.md` / `2026-07-28_LOSTARK_WFX_LOL_TOOL_VISUAL_GATE_RESULT.md`
- 에디터 표면: 별도 `WintersLOL Editor.exe`가 아니라 현재 `WintersGame.exe` 내부 F7 WFX Effect Tool을 계속 사용한다.
- 다음 환전 단위: 동일 수동 WFX를 더 많이 선행 포팅하지 않고, 이 통과 증거를 자산 파이프라인 티칭/이력서/면접 산출물로 전환한 뒤 다음 도메인을 선택한다.
