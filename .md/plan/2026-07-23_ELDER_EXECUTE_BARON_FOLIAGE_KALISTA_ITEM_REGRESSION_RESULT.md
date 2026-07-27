# 2026-07-23 장로 처형·오브젝트 사운드·바론 앞 수풀·칼리스타 3599 회귀 RESULT

관련 계획: `2026-07-23_ELDER_EXECUTE_BARON_FOLIAGE_KALISTA_ITEM_REGRESSION_PLAN.md`

## 결과

```text
1. 예측 vs 실측:
- 장로 기본 공격과 장로 처형이 서로 다른 authoritative EffectTrigger 경로라는 예측 → 적중.
  - 기본 공격: BasicAttack slot + JungleComponent.subKind==1에서 `Objective.Elder.BasicAttack`과 원본 타격음 3개 중 cueKey 기반 1개를 재생한다.
  - 처형: `kObjectiveEffectElderExecute` 전용 early branch에서 `Objective.Elder.Execute`와 원본 처형 충돌음을 재생한다.
  - 두 경로 모두 기존 effect cue dedupe를 통과한 뒤 한 번만 재생된다.
- 장로 처형 FX를 Ezreal R 시전자 부착 이펙트의 fork로 만들고 1.4배 빠르게 끝낸다는 예측 → 적중.
  - `elder_execute.wfx`는 `r_cast.wfx`와 같은 mesh/texture/style 계열의 4 emitter다.
  - 실제 Ezreal preset의 1.0초 override를 기준으로 lifetime 전부 0.714286초, delay/fade는 1/1.4, spin/scroll은 1.4배로 반영했다.
  - WFX semantic 검사와 전체 tint 회귀 150 files / 518 emitters PASS.
- 장로/바론 처치음은 kill-feed dedupe 뒤에서 각각 3/2개 원본 layer를 1회 재생한다는 예측 → 적중. 지정한 WAV 9개가 runtime resource에 모두 존재한다.
- 바론 앞 수풀은 별도 gameplay volume이 아니라 Map11 GLB의 `VertexDeform_inst` 장식 geometry를 복제해 기존 cooker로 WMesh에 베이크한다는 예측 → 적중.
  - GLB patch idempotence `--check` PASS.
  - 실측: visual submesh 1080→1093, foliage 803→816, Baron-front 4.5m 안 foliage 13.
  - surface submesh 277, Stage v5/B0는 불변이므로 충돌·은신 volume을 새로 만들지 않았다.
  - nearest-vertex 방식 대신 surface WMesh triangle의 XZ barycentric 높이를 사용해 terrain 접지 오차를 제거했다.
- 회색 수풀의 직접 원인이 FOW mask라는 가설 → 기각 쪽으로 좁혀졌다.
  - 현재 static foliage는 원래부터 `GrassTint_SRX`를 full-map UV로 샘플한다.
  - 803개 foliage 중심 bilinear 샘플 중 saturation<0.10이 112개, <0.18이 287개여서 중립/회색 tint 표본이 실제로 존재했다.
  - FOW가 색 인상을 바꿀 수는 있지만 회색 원본을 만드는 1차 원인은 아니다.
  - 이번 가설 패치는 static foliage에만 saturation 0.04~0.10 구간을 luminance-preserving green으로 75% 보정한다. HLSL VS/PS 컴파일 PASS.
- 칼리스타 top-row 6 회귀 원인이 3599 서버 계약이라는 가설 → 빗나감. 서버 계약과 슬롯 6 데이터는 정상이다.
  - 마지막 전용 동작 커밋 `415e3be` 이후 `2aa67b0`에서 전용 6번 처리 블록이 범용 item loop로 교체됐다.
  - 범용 경로가 hover ally의 실제 Transform 대신 `ResolveMouseMapSurfacePos()`를 payload groundPos로 보내면서 serializer에서 유효하지 않은 위치가 조용히 폐기될 수 있었다.
  - 3599만 slot 5/Kalista/non-self/same-team Champion을 실제 component로 확인하고, targetNet과 ally Transform 위치를 함께 전송하도록 복구했다.
  - 로그는 `[Kalista3599]` prefix로 최대 32회만 출력한다. 다른 item 1~6 경로는 유지했다.
  - 전체 SimLab에서 `[KalistaR] PASS`, `[ActiveItems] PASS`, 최종 `[SimLab] PASS`.

2. 판결:
- 구현 유지.
- 독립 비평 2회에서 받은 P1을 모두 반영한 뒤 최종 `P0/P1 0 PASS`를 받은 계획과 일치한다.
- 자동 게이트는 모두 통과했지만 FMOD 체감 음량, 처형 대상 부착감, 수풀 접지/은신 volume 겹침, 회색 수풀 정량 A/B는 F5 수동 확인 전까지 최종 승인으로 간주하지 않는다.
- 회색 수풀 A/B에서 target의 `G-max(R,B)` 개선이 0.04 미만이거나 기존 green control의 mean absolute RGB delta가 0.03을 넘으면 `Mesh3D.hlsl` 가설 패치만 rollback한다.

3. ⑤ 갱신:
- 추가된 영구 소유자는 Map11 source GLB patch tool과 foliage audit이다. clone 이름, direct Base child, mesh/material/matrix, surface triangle projection을 검사하므로 재실행과 재베이크가 결정적이다.
- 비용: 오브젝트 사운드 경로는 현재 Client `EventApplier`에 Map11 원본 WAV 이름을 직접 소유한다. 현재 Map11에는 Elder만 있어 Dragon kill-feed를 Elder death layer로 취급하지만, 일반 elemental dragon을 추가할 때는 kill-feed subtype을 wire contract에 분리해야 한다.
- 비용: 3599의 alive/range/targetable/ritual 가능 여부는 계속 서버가 최종 판정한다. 클라이언트 수정은 명백히 잘못된 대상과 invalid position 전송만 막으며 gameplay truth를 만들지 않는다.
- 비용: 회색 수풀 보정은 증상 가설이며 texture coordinate/atlas source-of-truth 수정이 아니다. 수동 A/B gate 실패 시 해당 HLSL 함수와 호출만 제거할 수 있도록 foliage-only로 격리했다.
```

