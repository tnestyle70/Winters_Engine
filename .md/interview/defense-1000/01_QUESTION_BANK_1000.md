# Winters 포트폴리오 완전 방어 1000문항

> 각 주제는 `동작 원리 → 한계 → 트레이드오프 → 선택·대안·AI 없이 증명` 네 문항으로 고정한다.
> 답안을 읽는 문서가 아니라 실제 코드 탐색·구두 설명·수정 시험에 쓰는 시험지다.

## D01. 공개 주장·포트폴리오 정직 경계

### D01-T01 · Winters를 1분 안에 정의하는 핵심 문제와 가치

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0001 [동작 원리] **Winters를 1분 안에 정의하는 핵심 문제와 가치**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0002 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **Winters를 1분 안에 정의하는 핵심 문제와 가치**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0003 [트레이드오프] **Winters를 1분 안에 정의하는 핵심 문제와 가치**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0004 [선택·대안·증명] **Winters를 1분 안에 정의하는 핵심 문제와 가치**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T02 · 1인 개발 범위와 Engine·Client·Server·Tools·Backend 소유권

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0005 [동작 원리] **1인 개발 범위와 Engine·Client·Server·Tools·Backend 소유권**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0006 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **1인 개발 범위와 Engine·Client·Server·Tools·Backend 소유권**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0007 [트레이드오프] **1인 개발 범위와 Engine·Client·Server·Tools·Backend 소유권**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0008 [선택·대안·증명] **1인 개발 범위와 Engine·Client·Server·Tools·Backend 소유권**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T03 · 30Hz 서버 권위 MOBA라는 표현의 정확한 의미

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0009 [동작 원리] **30Hz 서버 권위 MOBA라는 표현의 정확한 의미**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0010 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **30Hz 서버 권위 MOBA라는 표현의 정확한 의미**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0011 [트레이드오프] **30Hz 서버 권위 MOBA라는 표현의 정확한 의미**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0012 [선택·대안·증명] **30Hz 서버 권위 MOBA라는 표현의 정확한 의미**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T04 · 현재 HEAD와 과거 보존 실측을 분리하는 법

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0013 [동작 원리] **현재 HEAD와 과거 보존 실측을 분리하는 법**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0014 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **현재 HEAD와 과거 보존 실측을 분리하는 법**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0015 [트레이드오프] **현재 HEAD와 과거 보존 실측을 분리하는 법**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0016 [선택·대안·증명] **현재 HEAD와 과거 보존 실측을 분리하는 법**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T05 · 완료·부분 구현·실험·계획 네 상태의 구분

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0017 [동작 원리] **완료·부분 구현·실험·계획 네 상태의 구분**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0018 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **완료·부분 구현·실험·계획 네 상태의 구분**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0019 [트레이드오프] **완료·부분 구현·실험·계획 네 상태의 구분**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0020 [선택·대안·증명] **완료·부분 구현·실험·계획 네 상태의 구분**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T06 · 성능 수치의 분모·scope·percentile·표본 조건

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0021 [동작 원리] **성능 수치의 분모·scope·percentile·표본 조건**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0022 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **성능 수치의 분모·scope·percentile·표본 조건**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0023 [트레이드오프] **성능 수치의 분모·scope·percentile·표본 조건**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0024 [선택·대안·증명] **성능 수치의 분모·scope·percentile·표본 조건**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T07 · 공개 main 저장소에서 재현 가능한 주장과 로컬 전용 근거

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0025 [동작 원리] **공개 main 저장소에서 재현 가능한 주장과 로컬 전용 근거**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0026 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **공개 main 저장소에서 재현 가능한 주장과 로컬 전용 근거**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0027 [트레이드오프] **공개 main 저장소에서 재현 가능한 주장과 로컬 전용 근거**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0028 [선택·대안·증명] **공개 main 저장소에서 재현 가능한 주장과 로컬 전용 근거**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T08 · Notion 코드 캡처가 보여 주는 것과 보여 주지 못하는 것

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0029 [동작 원리] **Notion 코드 캡처가 보여 주는 것과 보여 주지 못하는 것**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0030 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **Notion 코드 캡처가 보여 주는 것과 보여 주지 못하는 것**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0031 [트레이드오프] **Notion 코드 캡처가 보여 주는 것과 보여 주지 못하는 것**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0032 [선택·대안·증명] **Notion 코드 캡처가 보여 주는 것과 보여 주지 못하는 것**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T09 · 개인 구현·팀 구현·통합 기여를 분리해 말하는 법

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0033 [동작 원리] **개인 구현·팀 구현·통합 기여를 분리해 말하는 법**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0034 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **개인 구현·팀 구현·통합 기여를 분리해 말하는 법**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0035 [트레이드오프] **개인 구현·팀 구현·통합 기여를 분리해 말하는 법**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0036 [선택·대안·증명] **개인 구현·팀 구현·통합 기여를 분리해 말하는 법**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D01-T10 · AI 보조 산출물과 본인 이해·수정 능력의 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`
- 과장 금지선: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.

- Q0037 [동작 원리] **AI 보조 산출물과 본인 이해·수정 능력의 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0038 [한계] `.md/interview/resume.md`, `.md/interview/experience-projects.md`, `.md/interview/engine/CONQUEST_FINAL_INTERVIEW_PLAYBOOK.md`에서 **AI 보조 산출물과 본인 이해·수정 능력의 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0039 [트레이드오프] **AI 보조 산출물과 본인 이해·수정 능력의 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재 코드, 과거 보존 실측, 미완성 계획을 구분하고 수치의 분모·빌드·입력·기준일을 먼저 말한다.
- Q0040 [선택·대안·증명] **AI 보조 산출물과 본인 이해·수정 능력의 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D02. C++ 언어·객체 모델

### D02-T01 · 값·참조·포인터 전달과 API 소유권 표현

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0041 [동작 원리] **값·참조·포인터 전달과 API 소유권 표현**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0042 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **값·참조·포인터 전달과 API 소유권 표현**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0043 [트레이드오프] **값·참조·포인터 전달과 API 소유권 표현**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0044 [선택·대안·증명] **값·참조·포인터 전달과 API 소유권 표현**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T02 · 자동 저장 기간·동적 저장 기간·RAII

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0045 [동작 원리] **자동 저장 기간·동적 저장 기간·RAII**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0046 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **자동 저장 기간·동적 저장 기간·RAII**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0047 [트레이드오프] **자동 저장 기간·동적 저장 기간·RAII**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0048 [선택·대안·증명] **자동 저장 기간·동적 저장 기간·RAII**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T03 · Rule of Zero·Three·Five와 자원 소유 클래스

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0049 [동작 원리] **Rule of Zero·Three·Five와 자원 소유 클래스**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0050 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **Rule of Zero·Three·Five와 자원 소유 클래스**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0051 [트레이드오프] **Rule of Zero·Three·Five와 자원 소유 클래스**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0052 [선택·대안·증명] **Rule of Zero·Three·Five와 자원 소유 클래스**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T04 · 복사 생성·이동 생성·copy elision

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0053 [동작 원리] **복사 생성·이동 생성·copy elision**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0054 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **복사 생성·이동 생성·copy elision**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0055 [트레이드오프] **복사 생성·이동 생성·copy elision**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0056 [선택·대안·증명] **복사 생성·이동 생성·copy elision**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T05 · virtual dispatch·vtable·virtual destructor

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0057 [동작 원리] **virtual dispatch·vtable·virtual destructor**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0058 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **virtual dispatch·vtable·virtual destructor**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0059 [트레이드오프] **virtual dispatch·vtable·virtual destructor**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0060 [선택·대안·증명] **virtual dispatch·vtable·virtual destructor**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T06 · template·concept·컴파일 타임 다형성

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0061 [동작 원리] **template·concept·컴파일 타임 다형성**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0062 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **template·concept·컴파일 타임 다형성**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0063 [트레이드오프] **template·concept·컴파일 타임 다형성**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0064 [선택·대안·증명] **template·concept·컴파일 타임 다형성**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T07 · const·constexpr·const correctness

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0065 [동작 원리] **const·constexpr·const correctness**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0066 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **const·constexpr·const correctness**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0067 [트레이드오프] **const·constexpr·const correctness**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0068 [선택·대안·증명] **const·constexpr·const correctness**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T08 · static_cast·dynamic_cast·reinterpret_cast와 UB

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0069 [동작 원리] **static_cast·dynamic_cast·reinterpret_cast와 UB**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0070 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **static_cast·dynamic_cast·reinterpret_cast와 UB**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0071 [트레이드오프] **static_cast·dynamic_cast·reinterpret_cast와 UB**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0072 [선택·대안·증명] **static_cast·dynamic_cast·reinterpret_cast와 UB**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T09 · 정렬·padding·표준 레이아웃·직렬화 ABI

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0073 [동작 원리] **정렬·padding·표준 레이아웃·직렬화 ABI**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0074 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **정렬·padding·표준 레이아웃·직렬화 ABI**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0075 [트레이드오프] **정렬·padding·표준 레이아웃·직렬화 ABI**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0076 [선택·대안·증명] **정렬·padding·표준 레이아웃·직렬화 ABI**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D02-T10 · 예외·noexcept·오류 코드·결과 타입 선택

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`
- 과장 금지선: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.

- Q0077 [동작 원리] **예외·noexcept·오류 코드·결과 타입 선택**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0078 [한계] `.md/interview/cpp.md`, `Engine/Public/ECS/Entity.h`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`에서 **예외·noexcept·오류 코드·결과 타입 선택**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0079 [트레이드오프] **예외·noexcept·오류 코드·결과 타입 선택**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 언어 일반론만 말하지 말고 Winters의 한 사용처와 undefined behavior 또는 ABI 위험을 함께 설명한다.
- Q0080 [선택·대안·증명] **예외·noexcept·오류 코드·결과 타입 선택**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D03. 수명·메모리·소유권

### D03-T01 · unique_ptr의 단일 소유권과 이동

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0081 [동작 원리] **unique_ptr의 단일 소유권과 이동**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0082 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **unique_ptr의 단일 소유권과 이동**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0083 [트레이드오프] **unique_ptr의 단일 소유권과 이동**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0084 [선택·대안·증명] **unique_ptr의 단일 소유권과 이동**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T02 · shared_ptr control block과 비용

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0085 [동작 원리] **shared_ptr control block과 비용**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0086 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **shared_ptr control block과 비용**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0087 [트레이드오프] **shared_ptr control block과 비용**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0088 [선택·대안·증명] **shared_ptr control block과 비용**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T03 · weak_ptr로 순환 참조와 비동기 관찰 해결

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0089 [동작 원리] **weak_ptr로 순환 참조와 비동기 관찰 해결**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0090 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **weak_ptr로 순환 참조와 비동기 관찰 해결**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0091 [트레이드오프] **weak_ptr로 순환 참조와 비동기 관찰 해결**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0092 [선택·대안·증명] **weak_ptr로 순환 참조와 비동기 관찰 해결**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T04 · raw pointer를 비소유 관찰자로 제한하는 규약

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0093 [동작 원리] **raw pointer를 비소유 관찰자로 제한하는 규약**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0094 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **raw pointer를 비소유 관찰자로 제한하는 규약**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0095 [트레이드오프] **raw pointer를 비소유 관찰자로 제한하는 규약**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0096 [선택·대안·증명] **raw pointer를 비소유 관찰자로 제한하는 규약**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T05 · shared_ptr control block의 thread-safe와 객체 thread-safe 차이

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0097 [동작 원리] **shared_ptr control block의 thread-safe와 객체 thread-safe 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0098 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **shared_ptr control block의 thread-safe와 객체 thread-safe 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0099 [트레이드오프] **shared_ptr control block의 thread-safe와 객체 thread-safe 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0100 [선택·대안·증명] **shared_ptr control block의 thread-safe와 객체 thread-safe 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T06 · 메모리 풀·arena·일반 heap의 선택 기준

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0101 [동작 원리] **메모리 풀·arena·일반 heap의 선택 기준**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0102 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **메모리 풀·arena·일반 heap의 선택 기준**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0103 [트레이드오프] **메모리 풀·arena·일반 heap의 선택 기준**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0104 [선택·대안·증명] **메모리 풀·arena·일반 heap의 선택 기준**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T07 · 캐시 지역성·false sharing·AoS와 SoA

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0105 [동작 원리] **캐시 지역성·false sharing·AoS와 SoA**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0106 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **캐시 지역성·false sharing·AoS와 SoA**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0107 [트레이드오프] **캐시 지역성·false sharing·AoS와 SoA**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0108 [선택·대안·증명] **캐시 지역성·false sharing·AoS와 SoA**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T08 · generation handle과 ABA·wrap-around 위험

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0109 [동작 원리] **generation handle과 ABA·wrap-around 위험**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0110 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **generation handle과 ABA·wrap-around 위험**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0111 [트레이드오프] **generation handle과 ABA·wrap-around 위험**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0112 [선택·대안·증명] **generation handle과 ABA·wrap-around 위험**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T09 · GPU·리소스 수명과 deferred destruction

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0113 [동작 원리] **GPU·리소스 수명과 deferred destruction**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0114 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **GPU·리소스 수명과 deferred destruction**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0115 [트레이드오프] **GPU·리소스 수명과 deferred destruction**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0116 [선택·대안·증명] **GPU·리소스 수명과 deferred destruction**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D03-T10 · 종료 순서에서 producer를 먼저 닫고 consumer를 나중에 파괴하는 원칙

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`
- 과장 금지선: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.

