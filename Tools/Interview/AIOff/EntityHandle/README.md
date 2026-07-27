# AI-OFF Lab A — EntityHandle

목표는 기존 Winters 구현을 복사하는 것이 아니라, 삭제된 핸들이 재사용된 슬롯의 새 객체를 가리키지 못하게 하는 수명 규약을 백지에서 복원하는 것입니다.

## 제한

- 제한 시간: 30분
- AI 코드 생성·완성 도구 사용 금지
- 제한 시간 전 `Engine/Public/ECS/Entity.h`와 공개 원문 링크 열람 금지
- 수정 가능 파일: `EntityHandleLab.h`, `EntityHandleLab.cpp`
- 수정 금지 파일: `EntityHandleLabTests.cpp`, `Run-EntityHandleLab.ps1`

## 시작

저장소 루트 PowerShell에서 다음 명령을 실행합니다.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File Tools\Interview\AIOff\EntityHandle\Run-EntityHandleLab.ps1
```

최초 상태는 컴파일되지만 테스트가 실패해야 정상입니다. 두 후보자 파일만 수정해 모든 테스트를 통과시키세요.

## 필수 불변식

- index 0, generation 0, packed value 0은 invalid다.
- handle은 index와 generation을 함께 보존한다.
- 삭제한 슬롯은 재사용한다.
- 같은 index가 재사용되어도 새 handle은 이전 handle과 다르다.
- stale handle, 이중 삭제, 범위 밖 handle은 거절한다.
- 잘못된 handle이 다른 생존 객체를 손상시키지 않는다.

## 통과 직후 90초 설명

1. index만 저장하면 어떤 수명 버그가 생기는가?
2. 삭제와 재사용에서 generation은 언제 바뀌는가?
3. `TryResolve`가 O(1)인 이유는 무엇인가?
4. generation wrap-around가 실제 위험이 되는 조건은 무엇인가?

## 시간 종료 후 비교

- 공개 원문: https://github.com/tnestyle70/Winters_Engine/blob/2aa67b0908857813c4d4753a9e0fbd0c099f924a/Engine/Public/ECS/Entity.h#L1-L169
- 제품 회귀 검증: `Tools/VerifyEntityGeneration.ps1`

최초 통과만으로 `MASTERED`가 되지 않습니다. 48시간 뒤 원본과 이전 답안을 보지 않고 다시 구현해 통과해야 합니다.