## 검증

| 게이트 | 결과 |
|---|---|
| `py -3 Tools/patch_map11_baron_foliage.py` | PASS, clone 13 |
| `py -3 Tools/patch_map11_baron_foliage.py --check` | PASS, idempotent |
| `Tools/convert_all_assets.ps1 -Mode maps` | PASS, `OK=1 FAIL=0` |
| `py -3 Tools/audit_map11_foliage.py` | PASS, `S1093`, foliage `816`, Baron-front `13`, surface `S277`, Stage `B0` |
| WFX semantic/resource 검사 | PASS, 4 emitter, lifetime 0.714286, WAV 9개 존재 |
| `py -3 Tools/LoLData/Test-WfxTintRegression.py` | PASS, 150 files / 518 emitters |
| `fxc Mesh3D.hlsl VS/PS` | PASS |
| Client Debug x64 build | PASS, 신규 오류 0 |
| `SimLab --objective-buffs-only` | PASS |
| 전체 `SimLab` | PASS, KalistaR/ActiveItems/결정성 포함 |
| `git diff --check` | 이번 변경 외 기존 `Scene_InGameInput.cpp:245` trailing whitespace 1건 때문에 nonzero; 이번 변경 hunk의 신규 whitespace 오류 0 |

## F5 확인 항목