- Q0117 [동작 원리] **종료 순서에서 producer를 먼저 닫고 consumer를 나중에 파괴하는 원칙**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0118 [한계] `.md/interview/engine/CONQUEST_05_LIFETIME_OWNERSHIP_MEMORY.md`, `Engine/Public/ECS/Entity.h`, `Engine/Private/Resource/ResourceCache.cpp`에서 **종료 순서에서 producer를 먼저 닫고 consumer를 나중에 파괴하는 원칙**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0119 [트레이드오프] **종료 순서에서 producer를 먼저 닫고 consumer를 나중에 파괴하는 원칙**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: shared_ptr 사용 자체를 안전성으로 등치하지 않고 객체 수명, 스레드 안전성, 파괴 순서를 따로 검증한다.
- Q0120 [선택·대안·증명] **종료 순서에서 producer를 먼저 닫고 consumer를 나중에 파괴하는 원칙**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D04. 자료구조·알고리즘

### D04-T01 · vector·list·deque의 메모리 배치와 iterator invalidation

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0121 [동작 원리] **vector·list·deque의 메모리 배치와 iterator invalidation**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0122 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **vector·list·deque의 메모리 배치와 iterator invalidation**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0123 [트레이드오프] **vector·list·deque의 메모리 배치와 iterator invalidation**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0124 [선택·대안·증명] **vector·list·deque의 메모리 배치와 iterator invalidation**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T02 · hash table의 충돌·load factor·rehash

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0125 [동작 원리] **hash table의 충돌·load factor·rehash**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0126 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **hash table의 충돌·load factor·rehash**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0127 [트레이드오프] **hash table의 충돌·load factor·rehash**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0128 [선택·대안·증명] **hash table의 충돌·load factor·rehash**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T03 · balanced tree와 ordered query

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0129 [동작 원리] **balanced tree와 ordered query**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0130 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **balanced tree와 ordered query**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0131 [트레이드오프] **balanced tree와 ordered query**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0132 [선택·대안·증명] **balanced tree와 ordered query**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T04 · heap·priority queue와 A* open set

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0133 [동작 원리] **heap·priority queue와 A* open set**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0134 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **heap·priority queue와 A* open set**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0135 [트레이드오프] **heap·priority queue와 A* open set**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0136 [선택·대안·증명] **heap·priority queue와 A* open set**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T05 · sparse set의 조회·순회·삭제 복잡도

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0137 [동작 원리] **sparse set의 조회·순회·삭제 복잡도**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0138 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **sparse set의 조회·순회·삭제 복잡도**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0139 [트레이드오프] **sparse set의 조회·순회·삭제 복잡도**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0140 [선택·대안·증명] **sparse set의 조회·순회·삭제 복잡도**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T06 · bitset·bit packing과 NavGrid 메모리

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0141 [동작 원리] **bitset·bit packing과 NavGrid 메모리**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0142 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **bitset·bit packing과 NavGrid 메모리**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0143 [트레이드오프] **bitset·bit packing과 NavGrid 메모리**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0144 [선택·대안·증명] **bitset·bit packing과 NavGrid 메모리**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T07 · graph 표현과 4방향·8방향 A*

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0145 [동작 원리] **graph 표현과 4방향·8방향 A***: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0146 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **graph 표현과 4방향·8방향 A***의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0147 [트레이드오프] **graph 표현과 4방향·8방향 A***을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0148 [선택·대안·증명] **graph 표현과 4방향·8방향 A***을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T08 · stable sort·불안정 sort·결정론적 tie-break

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0149 [동작 원리] **stable sort·불안정 sort·결정론적 tie-break**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0150 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **stable sort·불안정 sort·결정론적 tie-break**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0151 [트레이드오프] **stable sort·불안정 sort·결정론적 tie-break**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0152 [선택·대안·증명] **stable sort·불안정 sort·결정론적 tie-break**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T09 · amortized complexity와 실시간 frame budget

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0153 [동작 원리] **amortized complexity와 실시간 frame budget**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0154 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **amortized complexity와 실시간 frame budget**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0155 [트레이드오프] **amortized complexity와 실시간 frame budget**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0156 [선택·대안·증명] **amortized complexity와 실시간 frame budget**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D04-T10 · 점근 복잡도와 cache locality가 충돌할 때의 판단

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`
- 과장 금지선: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.

- Q0157 [동작 원리] **점근 복잡도와 cache locality가 충돌할 때의 판단**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0158 [한계] `.md/interview/data-structures-algorithms.md`, `Engine/Public/ECS/ComponentStore.h`, `Engine/Public/Manager/Navigation/NavGrid.h`에서 **점근 복잡도와 cache locality가 충돌할 때의 판단**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0159 [트레이드오프] **점근 복잡도와 cache locality가 충돌할 때의 판단**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Big-O만 답하지 말고 데이터 크기, 메모리 배치, 최악 입력, Winters 사용처를 함께 제시한다.
- Q0160 [선택·대안·증명] **점근 복잡도와 cache locality가 충돌할 때의 판단**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D05. OS·동시성·스케줄링 기초

### D05-T01 · process·thread·address space 차이

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0161 [동작 원리] **process·thread·address space 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0162 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **process·thread·address space 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0163 [트레이드오프] **process·thread·address space 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0164 [선택·대안·증명] **process·thread·address space 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T02 · context switch·kernel transition·scheduling 비용

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0165 [동작 원리] **context switch·kernel transition·scheduling 비용**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0166 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **context switch·kernel transition·scheduling 비용**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0167 [트레이드오프] **context switch·kernel transition·scheduling 비용**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0168 [선택·대안·증명] **context switch·kernel transition·scheduling 비용**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T03 · mutex·spinlock·atomic의 선택 기준

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0169 [동작 원리] **mutex·spinlock·atomic의 선택 기준**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0170 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **mutex·spinlock·atomic의 선택 기준**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0171 [트레이드오프] **mutex·spinlock·atomic의 선택 기준**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0172 [선택·대안·증명] **mutex·spinlock·atomic의 선택 기준**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T04 · C++ memory order와 acquire-release

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0173 [동작 원리] **C++ memory order와 acquire-release**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0174 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **C++ memory order와 acquire-release**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0175 [트레이드오프] **C++ memory order와 acquire-release**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0176 [선택·대안·증명] **C++ memory order와 acquire-release**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T05 · condition_variable의 predicate와 spurious wakeup

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0177 [동작 원리] **condition_variable의 predicate와 spurious wakeup**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0178 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **condition_variable의 predicate와 spurious wakeup**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0179 [트레이드오프] **condition_variable의 predicate와 spurious wakeup**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0180 [선택·대안·증명] **condition_variable의 predicate와 spurious wakeup**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T06 · deadlock 네 조건과 lock ordering

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0181 [동작 원리] **deadlock 네 조건과 lock ordering**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0182 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **deadlock 네 조건과 lock ordering**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0183 [트레이드오프] **deadlock 네 조건과 lock ordering**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0184 [선택·대안·증명] **deadlock 네 조건과 lock ordering**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T07 · cache line·false sharing·contention

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0185 [동작 원리] **cache line·false sharing·contention**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0186 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **cache line·false sharing·contention**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0187 [트레이드오프] **cache line·false sharing·contention**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0188 [선택·대안·증명] **cache line·false sharing·contention**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T08 · producer-consumer queue와 backpressure

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0189 [동작 원리] **producer-consumer queue와 backpressure**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0190 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **producer-consumer queue와 backpressure**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0191 [트레이드오프] **producer-consumer queue와 backpressure**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0192 [선택·대안·증명] **producer-consumer queue와 backpressure**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T09 · persistent thread pool과 매번 thread 생성의 차이

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0193 [동작 원리] **persistent thread pool과 매번 thread 생성의 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0194 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **persistent thread pool과 매번 thread 생성의 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0195 [트레이드오프] **persistent thread pool과 매번 thread 생성의 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0196 [선택·대안·증명] **persistent thread pool과 매번 thread 생성의 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D05-T10 · fiber·coroutine·OS thread의 역할 구분

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`
- 과장 금지선: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.

- Q0197 [동작 원리] **fiber·coroutine·OS thread의 역할 구분**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0198 [한계] `.md/interview/os-systems-programming.md`, `.md/interview/computer-architecture.md`, `Engine/Public/Core/JobSystem.h`에서 **fiber·coroutine·OS thread의 역할 구분**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0199 [트레이드오프] **fiber·coroutine·OS thread의 역할 구분**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 병렬화 가능성과 실제 이득을 구분하고, happens-before·대기·경합·종료 규약을 명시한다.
- Q0200 [선택·대안·증명] **fiber·coroutine·OS thread의 역할 구분**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D06. Frame·Tick·Game Loop

### D06-T01 · render frame과 simulation tick의 차이

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0201 [동작 원리] **render frame과 simulation tick의 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0202 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **render frame과 simulation tick의 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0203 [트레이드오프] **render frame과 simulation tick의 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0204 [선택·대안·증명] **render frame과 simulation tick의 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T02 · fixed timestep accumulator의 입력·누적·소비

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0205 [동작 원리] **fixed timestep accumulator의 입력·누적·소비**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0206 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **fixed timestep accumulator의 입력·누적·소비**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0207 [트레이드오프] **fixed timestep accumulator의 입력·누적·소비**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0208 [선택·대안·증명] **fixed timestep accumulator의 입력·누적·소비**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T03 · 30Hz에서 33.333ms 예산이 나오는 이유

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0209 [동작 원리] **30Hz에서 33.333ms 예산이 나오는 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0210 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **30Hz에서 33.333ms 예산이 나오는 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0211 [트레이드오프] **30Hz에서 33.333ms 예산이 나오는 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0212 [선택·대안·증명] **30Hz에서 33.333ms 예산이 나오는 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T04 · input sampling과 command 생성 시점

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0213 [동작 원리] **input sampling과 command 생성 시점**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0214 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **input sampling과 command 생성 시점**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0215 [트레이드오프] **input sampling과 command 생성 시점**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0216 [선택·대안·증명] **input sampling과 command 생성 시점**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T05 · 권위 simulation system 실행 순서

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0217 [동작 원리] **권위 simulation system 실행 순서**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0218 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **권위 simulation system 실행 순서**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0219 [트레이드오프] **권위 simulation system 실행 순서**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0220 [선택·대안·증명] **권위 simulation system 실행 순서**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T06 · snapshot 사이 client interpolation

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0221 [동작 원리] **snapshot 사이 client interpolation**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0222 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **snapshot 사이 client interpolation**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0223 [트레이드오프] **snapshot 사이 client interpolation**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0224 [선택·대안·증명] **snapshot 사이 client interpolation**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T07 · spiral of death와 catch-up 제한

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0225 [동작 원리] **spiral of death와 catch-up 제한**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0226 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **spiral of death와 catch-up 제한**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0227 [트레이드오프] **spiral of death와 catch-up 제한**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0228 [선택·대안·증명] **spiral of death와 catch-up 제한**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T08 · pause·time scale·wall clock과 simulation clock

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0229 [동작 원리] **pause·time scale·wall clock과 simulation clock**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0230 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **pause·time scale·wall clock과 simulation clock**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0231 [트레이드오프] **pause·time scale·wall clock과 simulation clock**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0232 [선택·대안·증명] **pause·time scale·wall clock과 simulation clock**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T09 · CEngineApp::Run과 CGameRoom::Tick의 분리

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0233 [동작 원리] **CEngineApp::Run과 CGameRoom::Tick의 분리**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0234 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **CEngineApp::Run과 CGameRoom::Tick의 분리**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0235 [트레이드오프] **CEngineApp::Run과 CGameRoom::Tick의 분리**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0236 [선택·대안·증명] **CEngineApp::Run과 CGameRoom::Tick의 분리**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D06-T10 · tick overrun을 median·p95·p99로 읽는 법

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`
- 과장 금지선: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.

- Q0237 [동작 원리] **tick overrun을 median·p95·p99로 읽는 법**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0238 [한계] `.md/interview/engine/CONQUEST_01_FRAME_TICK_GAME_LOOP.md`, `Engine/Private/Framework/CEngineApp.cpp`, `Server/Private/Game/GameRoomTick.cpp`에서 **tick overrun을 median·p95·p99로 읽는 법**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0239 [트레이드오프] **tick overrun을 median·p95·p99로 읽는 법**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client frame과 Server fixed tick을 섞지 않고 30Hz의 33.333ms 예산과 실제 측정 scope를 구분한다.
- Q0240 [선택·대안·증명] **tick overrun을 median·p95·p99로 읽는 법**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D07. Engine 계층·의존성 경계

### D07-T01 · Engine·Shared·Client·Server·Tools 다섯 계층의 책임

- 우선순위: `P0`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0241 [동작 원리] **Engine·Shared·Client·Server·Tools 다섯 계층의 책임**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0242 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **Engine·Shared·Client·Server·Tools 다섯 계층의 책임**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0243 [트레이드오프] **Engine·Shared·Client·Server·Tools 다섯 계층의 책임**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0244 [선택·대안·증명] **Engine·Shared·Client·Server·Tools 다섯 계층의 책임**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T02 · 누가 authoritative truth를 소유하는가

- 우선순위: `P0`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0245 [동작 원리] **누가 authoritative truth를 소유하는가**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0246 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **누가 authoritative truth를 소유하는가**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0247 [트레이드오프] **누가 authoritative truth를 소유하는가**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0248 [선택·대안·증명] **누가 authoritative truth를 소유하는가**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T03 · Shared/GameSim에서 DX·Engine·Client 타입을 금지하는 이유

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0249 [동작 원리] **Shared/GameSim에서 DX·Engine·Client 타입을 금지하는 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0250 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **Shared/GameSim에서 DX·Engine·Client 타입을 금지하는 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0251 [트레이드오프] **Shared/GameSim에서 DX·Engine·Client 타입을 금지하는 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0252 [선택·대안·증명] **Shared/GameSim에서 DX·Engine·Client 타입을 금지하는 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T04 · Server가 Client visual code를 참조하면 생기는 문제

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0253 [동작 원리] **Server가 Client visual code를 참조하면 생기는 문제**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0254 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **Server가 Client visual code를 참조하면 생기는 문제**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0255 [트레이드오프] **Server가 Client visual code를 참조하면 생기는 문제**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0256 [선택·대안·증명] **Server가 Client visual code를 참조하면 생기는 문제**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T05 · Client가 권위 결과를 직접 만드는 legacy 경로의 위험

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0257 [동작 원리] **Client가 권위 결과를 직접 만드는 legacy 경로의 위험**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0258 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **Client가 권위 결과를 직접 만드는 legacy 경로의 위험**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0259 [트레이드오프] **Client가 권위 결과를 직접 만드는 legacy 경로의 위험**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0260 [선택·대안·증명] **Client가 권위 결과를 직접 만드는 legacy 경로의 위험**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T06 · RHI interface와 backend private 구현의 dependency inversion

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0261 [동작 원리] **RHI interface와 backend private 구현의 dependency inversion**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0262 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **RHI interface와 backend private 구현의 dependency inversion**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0263 [트레이드오프] **RHI interface와 backend private 구현의 dependency inversion**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0264 [선택·대안·증명] **RHI interface와 backend private 구현의 dependency inversion**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T07 · 정적 경계 검사와 build target으로 규칙을 강제하는 법

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0265 [동작 원리] **정적 경계 검사와 build target으로 규칙을 강제하는 법**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0266 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **정적 경계 검사와 build target으로 규칙을 강제하는 법**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0267 [트레이드오프] **정적 경계 검사와 build target으로 규칙을 강제하는 법**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0268 [선택·대안·증명] **정적 경계 검사와 build target으로 규칙을 강제하는 법**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T08 · runtime resource를 Client/Bin/Resource 하나로 고정한 이유

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0269 [동작 원리] **runtime resource를 Client/Bin/Resource 하나로 고정한 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0270 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **runtime resource를 Client/Bin/Resource 하나로 고정한 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0271 [트레이드오프] **runtime resource를 Client/Bin/Resource 하나로 고정한 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0272 [선택·대안·증명] **runtime resource를 Client/Bin/Resource 하나로 고정한 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T09 · 새 기능의 올바른 owner를 결정하는 질문

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0273 [동작 원리] **새 기능의 올바른 owner를 결정하는 질문**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0274 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **새 기능의 올바른 owner를 결정하는 질문**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0275 [트레이드오프] **새 기능의 올바른 owner를 결정하는 질문**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0276 [선택·대안·증명] **새 기능의 올바른 owner를 결정하는 질문**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D07-T10 · 경계를 넘는 변경을 작은 adapter로 격리하는 법

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`
- 과장 금지선: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.

