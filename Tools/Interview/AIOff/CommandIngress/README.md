# AI-OFF Lab B — CommandIngress

목표는 세션 검증을 통과한 명령을 pending queue에 모으고, Move만 최신 입력으로 병합한 뒤 서버 tick이 결정론적 순서로 가져가게 하는 것입니다.

## 제한

- 제한 시간: 45분
- AI 코드 생성·완성 도구 사용 금지
- 제한 시간 전 `Server/Private/Game/CommandIngress.cpp`와 공개 원문 링크 열람 금지
- 수정 가능 파일: `CommandIngressLab.h`, `CommandIngressLab.cpp`
- 수정 금지 파일: `CommandIngressLabTests.cpp`, `Run-CommandIngressLab.ps1`

## 시작

저장소 루트 PowerShell에서 실행합니다.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File Tools\Interview\AIOff\CommandIngress\Run-CommandIngressLab.ps1
```

최초 상태는 컴파일되지만 테스트가 실패해야 정상입니다. 두 후보자 파일만 수정해 모든 테스트를 통과시키세요.

## 소유권 전제

이 Lab의 `Enqueue` 입력은 세션 sequence 검증을 이미 통과한 명령입니다. 중복·역행 sequence 거부는 제품 코드의 `CServerSessionHub`가 소유하고, 이 과제는 pending queue, Move 병합, drain 소유권, 정렬만 다룹니다.

## 필수 불변식

- 같은 session의 pending Move만 최신 Move로 교체한다.
- Skill과 Attack은 하나도 병합하지 않는다.
- 다른 session의 Move는 서로 독립적이다.
- drain 결과는 `(acceptedTick, sessionId, sequenceNum)` 오름차순이다.
- 정렬 key가 완전히 같으면 입력 순서를 유지한다.
- drain은 현재 queue를 비우고, 이후 enqueue와 소유권을 분리한다.
- 정렬은 mutex 밖에서 수행할 수 있어야 한다.
- 동시 enqueue에서 명령 유실이나 컨테이너 race가 없어야 한다.

같은 tick·session에서 `Move1 → Skill2 → Move3`가 들어오면 Move1만 제거되고, 최종 정렬 결과는 `[Skill2, Move3]`입니다.

## 통과 직후 90초 설명

1. Move는 병합해도 되고 Skill은 병합하면 안 되는 이유는?
2. 제자리 교체와 최종 실행 순서는 각각 누가 결정하는가?
3. mutex 안에서는 무엇만 하고, 정렬은 왜 밖으로 빼는가?
4. sequence 검증을 이 클래스 안에 중복 구현하지 않은 이유는?

## 시간 종료 후 비교

- 공개 원문: https://github.com/tnestyle70/Winters_Engine/blob/2aa67b0908857813c4d4753a9e0fbd0c099f924a/Server/Private/Game/CommandIngress.cpp#L17-L120

최초 통과 뒤 48시간 후 원본과 이전 답안을 보지 않고 다시 구현해 통과해야 `MASTERED`입니다.