1. 장로 기본 공격은 타격음/타격 FX만, 체력 임계치 처형은 처형음/4-emitter 처형 FX만 각각 한 번 재생되는지 본다.
2. 장로와 바론 사망음 layer가 kill-feed 문구와 함께 한 번만 들리고 음량이 과하지 않은지 본다.
3. 바론 앞 `(112.5, 38.0)` 수풀이 지면에서 뜨거나 박히지 않고 기존 은신 volume과 시각적으로 맞는지 본다.
4. 같은 카메라에서 reveal-all/FOW 각각을 캡처한다. 회색 target과 기존 green control을 위 정량 gate로 비교한다.
5. 칼리스타 인벤토리 6번의 3599를 아군 champion에 top-row `6`으로 사용해 `[Kalista3599] send`, item 소비, 의식 시작을 확인한다.

---

## 후속 결과 — 오브젝트 버프 수치 조정

```text
1. 예측 vs 실측:
- Blue mana 10→50/s, Red health 10→30/s, Baron minion AD ×2.0→×1.2, Elder champion total AD ×1.7→×1.2로 조정한다는 예측 → 적중.
- Baron HP ×3, minion scale ×2, Elder burn/execute, buff 300초는 변경하지 않는다는 예측 → 적중.
- canonical JSON, `ObjectiveGameplayDef{}` fallback, generator 기본값, generated server pack을 모두 같은 값으로 맞춘다는 예측 → 적중.
- 변경 전 source hash `0xBEC4359E`의 draft verify/apply가 통과했고 새 pack hash는 `0xEAE3D842`다.
- 기존 generated 산출물이 이미 stale이어서 변경 귀속이 섞일 수 있다는 위험 → 임시 baseline/candidate 두 root를 같은 canonical source에서 생성해 비교했다. semantic delta는 정확히 네 objective 값과 buildHash뿐이었다.
- generated/fallback raw field와 실제 1초 재생, Elder AD, Baron minion AD를 검증하는 `SimLab --objective-buffs-only` → PASS.
- SimLab Debug x64 build → PASS.
- 전체 F4 contract와 전체 SimLab → 이번 변경과 무관한 기존 Yasuo Q3 rank 3 불일치(`expected=140`, active raw/resolved=200)에서 FAIL. objective focused gate는 이 실패와 독립적으로 PASS했다.
- 관련 파일 `git diff --check` → PASS.

2. 판결:
- 구현 유지. 독립 재비평 `P0 0건, P1 0건 PASS` 이후 반영했다.
- 실제 적용값은 Baron buff minion AD ×1.2, Elder champion total AD ×1.2, Blue +50 mana/s, Red +30 hp/s다.
- 전체 suite의 Yasuo Q3 실패는 이 슬라이스에서 수정하지 않는다. 오브젝트 변경 파일·경로와 무관하고 focused objective probe가 새 수치의 raw/fallback/functional 계약을 모두 닫았다.

3. ⑤ 갱신:
- Blue/Red 회복량이 각각 기존의 5배/3배가 되어 100 mana 기준 Blue는 2초, 100 missing HP 기준 Red는 약 3.33초에 채운다. 회복은 최대치에서 clamp된다.
- Baron 공격력 1.2는 Baron 몬스터 자체 AD가 아니라 Baron 버프를 받은 allied minion의 기본 공격력 배율이다.
- generator baseline도 새 값으로 바뀌었으므로 field가 누락된 draft/정규화 경로와 pack 미장착 fallback도 동일 수치를 사용한다.
```

| 검증 | 결과 |
|---|---|
| 독립 계획 재비평 | PASS, P0/P1 0 |
| 임시 baseline generator | PASS, `0xBEC4359E` |
| 임시 candidate draft verify/apply | PASS, `0xEAE3D842` |
| baseline/candidate semantic diff | PASS, 네 objective 값 + buildHash만 변화 |
| workspace definition pack `--check` | PASS, 17 champions / 85 skills |
| canonical/generated/F4 objective 직접 계약 | PASS, `1.2 / 1.2 / 50 / 30` |
| SimLab Debug x64 build | PASS |
| `SimLab --objective-buffs-only` | PASS |
| 전체 F4/SimLab | 기존 Yasuo Q3 `140↔200` 불일치로 FAIL |
| 관련 파일 `git diff --check` | PASS |