- Q0277 [동작 원리] **경계를 넘는 변경을 작은 adapter로 격리하는 법**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0278 [한계] `.md/architecture/WINTERS_CODEBASE_COMPASS.md`, `Tools/Harness/Check-SharedBoundary.ps1`, `CLAUDE_Legacy.md`에서 **경계를 넘는 변경을 작은 adapter로 격리하는 법**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0279 [트레이드오프] **경계를 넘는 변경을 작은 adapter로 격리하는 법**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Engine은 범용 기능, Shared/GameSim은 결정론적 규칙, Server는 truth, Client는 표현이라는 방향을 깨지 않는다.
- Q0280 [선택·대안·증명] **경계를 넘는 변경을 작은 adapter로 격리하는 법**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D08. ECS·EntityHandle

### D08-T01 · index+generation EntityHandle의 표현과 invalid 값

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0281 [동작 원리] **index+generation EntityHandle의 표현과 invalid 값**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0282 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **index+generation EntityHandle의 표현과 invalid 값**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0283 [트레이드오프] **index+generation EntityHandle의 표현과 invalid 값**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0284 [선택·대안·증명] **index+generation EntityHandle의 표현과 invalid 값**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T02 · sparse·dense·data 배열의 대응 관계

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0285 [동작 원리] **sparse·dense·data 배열의 대응 관계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0286 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **sparse·dense·data 배열의 대응 관계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0287 [트레이드오프] **sparse·dense·data 배열의 대응 관계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0288 [선택·대안·증명] **sparse·dense·data 배열의 대응 관계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T03 · Entity create·destroy·free-list 재사용

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0289 [동작 원리] **Entity create·destroy·free-list 재사용**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0290 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **Entity create·destroy·free-list 재사용**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0291 [트레이드오프] **Entity create·destroy·free-list 재사용**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0292 [선택·대안·증명] **Entity create·destroy·free-list 재사용**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T04 · swap-remove가 dense index를 갱신하는 과정

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0293 [동작 원리] **swap-remove가 dense index를 갱신하는 과정**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0294 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **swap-remove가 dense index를 갱신하는 과정**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0295 [트레이드오프] **swap-remove가 dense index를 갱신하는 과정**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0296 [선택·대안·증명] **swap-remove가 dense index를 갱신하는 과정**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T05 · generation 증가와 stale handle 거절

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0297 [동작 원리] **generation 증가와 stale handle 거절**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0298 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **generation 증가와 stale handle 거절**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0299 [트레이드오프] **generation 증가와 stale handle 거절**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0300 [선택·대안·증명] **generation 증가와 stale handle 거절**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T06 · generation wrap-around의 현실적 위험과 완화

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0301 [동작 원리] **generation wrap-around의 현실적 위험과 완화**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0302 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **generation wrap-around의 현실적 위험과 완화**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0303 [트레이드오프] **generation wrap-around의 현실적 위험과 완화**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0304 [선택·대안·증명] **generation wrap-around의 현실적 위험과 완화**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T07 · component add·get·remove의 불변식

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0305 [동작 원리] **component add·get·remove의 불변식**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0306 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **component add·get·remove의 불변식**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0307 [트레이드오프] **component add·get·remove의 불변식**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0308 [선택·대안·증명] **component add·get·remove의 불변식**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T08 · system iteration과 component query

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0309 [동작 원리] **system iteration과 component query**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0310 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **system iteration과 component query**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0311 [트레이드오프] **system iteration과 component query**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0312 [선택·대안·증명] **system iteration과 component query**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T09 · deferred destruction·command buffer가 필요한 이유

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0313 [동작 원리] **deferred destruction·command buffer가 필요한 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0314 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **deferred destruction·command buffer가 필요한 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0315 [트레이드오프] **deferred destruction·command buffer가 필요한 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0316 [선택·대안·증명] **deferred destruction·command buffer가 필요한 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D08-T10 · ECS와 GameObject/OOP 혼합 구조의 trade-off

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`
- 과장 금지선: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.

- Q0317 [동작 원리] **ECS와 GameObject/OOP 혼합 구조의 trade-off**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0318 [한계] `.md/interview/engine/CONQUEST_04_ECS_ENTITY_HANDLE.md`, `Engine/Public/ECS/Entity.h`, `Engine/Public/ECS/ComponentStore.h`, `Tools/Interview/AIOff/EntityHandle/README.md`에서 **ECS와 GameObject/OOP 혼합 구조의 trade-off**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0319 [트레이드오프] **ECS와 GameObject/OOP 혼합 구조의 trade-off**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: ECS 성능 향상률을 임의로 주장하지 않고 O(1) 구조, 수명 안전성, stale rejection을 증명한다.
- Q0320 [선택·대안·증명] **ECS와 GameObject/OOP 혼합 구조의 trade-off**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D09. JobSystem·Scheduler

### D09-T01 · job 제출부터 worker 실행까지의 전체 흐름

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0321 [동작 원리] **job 제출부터 worker 실행까지의 전체 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0322 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **job 제출부터 worker 실행까지의 전체 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0323 [트레이드오프] **job 제출부터 worker 실행까지의 전체 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0324 [선택·대안·증명] **job 제출부터 worker 실행까지의 전체 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T02 · Chase-Lev owner push-pop과 thief steal

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0325 [동작 원리] **Chase-Lev owner push-pop과 thief steal**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0326 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **Chase-Lev owner push-pop과 thief steal**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0327 [트레이드오프] **Chase-Lev owner push-pop과 thief steal**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0328 [선택·대안·증명] **Chase-Lev owner push-pop과 thief steal**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T03 · last-item race와 memory ordering

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0329 [동작 원리] **last-item race와 memory ordering**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0330 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **last-item race와 memory ordering**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0331 [트레이드오프] **last-item race와 memory ordering**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0332 [선택·대안·증명] **last-item race와 memory ordering**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T04 · persistent worker lifecycle과 shutdown

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0333 [동작 원리] **persistent worker lifecycle과 shutdown**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0334 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **persistent worker lifecycle과 shutdown**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0335 [트레이드오프] **persistent worker lifecycle과 shutdown**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0336 [선택·대안·증명] **persistent worker lifecycle과 shutdown**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T05 · worker별 pooled fiber와 stack 수명

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0337 [동작 원리] **worker별 pooled fiber와 stack 수명**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0338 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **worker별 pooled fiber와 stack 수명**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0339 [트레이드오프] **worker별 pooled fiber와 stack 수명**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0340 [선택·대안·증명] **worker별 pooled fiber와 stack 수명**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T06 · counter wait·wake와 nested wait

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0341 [동작 원리] **counter wait·wake와 nested wait**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0342 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **counter wait·wake와 nested wait**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0343 [트레이드오프] **counter wait·wake와 nested wait**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0344 [선택·대안·증명] **counter wait·wake와 nested wait**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T07 · SystemAccess 기반 dependency batch 구성

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0345 [동작 원리] **SystemAccess 기반 dependency batch 구성**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0346 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **SystemAccess 기반 dependency batch 구성**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0347 [트레이드오프] **SystemAccess 기반 dependency batch 구성**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0348 [선택·대안·증명] **SystemAccess 기반 dependency batch 구성**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T08 · 결정론이 필요한 writer system과 병렬 read-only system 분리

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0349 [동작 원리] **결정론이 필요한 writer system과 병렬 read-only system 분리**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0350 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **결정론이 필요한 writer system과 병렬 read-only system 분리**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0351 [트레이드오프] **결정론이 필요한 writer system과 병렬 read-only system 분리**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0352 [선택·대안·증명] **결정론이 필요한 writer system과 병렬 read-only system 분리**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T09 · 작은 job에서 scheduling 고정비가 이득을 먹는 이유

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0353 [동작 원리] **작은 job에서 scheduling 고정비가 이득을 먹는 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0354 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **작은 job에서 scheduling 고정비가 이득을 먹는 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0355 [트레이드오프] **작은 job에서 scheduling 고정비가 이득을 먹는 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0356 [선택·대안·증명] **작은 job에서 scheduling 고정비가 이득을 먹는 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D09-T10 · Client 실제 Scheduler 수치와 Server 미연결 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`
- 과장 금지선: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.

- Q0357 [동작 원리] **Client 실제 Scheduler 수치와 Server 미연결 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0358 [한계] `.md/interview/engine/CONQUEST_06_JOBSYSTEM_SCHEDULER.md`, `Engine/Public/Core/JobSystem.h`, `Engine/Private/Core/JobSystem.cpp`, `Engine/Public/Core/JobSystem/WorkStealingDeque.h`, `Tools/Harness/RunJobSystemStress.ps1`에서 **Client 실제 Scheduler 수치와 Server 미연결 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0359 [트레이드오프] **Client 실제 Scheduler 수치와 Server 미연결 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 합성 throughput과 실제 frame 개선을 구분하며 Server GameRoom workload는 아직 Submit/Wait 병렬화되지 않았다고 밝힌다.
- Q0360 [선택·대안·증명] **Client 실제 Scheduler 수치와 Server 미연결 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D10. Renderer·RHI·GPU 파이프라인

