# Winters AI-OFF Interview Labs

공개 포트폴리오의 대표 코드 세 경로를 AI 없이 구현·수정·디버깅·설명하는 실전 패키지입니다.

## 진행 순서

| 순서 | 과제 | 시간 | 기준 상태 | 최초 통과 |
|---:|---|---:|---|---|
| 1 | [EntityHandle](EntityHandle/README.md) | 30분 | 1/6 PASS | 6/6 PASS |
| 2 | [CommandIngress](CommandIngress/README.md) | 45분 | 1/8 PASS | 8/8 PASS |
| 3 | [BasicAttack](BasicAttack/README.md) | 60분 + 압박 10분 | 0/11 PASS | 기본 11/11 + 압박 4/4 PASS |

## 공통 규칙

1. ChatGPT, Codex, Claude, Copilot과 생성형 코드 완성을 닫는다.
2. 원본 제품 코드와 이전 답안을 열지 않고 타이머를 시작한다.
3. 각 Lab의 후보자 `.h/.cpp`만 수정한다.
4. 컴파일 실패와 첫 테스트 실패부터 원인·가설·수정을 기록한다.
5. 통과 직후 자료 없이 90초 설명을 한다.
6. 시간 종료 뒤에만 고정 공개 커밋과 비교한다.
7. 48시간 뒤 무자료 재시험까지 통과해야 `MASTERED`로 기록한다.

실행·채점 기록은 Notion의 [AI-OFF 기술 면접 실전 랩](https://app.notion.com/p/3a5b8c3c75e281f38cc9e0dd32e53c98)에 남깁니다.

## 완료 판정

세 과제의 테스트 통과만으로는 부족합니다. 각 과제에서 다음을 모두 증명해야 합니다.

- 백지 구현
- 실패 로그를 이용한 디버깅
- 요구 변경 1건 반영
- 90초 구조·trade-off·경계 설명
- 48시간 뒤 재시험
