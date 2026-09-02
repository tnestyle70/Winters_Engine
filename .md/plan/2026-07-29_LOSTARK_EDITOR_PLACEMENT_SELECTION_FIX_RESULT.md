# Session - LostArk 에셋 배치·선택 충돌 수정 및 애니메이션 베이크 검증 결과

Date: 2026-07-29
Status: AUTOMATED_PASS_VISUAL_CONFIRM_NEEDED
Related plan: `2026-07-29_LOSTARK_EDITOR_PLACEMENT_SELECTION_FIX_PLAN.md`

## 1. Expected versus actual

| Gate | Actual result |
|---|---|
| LostArk 배치 클릭이 기존 월드 AABB에 가로막히지 않음 | PASS. LostArk AddMode의 별도 월드 오브젝트 AABB 피킹 경로를 제거하고 ground placement만 실행하도록 변경했다. |
| 배치 성공 후 Hierarchy에서 바로 조작 가능 | PASS. 새 placement를 자동 선택하고 Inspector가 그 항목을 가리키도록 구현했다. 기존 항목 선택도 Hierarchy가 단일 소유한다. |
| 원본 피벗 때문에 맵·캐릭터가 지면에서 이탈하지 않음 | PASS (구조 검증). catalog의 `BottomCenter`와 cooked local AABB를 사용해 신규 배치 위치를 보정한다. 기존 저장 placement는 재보정하지 않는다. |
| 실패 원인을 `Ready`로 오인하지 않음 | PASS. Palette 표시는 `Files/Tex`/`Files/NoTex`로 바꾸고 모델·애니메이션·텍스처·앵커 실패를 구분한다. |
| 스카우터 애니메이션 베이크 | PASS. 1/1 clip, 15 channels, nonzero duration/keys, skeleton hash 일치. |
| 발탄 애니메이션 베이크 | PASS. 27/27 clips, 각 85 channels, nonzero duration/keys, skeleton hash 일치. |
| Debug x64 빌드 | PASS. `Client/Include/Client.vcxproj`가 `Client/Bin/Debug/WintersGame.exe`를 링크했다. |
| 실제 화면에서 메쉬 표시 및 애니메이션 advancing | CONFIRM_NEEDED. 사용자가 최신 실행 파일에서 직접 배치하여 눈으로 판정한다. |

## 2. 반영 내용

- `Client/Public/Scene/Editor/Scene_Editor.h`
  - `eLostArkPlacementAnchor`, 단계별 `eLostArkAddResult` 추가
  - catalog entry에 placement anchor 저장
  - 기존 월드 AABB 피킹 함수 선언 제거
- `Client/Private/Scene/Editor/Scene_Editor.cpp`
  - LostArk 모드 좌클릭을 ground placement 전용으로 변경
  - 성공 시 Hierarchy 자동 선택, Hierarchy 선택 시 pending placement 취소
  - cooked AABB의 bottom-center를 클릭 지면점에 맞추는 신규 배치 보정
  - 모델/애니메이션/텍스처/앵커 실패 상태 분리
  - 저장 placement 로드 실패와 JSON 손상을 분리
- `Client/Bin/Resource/LostArk/AssetCatalog.json`
  - 19/19 항목에 `placementAnchor: BottomCenter` 지정

## 3. 자동 검증 증거

빌드 명령:

```powershell
& 'C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe' `
  'Client\Include\Client.vcxproj' /p:Configuration=Debug /p:Platform=x64 /m:1 /v:minimal
```

결과: exit code 0. 기존 DLL interface 계열 경고는 있었지만 컴파일·링크 오류는 없었다.

실행 파일:

- 경로: `C:\Users\user\Desktop\Winters\Client\Bin\Debug\WintersGame.exe`
- 크기: 11,134,464 bytes
- 빌드 시각: 2026-07-29 09:44:16 KST
- SHA-256: `62E63AEE123E6F7715532C4D54D0B4C920FB9C04F05ECD358831F06DF5392CBE`

카탈로그:

```text
CatalogAssets=19 MissingAnchor=0 InvalidAnchor=0
```

애니메이션 전수 검사:

```text
PASS Scouter clips=1/1 skel_hash=0x97d6ef1eda3f690
PASS Valtan clips=27/27 skel_hash=0xadc0ab8374d8398c
```

각 `.wanim`에 대해 converter exit code 0, clip channel/duration/ticks/keys nonzero, 해당 `.wskel`과 skeleton hash 일치를 확인했다. 이는 베이크 파일의 구조와 스켈레톤 호환성을 증명한다. 실제 렌더러가 프레임을 전진시키며 변형된 픽셀을 내는지는 수동 화면 검증 항목이다.

참고: 최초 solution target 명령 `/t:Client`는 solution에 해당 target이 없어 MSB4057로 종료되었다. 이는 소스 컴파일 실패가 아니며, 실제 client project를 직접 지정한 위 명령은 성공했다.

실행 확인: `Client/Bin/Debug`를 작업 디렉터리로 사용하면 시작 직후 정상 종료되며, vcxproj에 지정된 `C:\Users\user\Desktop\Winters`를 작업 디렉터리로 실행해야 한다. 해당 조건으로 `LOL` 창이 정상 응답 상태로 유지되는 것까지 확인했다(PID 54236).

## 4. 사용자 화면 검증 절차

1. 최신 `WintersGame.exe`에서 Editor의 Palette를 `LostArk Asset`으로 연다.
2. 기존에 저장된 발탄/스카우터는 옛 transform을 보존하므로, 위치 비교가 필요하면 삭제한 뒤 다시 배치한다.
3. 맵 메쉬 2개를 연속 배치하고 Hierarchy 개수가 클릭마다 1씩 증가하는지 본다.
4. `Valtan boss / MN_RPBF_01`과 `Scouter / transformation attack`을 각각 배치한다.
5. 배치 직후 해당 항목이 Hierarchy에서 선택되고 Inspector가 열리는지 본다.
6. 캐릭터 메쉬가 보이는지, Inspector의 animation 상태와 실제 포즈가 시간에 따라 변하는지 본다.
7. 이후 오브젝트 선택·Transform 조작은 viewport 피킹이 아니라 Hierarchy에서 수행한다.

## 5. 판정과 한계

- 발탄과 스카우터 애니메이션은 **바이너리 베이크 완료 및 구조 호환 PASS**다.
- 이번 수정은 "기존 배치물에 클릭이 가로막혀 새 placement가 생성되지 않는 문제"를 제거한다.
- `BottomCenter` 보정은 신규 배치에만 적용한다. 저장된 옛 placement를 암묵적으로 이동시키지 않는다.
- 실제 화면에서 발탄·스카우터가 나타나고 애니메이션이 전진하는 최종 판정은 사용자 캡처 이후 확정한다.