### D10-T01 · Renderer·RHI·backend 세 책임의 구분

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0361 [동작 원리] **Renderer·RHI·backend 세 책임의 구분**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0362 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **Renderer·RHI·backend 세 책임의 구분**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0363 [트레이드오프] **Renderer·RHI·backend 세 책임의 구분**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0364 [선택·대안·증명] **Renderer·RHI·backend 세 책임의 구분**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T02 · IRHIDevice가 소유해야 하는 생성·capability 계약

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0365 [동작 원리] **IRHIDevice가 소유해야 하는 생성·capability 계약**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0366 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **IRHIDevice가 소유해야 하는 생성·capability 계약**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0367 [트레이드오프] **IRHIDevice가 소유해야 하는 생성·capability 계약**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0368 [선택·대안·증명] **IRHIDevice가 소유해야 하는 생성·capability 계약**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T03 · IRHICommandList의 기록·제출 경계

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0369 [동작 원리] **IRHICommandList의 기록·제출 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0370 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **IRHICommandList의 기록·제출 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0371 [트레이드오프] **IRHICommandList의 기록·제출 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0372 [선택·대안·증명] **IRHICommandList의 기록·제출 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T04 · buffer·texture·view·sampler 자원 모델

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0373 [동작 원리] **buffer·texture·view·sampler 자원 모델**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0374 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **buffer·texture·view·sampler 자원 모델**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0375 [트레이드오프] **buffer·texture·view·sampler 자원 모델**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0376 [선택·대안·증명] **buffer·texture·view·sampler 자원 모델**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T05 · shader·bind group·resource table 계약

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0377 [동작 원리] **shader·bind group·resource table 계약**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0378 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **shader·bind group·resource table 계약**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0379 [트레이드오프] **shader·bind group·resource table 계약**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0380 [선택·대안·증명] **shader·bind group·resource table 계약**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T06 · pipeline state와 render pass 상태

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0381 [동작 원리] **pipeline state와 render pass 상태**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0382 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **pipeline state와 render pass 상태**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0383 [트레이드오프] **pipeline state와 render pass 상태**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0384 [선택·대안·증명] **pipeline state와 render pass 상태**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T07 · RenderWorldSnapshot과 render thread 입력 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0385 [동작 원리] **RenderWorldSnapshot과 render thread 입력 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0386 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **RenderWorldSnapshot과 render thread 입력 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0387 [트레이드오프] **RenderWorldSnapshot과 render thread 입력 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0388 [선택·대안·증명] **RenderWorldSnapshot과 render thread 입력 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T08 · CPU-GPU 동기화·frame latency·fence

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0389 [동작 원리] **CPU-GPU 동기화·frame latency·fence**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0390 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **CPU-GPU 동기화·frame latency·fence**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0391 [트레이드오프] **CPU-GPU 동기화·frame latency·fence**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0392 [선택·대안·증명] **CPU-GPU 동기화·frame latency·fence**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T09 · CPU timer·GPU timestamp·draw counter의 차이

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0393 [동작 원리] **CPU timer·GPU timestamp·draw counter의 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0394 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **CPU timer·GPU timestamp·draw counter의 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0395 [트레이드오프] **CPU timer·GPU timestamp·draw counter의 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0396 [선택·대안·증명] **CPU timer·GPU timestamp·draw counter의 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D10-T10 · RHI 추상화가 숨겨야 할 것과 노출해야 할 capability

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.

- Q0397 [동작 원리] **RHI 추상화가 숨겨야 할 것과 노출해야 할 capability**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0398 [한계] `.md/interview/engine/CONQUEST_07_RENDERER_RHI_GPU_PIPELINE.md`, `Engine/Public/RHI/IRHIDevice.h`, `Engine/Public/RHI/IRHICommandList.h`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **RHI 추상화가 숨겨야 할 것과 노출해야 할 capability**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0399 [트레이드오프] **RHI 추상화가 숨겨야 할 것과 노출해야 할 capability**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11 production, DX12 partial, Vulkan 미구현을 구분하고 CPU scope 개선을 전체 frame 또는 GPU 개선으로 과장하지 않는다.
- Q0400 [선택·대안·증명] **RHI 추상화가 숨겨야 할 것과 노출해야 할 capability**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D11. DirectX 11 production 경로

### D11-T01 · D3D11 device·device context·swap chain

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0401 [동작 원리] **D3D11 device·device context·swap chain**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0402 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **D3D11 device·device context·swap chain**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0403 [트레이드오프] **D3D11 device·device context·swap chain**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0404 [선택·대안·증명] **D3D11 device·device context·swap chain**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T02 · immediate context와 deferred context

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0405 [동작 원리] **immediate context와 deferred context**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0406 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **immediate context와 deferred context**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0407 [트레이드오프] **immediate context와 deferred context**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0408 [선택·대안·증명] **immediate context와 deferred context**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T03 · resource·SRV·RTV·DSV·UAV view 모델

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0409 [동작 원리] **resource·SRV·RTV·DSV·UAV view 모델**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0410 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **resource·SRV·RTV·DSV·UAV view 모델**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0411 [트레이드오프] **resource·SRV·RTV·DSV·UAV view 모델**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0412 [선택·대안·증명] **resource·SRV·RTV·DSV·UAV view 모델**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T04 · input layout·vertex buffer·index buffer

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0413 [동작 원리] **input layout·vertex buffer·index buffer**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0414 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **input layout·vertex buffer·index buffer**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0415 [트레이드오프] **input layout·vertex buffer·index buffer**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0416 [선택·대안·증명] **input layout·vertex buffer·index buffer**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T05 · vertex·pixel shader와 constant buffer

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0417 [동작 원리] **vertex·pixel shader와 constant buffer**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0418 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **vertex·pixel shader와 constant buffer**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0419 [트레이드오프] **vertex·pixel shader와 constant buffer**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0420 [선택·대안·증명] **vertex·pixel shader와 constant buffer**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T06 · blend·rasterizer·depth-stencil state cache

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0421 [동작 원리] **blend·rasterizer·depth-stencil state cache**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0422 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **blend·rasterizer·depth-stencil state cache**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0423 [트레이드오프] **blend·rasterizer·depth-stencil state cache**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0424 [선택·대안·증명] **blend·rasterizer·depth-stencil state cache**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T07 · draw indexed까지 IA→VS→RS→PS→OM 흐름

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0425 [동작 원리] **draw indexed까지 IA→VS→RS→PS→OM 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0426 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **draw indexed까지 IA→VS→RS→PS→OM 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0427 [트레이드오프] **draw indexed까지 IA→VS→RS→PS→OM 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0428 [선택·대안·증명] **draw indexed까지 IA→VS→RS→PS→OM 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T08 · read-write binding hazard와 unbind

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0429 [동작 원리] **read-write binding hazard와 unbind**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0430 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **read-write binding hazard와 unbind**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0431 [트레이드오프] **read-write binding hazard와 unbind**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0432 [선택·대안·증명] **read-write binding hazard와 unbind**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T09 · resize·swap-chain buffer 재생성·device lost 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0433 [동작 원리] **resize·swap-chain buffer 재생성·device lost 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0434 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **resize·swap-chain buffer 재생성·device lost 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0435 [트레이드오프] **resize·swap-chain buffer 재생성·device lost 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0436 [선택·대안·증명] **resize·swap-chain buffer 재생성·device lost 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D11-T10 · 6,000-frame CPU·GPU·draw 기준선 해석

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`
- 과장 금지선: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.

- Q0437 [동작 원리] **6,000-frame CPU·GPU·draw 기준선 해석**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0438 [한계] `.md/interview/graphics-dx11.md`, `Engine/Private/RHI/DX11/CDX11Device.cpp`, `Engine/Private/RHI/DX11/DX11Pipeline.cpp`, `Engine/Private/Renderer/RHISceneRenderer.cpp`에서 **6,000-frame CPU·GPU·draw 기준선 해석**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0439 [트레이드오프] **6,000-frame CPU·GPU·draw 기준선 해석**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX11의 암묵 상태 모델과 Winters wrapper의 책임을 구분하고 단일 보존 기준선을 범용 성능으로 확대하지 않는다.
- Q0440 [선택·대안·증명] **6,000-frame CPU·GPU·draw 기준선 해석**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D12. DirectX 12·API 이식성·Vulkan 경계

### D12-T01 · DX12 device·factory·swap chain 초기화

- 우선순위: `P0`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0441 [동작 원리] **DX12 device·factory·swap chain 초기화**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0442 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **DX12 device·factory·swap chain 초기화**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0443 [트레이드오프] **DX12 device·factory·swap chain 초기화**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0444 [선택·대안·증명] **DX12 device·factory·swap chain 초기화**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T02 · command queue·allocator·command list lifecycle

- 우선순위: `P0`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0445 [동작 원리] **command queue·allocator·command list lifecycle**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0446 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **command queue·allocator·command list lifecycle**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0447 [트레이드오프] **command queue·allocator·command list lifecycle**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0448 [선택·대안·증명] **command queue·allocator·command list lifecycle**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T03 · frame ring과 per-frame resource 재사용

- 우선순위: `P1`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0449 [동작 원리] **frame ring과 per-frame resource 재사용**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0450 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **frame ring과 per-frame resource 재사용**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0451 [트레이드오프] **frame ring과 per-frame resource 재사용**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0452 [선택·대안·증명] **frame ring과 per-frame resource 재사용**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T04 · descriptor heap과 CPU/GPU descriptor handle

- 우선순위: `P1`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0453 [동작 원리] **descriptor heap과 CPU/GPU descriptor handle**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0454 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **descriptor heap과 CPU/GPU descriptor handle**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0455 [트레이드오프] **descriptor heap과 CPU/GPU descriptor handle**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0456 [선택·대안·증명] **descriptor heap과 CPU/GPU descriptor handle**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T05 · root signature와 pipeline state object

- 우선순위: `P1`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0457 [동작 원리] **root signature와 pipeline state object**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0458 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **root signature와 pipeline state object**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0459 [트레이드오프] **root signature와 pipeline state object**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0460 [선택·대안·증명] **root signature와 pipeline state object**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T06 · upload heap·default heap·staging copy

- 우선순위: `P1`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0461 [동작 원리] **upload heap·default heap·staging copy**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0462 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **upload heap·default heap·staging copy**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0463 [트레이드오프] **upload heap·default heap·staging copy**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0464 [선택·대안·증명] **upload heap·default heap·staging copy**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T07 · resource state transition과 barrier

- 우선순위: `P2`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0465 [동작 원리] **resource state transition과 barrier**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0466 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **resource state transition과 barrier**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0467 [트레이드오프] **resource state transition과 barrier**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0468 [선택·대안·증명] **resource state transition과 barrier**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T08 · fence·event·GPU completion 대기

- 우선순위: `P2`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0469 [동작 원리] **fence·event·GPU completion 대기**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0470 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **fence·event·GPU completion 대기**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0471 [트레이드오프] **fence·event·GPU completion 대기**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0472 [선택·대안·증명] **fence·event·GPU completion 대기**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T09 · DX11 암묵 상태와 DX12 명시 상태의 차이

- 우선순위: `P2`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0473 [동작 원리] **DX11 암묵 상태와 DX12 명시 상태의 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0474 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **DX11 암묵 상태와 DX12 명시 상태의 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0475 [트레이드오프] **DX11 암묵 상태와 DX12 명시 상태의 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0476 [선택·대안·증명] **DX11 암묵 상태와 DX12 명시 상태의 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D12-T10 · DX12 partial·Vulkan 미구현·UE RHI 학습의 정직 경계

- 우선순위: `P2`
- 코드·문서 앵커: `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`
- 과장 금지선: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.

- Q0477 [동작 원리] **DX12 partial·Vulkan 미구현·UE RHI 학습의 정직 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0478 [한계] `Engine/Private/RHI/DX12/DX12Device.cpp`, `Engine/Private/RHI/RHIBackendRegistry.cpp`, `Engine/Public/RHI/RHICapabilities.h`, `Tools/Harness/Run-RHIBackendSelectionTruthGate.ps1`에서 **DX12 partial·Vulkan 미구현·UE RHI 학습의 정직 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0479 [트레이드오프] **DX12 partial·Vulkan 미구현·UE RHI 학습의 정직 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: DX12는 정적 bridge까지의 partial backend이며 production visual parity가 없고 Vulkan은 enum·capability 외 구현 0줄이라고 답한다.
- Q0480 [선택·대안·증명] **DX12 partial·Vulkan 미구현·UE RHI 학습의 정직 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D13. Resource·Asset·Animation

### D13-T01 · FBX·Assimp 입력을 offline cook하는 이유

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0481 [동작 원리] **FBX·Assimp 입력을 offline cook하는 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0482 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **FBX·Assimp 입력을 offline cook하는 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0483 [트레이드오프] **FBX·Assimp 입력을 offline cook하는 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0484 [선택·대안·증명] **FBX·Assimp 입력을 offline cook하는 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T02 · Winters file header·magic·version·endianness

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0485 [동작 원리] **Winters file header·magic·version·endianness**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0486 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **Winters file header·magic·version·endianness**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0487 [트레이드오프] **Winters file header·magic·version·endianness**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0488 [선택·대안·증명] **Winters file header·magic·version·endianness**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T03 · wmesh geometry·index·submesh 데이터

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0489 [동작 원리] **wmesh geometry·index·submesh 데이터**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0490 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **wmesh geometry·index·submesh 데이터**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0491 [트레이드오프] **wmesh geometry·index·submesh 데이터**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0492 [선택·대안·증명] **wmesh geometry·index·submesh 데이터**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T04 · wskel bone hierarchy·inverse bind pose

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0493 [동작 원리] **wskel bone hierarchy·inverse bind pose**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0494 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **wskel bone hierarchy·inverse bind pose**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0495 [트레이드오프] **wskel bone hierarchy·inverse bind pose**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0496 [선택·대안·증명] **wskel bone hierarchy·inverse bind pose**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T05 · wanim track·keyframe·sampling

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0497 [동작 원리] **wanim track·keyframe·sampling**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0498 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **wanim track·keyframe·sampling**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0499 [트레이드오프] **wanim track·keyframe·sampling**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0500 [선택·대안·증명] **wanim track·keyframe·sampling**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T06 · wmat material·texture reference

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0501 [동작 원리] **wmat material·texture reference**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0502 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **wmat material·texture reference**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0503 [트레이드오프] **wmat material·texture reference**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0504 [선택·대안·증명] **wmat material·texture reference**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T07 · ResourceCache key·중복 load·소유권

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0505 [동작 원리] **ResourceCache key·중복 load·소유권**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0506 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **ResourceCache key·중복 load·소유권**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0507 [트레이드오프] **ResourceCache key·중복 load·소유권**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0508 [선택·대안·증명] **ResourceCache key·중복 load·소유권**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T08 · CPU load에서 GPU upload까지의 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0509 [동작 원리] **CPU load에서 GPU upload까지의 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0510 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **CPU load에서 GPU upload까지의 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0511 [트레이드오프] **CPU load에서 GPU upload까지의 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0512 [선택·대안·증명] **CPU load에서 GPU upload까지의 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T09 · skeletal skinning과 matrix palette

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0513 [동작 원리] **skeletal skinning과 matrix palette**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0514 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **skeletal skinning과 matrix palette**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0515 [트레이드오프] **skeletal skinning과 matrix palette**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0516 [선택·대안·증명] **skeletal skinning과 matrix palette**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D13-T10 · lazy pose evaluation의 호출 시점과 측정 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`
- 과장 금지선: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.

- Q0517 [동작 원리] **lazy pose evaluation의 호출 시점과 측정 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0518 [한계] `.md/interview/engine/CONQUEST_08_RESOURCE_ASSET_PIPELINE.md`, `Engine/Private/Tools/AssetConverter/main.cpp`, `Engine/Public/AssetFormat/Common/WintersFileHeader.h`, `Engine/Private/Resource/Animator.cpp`에서 **lazy pose evaluation의 호출 시점과 측정 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0519 [트레이드오프] **lazy pose evaluation의 호출 시점과 측정 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 2026-04 27종과 특정 Irelia 표본 수치를 현재 모든 asset 또는 범용 압축률로 일반화하지 않는다.
- Q0520 [선택·대안·증명] **lazy pose evaluation의 호출 시점과 측정 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D14. UI·ImGui Tool·Data Pipeline

### D14-T01 · Client View-State와 Engine UI renderer의 책임

- 우선순위: `P0`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0521 [동작 원리] **Client View-State와 Engine UI renderer의 책임**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0522 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **Client View-State와 Engine UI renderer의 책임**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0523 [트레이드오프] **Client View-State와 Engine UI renderer의 책임**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0524 [선택·대안·증명] **Client View-State와 Engine UI renderer의 책임**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T02 · Runtime UI·debug tool·editor의 차이

- 우선순위: `P0`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0525 [동작 원리] **Runtime UI·debug tool·editor의 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0526 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **Runtime UI·debug tool·editor의 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0527 [트레이드오프] **Runtime UI·debug tool·editor의 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0528 [선택·대안·증명] **Runtime UI·debug tool·editor의 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T03 · ImGui tuner의 read-edit-apply-save 흐름

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0529 [동작 원리] **ImGui tuner의 read-edit-apply-save 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0530 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **ImGui tuner의 read-edit-apply-save 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0531 [트레이드오프] **ImGui tuner의 read-edit-apply-save 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0532 [선택·대안·증명] **ImGui tuner의 read-edit-apply-save 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T04 · WFX JSON에서 Client ECS emitter까지의 흐름

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0533 [동작 원리] **WFX JSON에서 Client ECS emitter까지의 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0534 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **WFX JSON에서 Client ECS emitter까지의 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0535 [트레이드오프] **WFX JSON에서 Client ECS emitter까지의 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0536 [선택·대안·증명] **WFX JSON에서 Client ECS emitter까지의 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T05 · canonical JSON·schema·validator의 역할

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0537 [동작 원리] **canonical JSON·schema·validator의 역할**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0538 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **canonical JSON·schema·validator의 역할**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0539 [트레이드오프] **canonical JSON·schema·validator의 역할**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0540 [선택·대안·증명] **canonical JSON·schema·validator의 역할**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T06 · server gameplay pack과 client visual pack 이중 codegen

- 우선순위: `P1`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0541 [동작 원리] **server gameplay pack과 client visual pack 이중 codegen**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0542 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **server gameplay pack과 client visual pack 이중 codegen**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0543 [트레이드오프] **server gameplay pack과 client visual pack 이중 codegen**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0544 [선택·대안·증명] **server gameplay pack과 client visual pack 이중 codegen**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T07 · F4 runtime overlay와 canonical source authoring 구분

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0545 [동작 원리] **F4 runtime overlay와 canonical source authoring 구분**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0546 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **F4 runtime overlay와 canonical source authoring 구분**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0547 [트레이드오프] **F4 runtime overlay와 canonical source authoring 구분**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0548 [선택·대안·증명] **F4 runtime overlay와 canonical source authoring 구분**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T08 · atomic save·temp file·validation·rollback

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0549 [동작 원리] **atomic save·temp file·validation·rollback**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0550 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **atomic save·temp file·validation·rollback**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0551 [트레이드오프] **atomic save·temp file·validation·rollback**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0552 [선택·대안·증명] **atomic save·temp file·validation·rollback**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T09 · balance 배열과 scalar·ranked variant 계약

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0553 [동작 원리] **balance 배열과 scalar·ranked variant 계약**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0554 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **balance 배열과 scalar·ranked variant 계약**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0555 [트레이드오프] **balance 배열과 scalar·ranked variant 계약**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0556 [선택·대안·증명] **balance 배열과 scalar·ranked variant 계약**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D14-T10 · static atlas·sprite metadata·RHI quad 경로

- 우선순위: `P2`
- 코드·문서 앵커: `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`
- 과장 금지선: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.

- Q0557 [동작 원리] **static atlas·sprite metadata·RHI quad 경로**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0558 [한계] `.md/architecture/WINTERS_UI_PIPELINE_ARCHITECTURE.md`, `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md`, `Tools/LoLData/Build-LoLDefinitionPack.py`, `Client/Private/UI/ChampionTuner.cpp`에서 **static atlas·sprite metadata·RHI quad 경로**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0559 [트레이드오프] **static atlas·sprite metadata·RHI quad 경로**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Tool의 편집 값, canonical JSON, generated pack, runtime overlay의 권위를 섞지 않고 양쪽 codegen 산출물을 함께 동기화한다.
- Q0560 [선택·대안·증명] **static atlas·sprite metadata·RHI quad 경로**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D15. Server Authority·GameSim

### D15-T01 · Client Input→GameCommand→GameSim→Snapshot/Event→Visual 전체 흐름

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0561 [동작 원리] **Client Input→GameCommand→GameSim→Snapshot/Event→Visual 전체 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0562 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **Client Input→GameCommand→GameSim→Snapshot/Event→Visual 전체 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0563 [트레이드오프] **Client Input→GameCommand→GameSim→Snapshot/Event→Visual 전체 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0564 [선택·대안·증명] **Client Input→GameCommand→GameSim→Snapshot/Event→Visual 전체 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T02 · CommandIngress에서 session·sequence·pending command 소유권

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0565 [동작 원리] **CommandIngress에서 session·sequence·pending command 소유권**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0566 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **CommandIngress에서 session·sequence·pending command 소유권**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0567 [트레이드오프] **CommandIngress에서 session·sequence·pending command 소유권**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0568 [선택·대안·증명] **CommandIngress에서 session·sequence·pending command 소유권**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T03 · 기본 공격 validation 순서와 reject·chase·begin attack

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0569 [동작 원리] **기본 공격 validation 순서와 reject·chase·begin attack**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0570 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **기본 공격 validation 순서와 reject·chase·begin attack**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0571 [트레이드오프] **기본 공격 validation 순서와 reject·chase·begin attack**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0572 [선택·대안·증명] **기본 공격 validation 순서와 reject·chase·begin attack**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T04 · 30Hz GameRoom tick의 system 실행 순서

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0573 [동작 원리] **30Hz GameRoom tick의 system 실행 순서**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0574 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **30Hz GameRoom tick의 system 실행 순서**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0575 [트레이드오프] **30Hz GameRoom tick의 system 실행 순서**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0576 [선택·대안·증명] **30Hz GameRoom tick의 system 실행 순서**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T05 · single-writer authoritative world의 불변식

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0577 [동작 원리] **single-writer authoritative world의 불변식**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0578 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **single-writer authoritative world의 불변식**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0579 [트레이드오프] **single-writer authoritative world의 불변식**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0580 [선택·대안·증명] **single-writer authoritative world의 불변식**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T06 · Player와 Bot이 같은 GameCommand 관문을 통과하는 이유

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0581 [동작 원리] **Player와 Bot이 같은 GameCommand 관문을 통과하는 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0582 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **Player와 Bot이 같은 GameCommand 관문을 통과하는 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0583 [트레이드오프] **Player와 Bot이 같은 GameCommand 관문을 통과하는 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0584 [선택·대안·증명] **Player와 Bot이 같은 GameCommand 관문을 통과하는 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T07 · Move coalescing과 Skill·Attack 비병합

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0585 [동작 원리] **Move coalescing과 Skill·Attack 비병합**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0586 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **Move coalescing과 Skill·Attack 비병합**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0587 [트레이드오프] **Move coalescing과 Skill·Attack 비병합**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0588 [선택·대안·증명] **Move coalescing과 Skill·Attack 비병합**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T08 · 서버 권위 결과와 Client 약한 prediction의 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0589 [동작 원리] **서버 권위 결과와 Client 약한 prediction의 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0590 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **서버 권위 결과와 Client 약한 prediction의 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0591 [트레이드오프] **서버 권위 결과와 Client 약한 prediction의 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0592 [선택·대안·증명] **서버 권위 결과와 Client 약한 prediction의 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T09 · 6-tick history·swept collision과 command rewind 미구현 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0593 [동작 원리] **6-tick history·swept collision과 command rewind 미구현 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0594 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **6-tick history·swept collision과 command rewind 미구현 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0595 [트레이드오프] **6-tick history·swept collision과 command rewind 미구현 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0596 [선택·대안·증명] **6-tick history·swept collision과 command rewind 미구현 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D15-T10 · ReplicatedEvent cue가 Client FX로 한 번 재생되는 흐름

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`
- 과장 금지선: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.

- Q0597 [동작 원리] **ReplicatedEvent cue가 Client FX로 한 번 재생되는 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0598 [한계] `.md/interview/engine/CONQUEST_10_SERVER_AUTHORITY_GAMESIM.md`, `Server/Private/Game/CommandIngress.cpp`, `Server/Private/Game/GameRoomTick.cpp`, `Shared/GameSim/Systems/CommandExecutor/CommandExecutor.cpp`에서 **ReplicatedEvent cue가 Client FX로 한 번 재생되는 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0599 [트레이드오프] **ReplicatedEvent cue가 Client FX로 한 번 재생되는 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Client나 Bot이 결과를 확정한다고 말하지 않고 Server/Shared GameSim의 검증·실행·Snapshot/Event 경로를 추적한다.
- Q0600 [선택·대안·증명] **ReplicatedEvent cue가 Client FX로 한 번 재생되는 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D16. Gameplay·Damage·Champion Data

### D16-T01 · DamageRequest→mitigation→shield→health→event 파이프라인

- 우선순위: `P0`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0601 [동작 원리] **DamageRequest→mitigation→shield→health→event 파이프라인**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0602 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **DamageRequest→mitigation→shield→health→event 파이프라인**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0603 [트레이드오프] **DamageRequest→mitigation→shield→health→event 파이프라인**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0604 [선택·대안·증명] **DamageRequest→mitigation→shield→health→event 파이프라인**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T02 · basic attack windup·hit·backswing·cooldown 단계

- 우선순위: `P0`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0605 [동작 원리] **basic attack windup·hit·backswing·cooldown 단계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0606 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **basic attack windup·hit·backswing·cooldown 단계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0607 [트레이드오프] **basic attack windup·hit·backswing·cooldown 단계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0608 [선택·대안·증명] **basic attack windup·hit·backswing·cooldown 단계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T03 · SkillCooldownSystem과 cast legality

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0609 [동작 원리] **SkillCooldownSystem과 cast legality**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0610 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **SkillCooldownSystem과 cast legality**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0611 [트레이드오프] **SkillCooldownSystem과 cast legality**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0612 [선택·대안·증명] **SkillCooldownSystem과 cast legality**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T04 · Death·respawn·reward·assist 처리 순서

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0613 [동작 원리] **Death·respawn·reward·assist 처리 순서**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0614 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **Death·respawn·reward·assist 처리 순서**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0615 [트레이드오프] **Death·respawn·reward·assist 처리 순서**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0616 [선택·대안·증명] **Death·respawn·reward·assist 처리 순서**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T05 · buff·status effect·stat recomputation

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0617 [동작 원리] **buff·status effect·stat recomputation**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0618 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **buff·status effect·stat recomputation**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0619 [트레이드오프] **buff·status effect·stat recomputation**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0620 [선택·대안·증명] **buff·status effect·stat recomputation**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T06 · projectile spawn·previous-tick swept collision·hit

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0621 [동작 원리] **projectile spawn·previous-tick swept collision·hit**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0622 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **projectile spawn·previous-tick swept collision·hit**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0623 [트레이드오프] **projectile spawn·previous-tick swept collision·hit**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0624 [선택·대안·증명] **projectile spawn·previous-tick swept collision·hit**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T07 · champion별 GameSim module과 공통 executor 경계

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0625 [동작 원리] **champion별 GameSim module과 공통 executor 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0626 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **champion별 GameSim module과 공통 executor 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0627 [트레이드오프] **champion별 GameSim module과 공통 executor 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0628 [선택·대안·증명] **champion별 GameSim module과 공통 executor 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T08 · ranked damage array와 variant parameter 계약

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0629 [동작 원리] **ranked damage array와 variant parameter 계약**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0630 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **ranked damage array와 variant parameter 계약**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0631 [트레이드오프] **ranked damage array와 variant parameter 계약**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0632 [선택·대안·증명] **ranked damage array와 variant parameter 계약**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T09 · JSON→generated definition→immutable server query 흐름

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0633 [동작 원리] **JSON→generated definition→immutable server query 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0634 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **JSON→generated definition→immutable server query 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0635 [트레이드오프] **JSON→generated definition→immutable server query 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0636 [선택·대안·증명] **JSON→generated definition→immutable server query 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D16-T10 · server event와 client animation·FX hook 분리

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`
- 과장 금지선: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.

- Q0637 [동작 원리] **server event와 client animation·FX hook 분리**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0638 [한계] `Shared/GameSim/Systems/Damage/DamagePipeline.cpp`, `Shared/GameSim/Systems/Combat/CombatActionSystem.cpp`, `Data/LoL/ServerPrivate/Gameplay/SkillEffectGameplayDefs.json`, `Shared/GameSim/Definitions/GameplayDefinitionQuery.cpp`에서 **server event와 client animation·FX hook 분리**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0639 [트레이드오프] **server event와 client animation·FX hook 분리**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: balance 원본·runtime overlay·generated file을 구분하고 Client visual hook이 authoritative damage를 만들지 않게 한다.
- Q0640 [선택·대안·증명] **server event와 client animation·FX hook 분리**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D17. TCP·IOCP·Session

### D17-T01 · blocking·non-blocking·select·IOCP 모델 비교

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0641 [동작 원리] **blocking·non-blocking·select·IOCP 모델 비교**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0642 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **blocking·non-blocking·select·IOCP 모델 비교**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0643 [트레이드오프] **blocking·non-blocking·select·IOCP 모델 비교**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0644 [선택·대안·증명] **blocking·non-blocking·select·IOCP 모델 비교**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T02 · IOCP completion port와 worker loop

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0645 [동작 원리] **IOCP completion port와 worker loop**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0646 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **IOCP completion port와 worker loop**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0647 [트레이드오프] **IOCP completion port와 worker loop**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0648 [선택·대안·증명] **IOCP completion port와 worker loop**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T03 · OVERLAPPED·buffer·session lifetime

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0649 [동작 원리] **OVERLAPPED·buffer·session lifetime**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0650 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **OVERLAPPED·buffer·session lifetime**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0651 [트레이드오프] **OVERLAPPED·buffer·session lifetime**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0652 [선택·대안·증명] **OVERLAPPED·buffer·session lifetime**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T04 · AcceptEx·ConnectEx·socket association

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0653 [동작 원리] **AcceptEx·ConnectEx·socket association**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0654 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **AcceptEx·ConnectEx·socket association**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0655 [트레이드오프] **AcceptEx·ConnectEx·socket association**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0656 [선택·대안·증명] **AcceptEx·ConnectEx·socket association**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T05 · connectionId+generation으로 stale callback 거절

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0657 [동작 원리] **connectionId+generation으로 stale callback 거절**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0658 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **connectionId+generation으로 stale callback 거절**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0659 [트레이드오프] **connectionId+generation으로 stale callback 거절**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0660 [선택·대안·증명] **connectionId+generation으로 stale callback 거절**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T06 · length-prefix framing과 FrameParser

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0661 [동작 원리] **length-prefix framing과 FrameParser**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0662 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **length-prefix framing과 FrameParser**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0663 [트레이드오프] **length-prefix framing과 FrameParser**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0664 [선택·대안·증명] **length-prefix framing과 FrameParser**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T07 · partial receive·packet accumulation·multiple frames

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0665 [동작 원리] **partial receive·packet accumulation·multiple frames**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0666 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **partial receive·packet accumulation·multiple frames**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0667 [트레이드오프] **partial receive·packet accumulation·multiple frames**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0668 [선택·대안·증명] **partial receive·packet accumulation·multiple frames**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T08 · partial send·send queue·completion ordering

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0669 [동작 원리] **partial send·send queue·completion ordering**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0670 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **partial send·send queue·completion ordering**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0671 [트레이드오프] **partial send·send queue·completion ordering**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0672 [선택·대안·증명] **partial send·send queue·completion ordering**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T09 · bounded ingress·backpressure·slow client

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0673 [동작 원리] **bounded ingress·backpressure·slow client**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0674 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **bounded ingress·backpressure·slow client**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0675 [트레이드오프] **bounded ingress·backpressure·slow client**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0676 [선택·대안·증명] **bounded ingress·backpressure·slow client**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D17-T10 · TCP를 현재 production baseline으로 둔 이유

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`
- 과장 금지선: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.

- Q0677 [동작 원리] **TCP를 현재 production baseline으로 둔 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0678 [한계] `.md/interview/network.md`, `Server/Private/Network/IOCPCore.cpp`, `Server/Private/Network/ServerSessionHub.cpp`, `Server/Private/Network/FrameParser.cpp`에서 **TCP를 현재 production baseline으로 둔 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0679 [트레이드오프] **TCP를 현재 production baseline으로 둔 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Minecraft의 select 서버와 Winters의 IOCP/TCP 제품 기준선을 혼동하지 않고 completion과 객체 수명 규약을 설명한다.
- Q0680 [선택·대안·증명] **TCP를 현재 production baseline으로 둔 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D18. UDP·Reliability·보안 경계

### D18-T01 · UDP datagram 경계·loss·duplicate·reorder

- 우선순위: `P0`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0681 [동작 원리] **UDP datagram 경계·loss·duplicate·reorder**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0682 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **UDP datagram 경계·loss·duplicate·reorder**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0683 [트레이드오프] **UDP datagram 경계·loss·duplicate·reorder**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0684 [선택·대안·증명] **UDP datagram 경계·loss·duplicate·reorder**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T02 · packet header의 connection·generation·sequence·ack 필드

- 우선순위: `P0`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0685 [동작 원리] **packet header의 connection·generation·sequence·ack 필드**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0686 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **packet header의 connection·generation·sequence·ack 필드**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0687 [트레이드오프] **packet header의 connection·generation·sequence·ack 필드**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0688 [선택·대안·증명] **packet header의 connection·generation·sequence·ack 필드**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T03 · MTU와 fragmentation header

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0689 [동작 원리] **MTU와 fragmentation header**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0690 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **MTU와 fragmentation header**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0691 [트레이드오프] **MTU와 fragmentation header**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0692 [선택·대안·증명] **MTU와 fragmentation header**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T04 · reassembly buffer의 key·timeout·memory bound

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0693 [동작 원리] **reassembly buffer의 key·timeout·memory bound**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0694 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **reassembly buffer의 key·timeout·memory bound**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0695 [트레이드오프] **reassembly buffer의 key·timeout·memory bound**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0696 [선택·대안·증명] **reassembly buffer의 key·timeout·memory bound**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T05 · ACK bitfield·retransmission·RTT 추정

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0697 [동작 원리] **ACK bitfield·retransmission·RTT 추정**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0698 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **ACK bitfield·retransmission·RTT 추정**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0699 [트레이드오프] **ACK bitfield·retransmission·RTT 추정**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0700 [선택·대안·증명] **ACK bitfield·retransmission·RTT 추정**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T06 · ReliableOrdered와 UnreliableSequenced semantics

- 우선순위: `P1`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0701 [동작 원리] **ReliableOrdered와 UnreliableSequenced semantics**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0702 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **ReliableOrdered와 UnreliableSequenced semantics**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0703 [트레이드오프] **ReliableOrdered와 UnreliableSequenced semantics**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0704 [선택·대안·증명] **ReliableOrdered와 UnreliableSequenced semantics**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T07 · sequence wrap과 replay window

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0705 [동작 원리] **sequence wrap과 replay window**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0706 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **sequence wrap과 replay window**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0707 [트레이드오프] **sequence wrap과 replay window**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0708 [선택·대안·증명] **sequence wrap과 replay window**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T08 · cookie·ticket·handshake와 amplification 방지

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0709 [동작 원리] **cookie·ticket·handshake와 amplification 방지**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0710 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **cookie·ticket·handshake와 amplification 방지**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0711 [트레이드오프] **cookie·ticket·handshake와 amplification 방지**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0712 [선택·대안·증명] **cookie·ticket·handshake와 amplification 방지**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T09 · MAC·AEAD 미구현이 만드는 보안 경계

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0713 [동작 원리] **MAC·AEAD 미구현이 만드는 보안 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0714 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **MAC·AEAD 미구현이 만드는 보안 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0715 [트레이드오프] **MAC·AEAD 미구현이 만드는 보안 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0716 [선택·대안·증명] **MAC·AEAD 미구현이 만드는 보안 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D18-T10 · congestion pacing·WAN chaos·HEAD 재검증이 남은 이유

- 우선순위: `P2`
- 코드·문서 앵커: `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`
- 과장 금지선: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.

- Q0717 [동작 원리] **congestion pacing·WAN chaos·HEAD 재검증이 남은 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0718 [한계] `Shared/Network/UdpPacketHeader.h`, `Shared/Network/UdpFragmentHeader.h`, `Shared/Network/UdpReliabilityChannel.cpp`, `Server/Private/Network/UdpIocpCore.cpp`, `Client/Private/Network/Client/UdpClient.cpp`에서 **congestion pacing·WAN chaos·HEAD 재검증이 남은 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0719 [트레이드오프] **congestion pacing·WAN chaos·HEAD 재검증이 남은 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: localhost vertical slice와 production-ready transport를 구분하고 AEAD·congestion pacing·WAN chaos soak 미완료를 먼저 밝힌다.
- Q0720 [선택·대안·증명] **congestion pacing·WAN chaos·HEAD 재검증이 남은 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D19. Replication·Prediction·Interpolation

### D19-T01 · Snapshot 상태와 Event 사건의 차이

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0721 [동작 원리] **Snapshot 상태와 Event 사건의 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0722 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **Snapshot 상태와 Event 사건의 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0723 [트레이드오프] **Snapshot 상태와 Event 사건의 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0724 [선택·대안·증명] **Snapshot 상태와 Event 사건의 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T02 · EntitySnapshot full-state schema와 field ownership

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0725 [동작 원리] **EntitySnapshot full-state schema와 field ownership**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0726 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **EntitySnapshot full-state schema와 field ownership**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0727 [트레이드오프] **EntitySnapshot full-state schema와 field ownership**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0728 [선택·대안·증명] **EntitySnapshot full-state schema와 field ownership**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T03 · recipient별 SnapshotBuilder와 visibility filter

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0729 [동작 원리] **recipient별 SnapshotBuilder와 visibility filter**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0730 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **recipient별 SnapshotBuilder와 visibility filter**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0731 [트레이드오프] **recipient별 SnapshotBuilder와 visibility filter**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0732 [선택·대안·증명] **recipient별 SnapshotBuilder와 visibility filter**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T04 · server tick·sequence·stale snapshot 거절

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0733 [동작 원리] **server tick·sequence·stale snapshot 거절**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0734 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **server tick·sequence·stale snapshot 거절**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0735 [트레이드오프] **server tick·sequence·stale snapshot 거절**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0736 [선택·대안·증명] **server tick·sequence·stale snapshot 거절**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T05 · snapshot buffer와 interpolation alpha

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0737 [동작 원리] **snapshot buffer와 interpolation alpha**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0738 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **snapshot buffer와 interpolation alpha**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0739 [트레이드오프] **snapshot buffer와 interpolation alpha**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0740 [선택·대안·증명] **snapshot buffer와 interpolation alpha**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T06 · local prediction의 허용 범위와 authoritative correction

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0741 [동작 원리] **local prediction의 허용 범위와 authoritative correction**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0742 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **local prediction의 허용 범위와 authoritative correction**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0743 [트레이드오프] **local prediction의 허용 범위와 authoritative correction**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0744 [선택·대안·증명] **local prediction의 허용 범위와 authoritative correction**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T07 · correction smoothing과 teleport threshold

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0745 [동작 원리] **correction smoothing과 teleport threshold**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0746 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **correction smoothing과 teleport threshold**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0747 [트레이드오프] **correction smoothing과 teleport threshold**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0748 [선택·대안·증명] **correction smoothing과 teleport threshold**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T08 · delta snapshot·baseline·ack 설계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0749 [동작 원리] **delta snapshot·baseline·ack 설계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0750 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **delta snapshot·baseline·ack 설계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0751 [트레이드오프] **delta snapshot·baseline·ack 설계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0752 [선택·대안·증명] **delta snapshot·baseline·ack 설계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T09 · AOI·interest management·payload diet 우선순위

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0753 [동작 원리] **AOI·interest management·payload diet 우선순위**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0754 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **AOI·interest management·payload diet 우선순위**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0755 [트레이드오프] **AOI·interest management·payload diet 우선순위**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0756 [선택·대안·증명] **AOI·interest management·payload diet 우선순위**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D19-T10 · spawn·despawn·event exactly-once와 visual lifetime

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`
- 과장 금지선: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.

- Q0757 [동작 원리] **spawn·despawn·event exactly-once와 visual lifetime**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0758 [한계] `.md/interview/engine/CONQUEST_11_NETWORK_REPLICATION.md`, `Server/Private/Game/SnapshotBuilder.cpp`, `Client/Private/Network/Client/SnapshotApplier.cpp`, `Client/Private/Network/Client/EventApplier.cpp`, `Shared/Schemas/Snapshot.fbs`에서 **spawn·despawn·event exactly-once와 visual lifetime**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0759 [트레이드오프] **spawn·despawn·event exactly-once와 visual lifetime**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 현재는 128-field full snapshot·deltaBaseTick 0이며 과거 19.8KB 표본을 current HEAD 수치로 말하지 않는다.
- Q0760 [선택·대안·증명] **spawn·despawn·event exactly-once와 visual lifetime**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D20. Determinism·Replay·Profiler

### D20-T01 · fixed tick과 deterministic time

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0761 [동작 원리] **fixed tick과 deterministic time**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0762 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **fixed tick과 deterministic time**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0763 [트레이드오프] **fixed tick과 deterministic time**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0764 [선택·대안·증명] **fixed tick과 deterministic time**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T02 · deterministic RNG state·seed·consumption order

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0765 [동작 원리] **deterministic RNG state·seed·consumption order**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0766 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **deterministic RNG state·seed·consumption order**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0767 [트레이드오프] **deterministic RNG state·seed·consumption order**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0768 [선택·대안·증명] **deterministic RNG state·seed·consumption order**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T03 · unordered iteration과 stable entity ordering

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0769 [동작 원리] **unordered iteration과 stable entity ordering**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0770 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **unordered iteration과 stable entity ordering**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0771 [트레이드오프] **unordered iteration과 stable entity ordering**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0772 [선택·대안·증명] **unordered iteration과 stable entity ordering**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T04 · Replay stream·World keyframe·final SHA 이중·삼중 검증

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0773 [동작 원리] **Replay stream·World keyframe·final SHA 이중·삼중 검증**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0774 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **Replay stream·World keyframe·final SHA 이중·삼중 검증**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0775 [트레이드오프] **Replay stream·World keyframe·final SHA 이중·삼중 검증**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0776 [선택·대안·증명] **Replay stream·World keyframe·final SHA 이중·삼중 검증**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T05 · implicit padding 393B→26B→0 추적

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0777 [동작 원리] **implicit padding 393B→26B→0 추적**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0778 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **implicit padding 393B→26B→0 추적**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0779 [트레이드오프] **implicit padding 393B→26B→0 추적**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0780 [선택·대안·증명] **implicit padding 393B→26B→0 추적**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T06 · keyframe version·ABI assertion·migration

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0781 [동작 원리] **keyframe version·ABI assertion·migration**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0782 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **keyframe version·ABI assertion·migration**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0783 [트레이드오프] **keyframe version·ABI assertion·migration**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0784 [선택·대안·증명] **keyframe version·ABI assertion·migration**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T07 · product playback과 faithful resimulation의 차이

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0785 [동작 원리] **product playback과 faithful resimulation의 차이**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0786 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **product playback과 faithful resimulation의 차이**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0787 [트레이드오프] **product playback과 faithful resimulation의 차이**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0788 [선택·대안·증명] **product playback과 faithful resimulation의 차이**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T08 · Chrono restore·branch와 command journal 미완성 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0789 [동작 원리] **Chrono restore·branch와 command journal 미완성 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0790 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **Chrono restore·branch와 command journal 미완성 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0791 [트레이드오프] **Chrono restore·branch와 command journal 미완성 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0792 [선택·대안·증명] **Chrono restore·branch와 command journal 미완성 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T09 · Release CPU/GPU profiler scope와 overhead gate

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0793 [동작 원리] **Release CPU/GPU profiler scope와 overhead gate**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0794 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **Release CPU/GPU profiler scope와 overhead gate**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0795 [트레이드오프] **Release CPU/GPU profiler scope와 overhead gate**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0796 [선택·대안·증명] **Release CPU/GPU profiler scope와 overhead gate**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D20-T10 · median·p95·p99·A/B·노이즈로 성능 주장을 제한하는 법

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`
- 과장 금지선: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.

- Q0797 [동작 원리] **median·p95·p99·A/B·노이즈로 성능 주장을 제한하는 법**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0798 [한계] `.md/interview/engine/CONQUEST_12_DETERMINISM_REPLAY.md`, `Shared/GameSim/Core/Checkpoint/WorldKeyframe.cpp`, `Shared/Replay/ReplayFormat.h`, `Engine/Private/Core/Profiler/CPUProfiler.cpp`에서 **median·p95·p99·A/B·노이즈로 성능 주장을 제한하는 법**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0799 [트레이드오프] **median·p95·p99·A/B·노이즈로 성능 주장을 제한하는 법**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 54,000-tick 결과는 historical keyframe v4 accelerated run이며 current v5, cross-platform bit determinism, wall-clock soak를 증명하지 않는다.
- Q0800 [선택·대안·증명] **median·p95·p99·A/B·노이즈로 성능 주장을 제한하는 법**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D21. AI·Navigation·Movement

### D21-T01 · AI·Navigation·Movement 세 계층 구분

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0801 [동작 원리] **AI·Navigation·Movement 세 계층 구분**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0802 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **AI·Navigation·Movement 세 계층 구분**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0803 [트레이드오프] **AI·Navigation·Movement 세 계층 구분**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0804 [선택·대안·증명] **AI·Navigation·Movement 세 계층 구분**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T02 · perception snapshot과 last-seen memory

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0805 [동작 원리] **perception snapshot과 last-seen memory**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0806 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **perception snapshot과 last-seen memory**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0807 [트레이드오프] **perception snapshot과 last-seen memory**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0808 [선택·대안·증명] **perception snapshot과 last-seen memory**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T03 · Retreat·Fight·Farm·Siege utility scoring

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0809 [동작 원리] **Retreat·Fight·Farm·Siege utility scoring**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0810 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **Retreat·Fight·Farm·Siege utility scoring**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0811 [트레이드오프] **Retreat·Fight·Farm·Siege utility scoring**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0812 [선택·대안·증명] **Retreat·Fight·Farm·Siege utility scoring**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T04 · rule-based policy·champion combo·GameCommand 생성

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0813 [동작 원리] **rule-based policy·champion combo·GameCommand 생성**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0814 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **rule-based policy·champion combo·GameCommand 생성**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0815 [트레이드오프] **rule-based policy·champion combo·GameCommand 생성**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0816 [선택·대안·증명] **rule-based policy·champion combo·GameCommand 생성**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T05 · 512×512 0.5-unit bit-packed NavGrid

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0817 [동작 원리] **512×512 0.5-unit bit-packed NavGrid**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0818 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **512×512 0.5-unit bit-packed NavGrid**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0819 [트레이드오프] **512×512 0.5-unit bit-packed NavGrid**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0820 [선택·대안·증명] **512×512 0.5-unit bit-packed NavGrid**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T06 · 8방향 octile A*와 heuristic admissibility

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0821 [동작 원리] **8방향 octile A*와 heuristic admissibility**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0822 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **8방향 octile A*와 heuristic admissibility**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0823 [트레이드오프] **8방향 octile A*와 heuristic admissibility**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0824 [선택·대안·증명] **8방향 octile A*와 heuristic admissibility**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T07 · reachability cache·path result enum·tick당 4 path budget

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0825 [동작 원리] **reachability cache·path result enum·tick당 4 path budget**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0826 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **reachability cache·path result enum·tick당 4 path budget**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0827 [트레이드오프] **reachability cache·path result enum·tick당 4 path budget**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0828 [선택·대안·증명] **reachability cache·path result enum·tick당 4 path budget**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T08 · MoveSystem waypoint advance와 collision

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0829 [동작 원리] **MoveSystem waypoint advance와 collision**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0830 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **MoveSystem waypoint advance와 collision**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0831 [트레이드오프] **MoveSystem waypoint advance와 collision**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0832 [선택·대안·증명] **MoveSystem waypoint advance와 collision**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T09 · 5cm progress·3초 90-tick stuck·Recall 복구

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0833 [동작 원리] **5cm progress·3초 90-tick stuck·Recall 복구**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0834 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **5cm progress·3초 90-tick stuck·Recall 복구**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0835 [트레이드오프] **5cm progress·3초 90-tick stuck·Recall 복구**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0836 [선택·대안·증명] **5cm progress·3초 90-tick stuck·Recall 복구**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D21-T10 · 8 actor process scale-out와 BC shadow-only 경계

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`
- 과장 금지선: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.

- Q0837 [동작 원리] **8 actor process scale-out와 BC shadow-only 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0838 [한계] `.md/interview/engine/CONQUEST_13_AI_NAVIGATION_MOVEMENT.md`, `Shared/GameSim/Systems/ChampionAI/ChampionAISystem.cpp`, `Engine/Private/Manager/Navigation/NavGrid.cpp`, `Shared/GameSim/Systems/Move/MoveSystem.cpp`에서 **8 actor process scale-out와 BC shadow-only 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0839 [트레이드오프] **8 actor process scale-out와 BC shadow-only 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: AI를 World writer로 만들지 않고 BC 64-record parity는 실력·RL 성과가 아니라 SHADOW_ONLY 수치 일치로만 말한다.
- Q0840 [선택·대안·증명] **8 actor process scale-out와 BC shadow-only 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D22. Backend·Database·Docker·CI

### D22-T01 · Go service의 handler·service·repository 계층

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0841 [동작 원리] **Go service의 handler·service·repository 계층**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0842 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **Go service의 handler·service·repository 계층**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0843 [트레이드오프] **Go service의 handler·service·repository 계층**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0844 [선택·대안·증명] **Go service의 handler·service·repository 계층**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T02 · PostgreSQL transaction·constraint·index

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0845 [동작 원리] **PostgreSQL transaction·constraint·index**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0846 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **PostgreSQL transaction·constraint·index**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0847 [트레이드오프] **PostgreSQL transaction·constraint·index**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0848 [선택·대안·증명] **PostgreSQL transaction·constraint·index**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T03 · Redis cache·TTL·source of truth 경계

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0849 [동작 원리] **Redis cache·TTL·source of truth 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0850 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **Redis cache·TTL·source of truth 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0851 [트레이드오프] **Redis cache·TTL·source of truth 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0852 [선택·대안·증명] **Redis cache·TTL·source of truth 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T04 · Kafka producer·consumer·at-least-once와 idempotency

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0853 [동작 원리] **Kafka producer·consumer·at-least-once와 idempotency**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0854 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **Kafka producer·consumer·at-least-once와 idempotency**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0855 [트레이드오프] **Kafka producer·consumer·at-least-once와 idempotency**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0856 [선택·대안·증명] **Kafka producer·consumer·at-least-once와 idempotency**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T05 · migration up·down·호환 순서

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0857 [동작 원리] **migration up·down·호환 순서**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0858 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **migration up·down·호환 순서**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0859 [트레이드오프] **migration up·down·호환 순서**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0860 [선택·대안·증명] **migration up·down·호환 순서**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T06 · account·shop·profile·leaderboard 데이터 일관성

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0861 [동작 원리] **account·shop·profile·leaderboard 데이터 일관성**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0862 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **account·shop·profile·leaderboard 데이터 일관성**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0863 [트레이드오프] **account·shop·profile·leaderboard 데이터 일관성**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0864 [선택·대안·증명] **account·shop·profile·leaderboard 데이터 일관성**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T07 · matchmaking ticket·game server capacity·admission

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0865 [동작 원리] **matchmaking ticket·game server capacity·admission**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0866 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **matchmaking ticket·game server capacity·admission**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0867 [트레이드오프] **matchmaking ticket·game server capacity·admission**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0868 [선택·대안·증명] **matchmaking ticket·game server capacity·admission**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T08 · replay metadata·object storage·upload retry

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0869 [동작 원리] **replay metadata·object storage·upload retry**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0870 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **replay metadata·object storage·upload retry**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0871 [트레이드오프] **replay metadata·object storage·upload retry**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0872 [선택·대안·증명] **replay metadata·object storage·upload retry**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T09 · Docker Compose의 DB·Redis·Kafka health dependency

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0873 [동작 원리] **Docker Compose의 DB·Redis·Kafka health dependency**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0874 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **Docker Compose의 DB·Redis·Kafka health dependency**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0875 [트레이드오프] **Docker Compose의 DB·Redis·Kafka health dependency**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0876 [선택·대안·증명] **Docker Compose의 DB·Redis·Kafka health dependency**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D22-T10 · backend-ci 실패를 unit·integration·service boot로 분해하는 법

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`
- 과장 금지선: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.

- Q0877 [동작 원리] **backend-ci 실패를 unit·integration·service boot로 분해하는 법**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0878 [한계] `.md/interview/database.md`, `Services/docker-compose.yml`, `Services/internal/matchmaking/service.go`, `Services/internal/replay/service.go`, `.github/workflows/backend-ci.yml`에서 **backend-ci 실패를 unit·integration·service boot로 분해하는 법**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0879 [트레이드오프] **backend-ci 실패를 unit·integration·service boot로 분해하는 법**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 개인 local E2E와 production traffic 운영을 구분하고 CI 실패는 로그·의존 서비스·테스트 층을 먼저 분리한다.
- Q0880 [선택·대안·증명] **backend-ci 실패를 unit·integration·service boot로 분해하는 법**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D23. StarCraft WinAPI 프로젝트

### D23-T01 · WinMain·message loop·WndProc 전체 흐름

- 우선순위: `P0`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0881 [동작 원리] **WinMain·message loop·WndProc 전체 흐름**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0882 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **WinMain·message loop·WndProc 전체 흐름**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0883 [트레이드오프] **WinMain·message loop·WndProc 전체 흐름**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0884 [선택·대안·증명] **WinMain·message loop·WndProc 전체 흐름**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T02 · GDI double buffering과 화면 갱신

- 우선순위: `P0`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0885 [동작 원리] **GDI double buffering과 화면 갱신**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0886 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **GDI double buffering과 화면 갱신**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0887 [트레이드오프] **GDI double buffering과 화면 갱신**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0888 [선택·대안·증명] **GDI double buffering과 화면 갱신**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T03 · scene·object·manager 구조와 update-render 순서

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0889 [동작 원리] **scene·object·manager 구조와 update-render 순서**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0890 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **scene·object·manager 구조와 update-render 순서**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0891 [트레이드오프] **scene·object·manager 구조와 update-render 순서**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0892 [선택·대안·증명] **scene·object·manager 구조와 update-render 순서**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T04 · unit·building 상태와 command 처리

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0893 [동작 원리] **unit·building 상태와 command 처리**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0894 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **unit·building 상태와 command 처리**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0895 [트레이드오프] **unit·building 상태와 command 처리**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0896 [선택·대안·증명] **unit·building 상태와 command 처리**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T05 · grid·A* pathfinding 구현

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0897 [동작 원리] **grid·A* pathfinding 구현**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0898 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **grid·A* pathfinding 구현**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0899 [트레이드오프] **grid·A* pathfinding 구현**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0900 [선택·대안·증명] **grid·A* pathfinding 구현**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T06 · attack-move에서 이동·탐색·공격 전환

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0901 [동작 원리] **attack-move에서 이동·탐색·공격 전환**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0902 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **attack-move에서 이동·탐색·공격 전환**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0903 [트레이드오프] **attack-move에서 이동·탐색·공격 전환**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0904 [선택·대안·증명] **attack-move에서 이동·탐색·공격 전환**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T07 · collision·occupancy·unit separation

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0905 [동작 원리] **collision·occupancy·unit separation**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0906 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **collision·occupancy·unit separation**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0907 [트레이드오프] **collision·occupancy·unit separation**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0908 [선택·대안·증명] **collision·occupancy·unit separation**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T08 · projectile·damage·pending delete lifetime

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0909 [동작 원리] **projectile·damage·pending delete lifetime**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0910 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **projectile·damage·pending delete lifetime**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0911 [트레이드오프] **projectile·damage·pending delete lifetime**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0912 [선택·대안·증명] **projectile·damage·pending delete lifetime**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T09 · resource·animation·sound manager 역할

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0913 [동작 원리] **resource·animation·sound manager 역할**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0914 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **resource·animation·sound manager 역할**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0915 [트레이드오프] **resource·animation·sound manager 역할**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0916 [선택·대안·증명] **resource·animation·sound manager 역할**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D23-T10 · 프로젝트에서 배운 저수준 구조와 현재 한계

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.

- Q0917 [동작 원리] **프로젝트에서 배운 저수준 구조와 현재 한계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0918 [한계] `C:/Users/user/Desktop/Starcraft_public_2026-07-22/README.md`, `C:/Users/user/Desktop/Starcraft_public_2026-07-22/Starcraft.cpp`, `.md/interview/experience-projects.md`에서 **프로젝트에서 배운 저수준 구조와 현재 한계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0919 [트레이드오프] **프로젝트에서 배운 저수준 구조와 현재 한계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: WinAPI/GDI 학습 프로젝트의 구현 근거를 말하되 현대 엔진 성능·네트워크 경험으로 확대하지 않는다.
- Q0920 [선택·대안·증명] **프로젝트에서 배운 저수준 구조와 현재 한계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D24. Minecraft Dungeons 팀 프로젝트

### D24-T01 · DirectX9 Engine DLL과 Client 실행 경계

- 우선순위: `P0`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0921 [동작 원리] **DirectX9 Engine DLL과 Client 실행 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0922 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **DirectX9 Engine DLL과 Client 실행 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0923 [트레이드오프] **DirectX9 Engine DLL과 Client 실행 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0924 [선택·대안·증명] **DirectX9 Engine DLL과 Client 실행 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T02 · select 기반 TCP 전용 서버와 20TPS loop

- 우선순위: `P0`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0925 [동작 원리] **select 기반 TCP 전용 서버와 20TPS loop**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0926 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **select 기반 TCP 전용 서버와 20TPS loop**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0927 [트레이드오프] **select 기반 TCP 전용 서버와 20TPS loop**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0928 [선택·대안·증명] **select 기반 TCP 전용 서버와 20TPS loop**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T03 · PacketDef framing·type·client-server 계약

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0929 [동작 원리] **PacketDef framing·type·client-server 계약**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0930 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **PacketDef framing·type·client-server 계약**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0931 [트레이드오프] **PacketDef framing·type·client-server 계약**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0932 [선택·대안·증명] **PacketDef framing·type·client-server 계약**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T04 · snapshot broadcast와 client state 적용

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0933 [동작 원리] **snapshot broadcast와 client state 적용**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0934 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **snapshot broadcast와 client state 적용**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0935 [트레이드오프] **snapshot broadcast와 client state 적용**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0936 [선택·대안·증명] **snapshot broadcast와 client state 적용**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T05 · Ender Dragon 패턴·IK·공격 판정

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0937 [동작 원리] **Ender Dragon 패턴·IK·공격 판정**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0938 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **Ender Dragon 패턴·IK·공격 판정**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0939 [트레이드오프] **Ender Dragon 패턴·IK·공격 판정**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0940 [선택·대안·증명] **Ender Dragon 패턴·IK·공격 판정**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T06 · ImGui map editor의 block picking·save·load

- 우선순위: `P1`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0941 [동작 원리] **ImGui map editor의 block picking·save·load**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0942 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **ImGui map editor의 block picking·save·load**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0943 [트레이드오프] **ImGui map editor의 block picking·save·load**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0944 [선택·대안·증명] **ImGui map editor의 block picking·save·load**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T07 · stage별 batch·quadtree·face culling 선택

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0945 [동작 원리] **stage별 batch·quadtree·face culling 선택**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0946 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **stage별 batch·quadtree·face culling 선택**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0947 [트레이드오프] **stage별 batch·quadtree·face culling 선택**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0948 [선택·대안·증명] **stage별 batch·quadtree·face culling 선택**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T08 · Sine·Gerstner·FFT ocean 실험과 최종 선택

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0949 [동작 원리] **Sine·Gerstner·FFT ocean 실험과 최종 선택**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0950 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **Sine·Gerstner·FFT ocean 실험과 최종 선택**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0951 [트레이드오프] **Sine·Gerstner·FFT ocean 실험과 최종 선택**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0952 [선택·대안·증명] **Sine·Gerstner·FFT ocean 실험과 최종 선택**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T09 · 5명 시작·4명 완주에서 팀장 역할과 인수

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0953 [동작 원리] **5명 시작·4명 완주에서 팀장 역할과 인수**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0954 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **5명 시작·4명 완주에서 팀장 역할과 인수**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0955 [트레이드오프] **5명 시작·4명 완주에서 팀장 역할과 인수**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0956 [선택·대안·증명] **5명 시작·4명 완주에서 팀장 역할과 인수**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D24-T10 · commit·PR·통합 수치가 코드 기여율과 다른 이유

- 우선순위: `P2`
- 코드·문서 앵커: `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`
- 과장 금지선: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.

- Q0957 [동작 원리] **commit·PR·통합 수치가 코드 기여율과 다른 이유**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0958 [한계] `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Shared/PacketDef.h`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Server/CGameLoop.cpp`, `C:/Users/user/Desktop/SR_MinecraftDungeons/SR_Minecraft_Dungeons/Client/Code/CEnderDragon.cpp`, `.md/interview/experience-projects.md`에서 **commit·PR·통합 수치가 코드 기여율과 다른 이유**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0959 [트레이드오프] **commit·PR·통합 수치가 코드 기여율과 다른 이유**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: 5명 시작·4명 완주와 본인 팀장·서버·통합 기여를 구분하고 미보존 FPS·draw-call 개선율을 만들어내지 않는다.
- Q0960 [선택·대안·증명] **commit·PR·통합 수치가 코드 기여율과 다른 이유**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

## D25. Liberation·NYPC·행동·AI 저작권

### D25-T01 · Liberation의 기획·Blueprint 구현·Steam 출시 목표

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0961 [동작 원리] **Liberation의 기획·Blueprint 구현·Steam 출시 목표**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0962 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **Liberation의 기획·Blueprint 구현·Steam 출시 목표**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0963 [트레이드오프] **Liberation의 기획·Blueprint 구현·Steam 출시 목표**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0964 [선택·대안·증명] **Liberation의 기획·Blueprint 구현·Steam 출시 목표**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T02 · 1인 출시에서 scope·완성·배포를 끝낸 과정

- 우선순위: `P0`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0965 [동작 원리] **1인 출시에서 scope·완성·배포를 끝낸 과정**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0966 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **1인 출시에서 scope·완성·배포를 끝낸 과정**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0967 [트레이드오프] **1인 출시에서 scope·완성·배포를 끝낸 과정**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0968 [선택·대안·증명] **1인 출시에서 scope·완성·배포를 끝낸 과정**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T03 · Liberation 소스 미공개 상태에서 방어 가능한 증거

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0969 [동작 원리] **Liberation 소스 미공개 상태에서 방어 가능한 증거**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0970 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **Liberation 소스 미공개 상태에서 방어 가능한 증거**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0971 [트레이드오프] **Liberation 소스 미공개 상태에서 방어 가능한 증거**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0972 [선택·대안·증명] **Liberation 소스 미공개 상태에서 방어 가능한 증거**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T04 · NYPC 규칙 모델·deterministic simulator·oracle

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0973 [동작 원리] **NYPC 규칙 모델·deterministic simulator·oracle**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0974 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **NYPC 규칙 모델·deterministic simulator·oracle**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0975 [트레이드오프] **NYPC 규칙 모델·deterministic simulator·oracle**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0976 [선택·대안·증명] **NYPC 규칙 모델·deterministic simulator·oracle**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T05 · self-play·league·MCTS·평가와 Winters integration 금지 경계

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0977 [동작 원리] **self-play·league·MCTS·평가와 Winters integration 금지 경계**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0978 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **self-play·league·MCTS·평가와 Winters integration 금지 경계**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0979 [트레이드오프] **self-play·league·MCTS·평가와 Winters integration 금지 경계**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0980 [선택·대안·증명] **self-play·league·MCTS·평가와 Winters integration 금지 경계**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T06 · 왜 게임 서버·클라이언트·엔진 직무를 선택했는가

- 우선순위: `P1`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0981 [동작 원리] **왜 게임 서버·클라이언트·엔진 직무를 선택했는가**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0982 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **왜 게임 서버·클라이언트·엔진 직무를 선택했는가**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0983 [트레이드오프] **왜 게임 서버·클라이언트·엔진 직무를 선택했는가**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0984 [선택·대안·증명] **왜 게임 서버·클라이언트·엔진 직무를 선택했는가**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T07 · 실패를 재현·측정·수정·회귀로 닫은 대표 사례

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0985 [동작 원리] **실패를 재현·측정·수정·회귀로 닫은 대표 사례**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0986 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **실패를 재현·측정·수정·회귀로 닫은 대표 사례**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0987 [트레이드오프] **실패를 재현·측정·수정·회귀로 닫은 대표 사례**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0988 [선택·대안·증명] **실패를 재현·측정·수정·회귀로 닫은 대표 사례**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T08 · 팀 갈등·퇴사·인수 상황에서 리더로 한 판단

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0989 [동작 원리] **팀 갈등·퇴사·인수 상황에서 리더로 한 판단**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0990 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **팀 갈등·퇴사·인수 상황에서 리더로 한 판단**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0991 [트레이드오프] **팀 갈등·퇴사·인수 상황에서 리더로 한 판단**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0992 [선택·대안·증명] **팀 갈등·퇴사·인수 상황에서 리더로 한 판단**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T09 · Codex·Claude 사용 범위와 본인 저작·검증 증명

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0993 [동작 원리] **Codex·Claude 사용 범위와 본인 저작·검증 증명**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0994 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **Codex·Claude 사용 범위와 본인 저작·검증 증명**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0995 [트레이드오프] **Codex·Claude 사용 범위와 본인 저작·검증 증명**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q0996 [선택·대안·증명] **Codex·Claude 사용 범위와 본인 저작·검증 증명**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

### D25-T10 · 입사 후 90일 학습·기여 계획과 모르는 질문 대응

- 우선순위: `P2`
- 코드·문서 앵커: `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`
- 과장 금지선: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.

- Q0997 [동작 원리] **입사 후 90일 학습·기여 계획과 모르는 질문 대응**: 무엇을 해결하며 정확히 어떻게 동작하는가? 입력→핵심 상태 변화→출력과 owner·불변식을 쉬운 말로 설명하라.
- Q0998 [한계] `.md/interview/experience-projects.md`, `C:/Users/user/Desktop/NYPC/mushroom/README.md`, `C:/Users/user/Desktop/NYPC/mushroom/oracle/completebot.cpp`, `Tools/Interview/AIOff/README.md`에서 **입사 후 90일 학습·기여 계획과 모르는 질문 대응**의 근거를 찾고 적용 범위와 실패 경계를 추적하라. 어디까지만 써야 하며 어떤 입력·부하·수명·동시성 조건에서 깨지는가?
- Q0999 [트레이드오프] **입사 후 90일 학습·기여 계획과 모르는 질문 대응**을 사용해 얻는 것과 잃는 것은 무엇인가? 성능·복잡도·메모리·안전성·유지보수 비용을 비교하고 다음 과장 금지선을 먼저 적용하라: Liberation의 공개 증거 범위, NYPC 독립 Lab 경계, AI 보조와 본인 구현을 분리하며 모르는 코드를 안다고 말하지 않는다.
- Q1000 [선택·대안·증명] **입사 후 90일 학습·기여 계획과 모르는 질문 대응**을 선택한 당시 제약은 무엇이며 대안 두 가지는 무엇이었는가? AI 없이 최소 구현·요구 변경·회귀 테스트 중 하나를 수행해 '써봤다'가 아니라 '만들고 바꿀 수 있다'를 어떻게 증명할 것인가?

---

## 기계 검증 결과

- 도메인: `25`
- 주제: `250`
- 질문: `1000`
- 한 주제당 질문: `4`
