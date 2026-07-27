Session - CROSSFIRE 제출을 동결하고 Winters 공개 저장소·Notion을 정리한 뒤 펄어비스 지원 트랙으로 전환한다.
좌표: 없음 · 축: C4 수명은 선언된다, C8 검증이 병목

# 상태

- 2026-07-21 `[CROSSFIRE] 라이브 개발 클라이언트 담당 (시스템)` 지원서 제출 완료.
- 제출된 지원서 본문과 첨부 PDF는 현재 사실 기준인 `4인 팀 / 팀원 3명`과 DX12 실험 경계를 반영했다.
- 제출 후 Smilegate 폼은 동결한다. 이후 작업은 외부 GitHub·Notion 공개면과 다음 지원 트랙에 한정한다.
- 기존 Notion URL은 Smilegate 지원서에 연결되어 있으므로 펄어비스 전용 문구로 덮어쓰거나 URL을 바꾸지 않는다.

# 현재 증거

## 저장소

- 경로: `C:\Users\user\Desktop\Winters`
- 브랜치: `codex/2026-07-16-replay-backend-worktree`
- 원격: `https://github.com/tnestyle70/Winters_Engine.git`
- 감사 시점 상태: tracked modified 248개, untracked entry 120개.
- `.md/이력서`: 80개 파일, 약 5.5MB, 그중 67개가 HEAD에 tracked.
- 루트에는 빌드 로그, 캡처, `final_state.bin`, `profiler.json`, 임시 스크립트와 실행 산출물이 섞여 있다.
- 현재 worktree는 사용자와 다른 세션의 대규모 변경을 포함한다. 정리 작업에서 일괄 이동·삭제·reset 금지.
- 공개 HEAD의 과거 포트폴리오/면접 자료에는 Minecraft Dungeons를 `5인 시작` 기준으로 쓴 기록이 있다. 현재 지원 기준은 `5명으로 시작, 1명 중도 이탈, 4명이 최종 완주`이다. Git 이력 삭제나 역사 재작성은 별도 명시 승인 없이는 하지 않는다.

## 제출 보존본

- `C:\Users\user\Desktop\홍건보_CROSSFIRE_지원서_최종본.md`
- `C:\Users\user\Desktop\홍건보_CROSSFIRE_지원서_최종본.pdf`
- `C:\Users\user\Desktop\홍건보_CROSSFIRE_경력기술서.md`
- `C:\Users\user\Desktop\홍건보_CROSSFIRE_경력기술서.pdf`
- `C:\Users\user\Desktop\홍건보_CROSSFIRE_포트폴리오.md`
- `C:\Users\user\Desktop\홍건보_CROSSFIRE_포트폴리오.pdf`
- 동일 보존본은 `C:\Users\user\Desktop\이력서`에도 유지한다.

## Notion

- 제출 URL: `https://shy-scorpio-3d0.notion.site/39cb8c3c75e280b597c0fd2f7aaacc43`
- 현재 페이지 상단 이메일은 `tnestyle70@gmail.com`, 지원서·PDF는 `tnestyle702@naver.com`이다.
- 현재 페이지에는 `5인` 3건과 `4인` 3건이 혼재한다.
  - 자기소개: `DirectX 9 5인 팀 프로젝트`
  - 30초 요약: `DirectX 9 5인 프로젝트 팀장`
  - 성장 경로: `Minecraft Dungeons — 5인 팀장`
  - 목차·프로젝트 제목·인원 표는 이미 4인이다.
- 다음 세션은 수정 직전 페이지를 다시 fetch한 뒤, 다른 최신 편집을 보존하면서 이메일 1곳과 `5인 -> 4인` 3곳만 먼저 고친다.
- 수정 뒤 다시 fetch해 `tnestyle70@gmail.com = 0`, `5인 = 0`, `4인 = 6`을 확인한다.

# 목표와 성공 조건

1. Smilegate 제출 링크는 범용 포트폴리오로 안정적으로 유지한다.
2. Winters 공개 저장소의 현재 트리에서 이력서 원본·지원사별 문서·잡다한 실행 산출물·명백한 비제품 레거시를 분리한다.
3. Runtime/source/build 계약에 필요한 문서와 검증 증거는 보존한다.
4. 삭제 전 모든 후보를 `KEEP / MOVE_EXTERNAL / ARCHIVE_PRIVATE / DELETE_GENERATED / CONFIRM_NEEDED`로 분류한다.
5. 정리 완료 뒤 공개 루트 README와 주요 링크만으로 3분 검토가 가능해야 한다.
6. 기존 Smilegate URL을 훼손하지 않고 펄어비스용 별도 Notion 진입점과 지원 자산을 만든다.

# 소유권 경계

## 기본 KEEP

- `Engine`, `EngineSDK`, `Client`, `Server`, `Shared`, `Data`, `Shaders`, `Services`, `Tools`, `cmake`, `infra`
- `AGENTS.md`, `CLAUDE.md`, `.claude/gotchas.md`
- 활성 architecture compass, build contract, PLAN/RESULT와 재현 증거 중 현재 코드 경계를 설명하는 문서
- 공개 데모에 직접 필요한 `docs/media`, README 링크 자산

## 기본 MOVE_EXTERNAL 후보

- 지원사별 자기소개서, 경력기술서, 링크시트, 이력서 문장 은행
- Smilegate 제출 원본과 펄어비스 작성 자산
- StarCraft, Minecraft Dungeons, Liberation, NYPC의 지원용 서술 원본
- 목적지 기본안: `C:\Users\user\Desktop\이력서\archive\Winters_Engine_repo_extract\`

## DELETE_GENERATED 후보

- 재생성 가능한 루트 build log, 임시 capture, profiler dump, scratch script, cache, `tmp`, `output`, config별 산출물
- 삭제 전 `git ls-files`, 소비자 `rg`, 생성 명령과 `.gitignore`를 확인한다.
- tracked 증거 파일은 단순히 "잡다해 보인다"는 이유로 삭제하지 않는다.

## CONFIRM_NEEDED

- Winters의 공개 정체성을 `LoL MOBA 단일 제품`으로 좁힐지, 현재 Compass대로 `LoL + Elden 멀티클라이언트 엔진`으로 유지할지.
- `EldenRingClient`, `EldenRingEditor`, `LoLEditor`, `BreakPoint`, `Plan`, `Profiles`, `Replay`의 제품 소유권과 공개 필요성.
- Git 현재 이력에 남은 지원 문서를 단순 현재 트리 제거로 끝낼지, 별도 공개 저장소를 만들지. history rewrite는 기본 금지.

# 다음 세션 실행 순서

## 1. Notion P0 정합성 수정

- 현재 페이지 재-fetch.
- 이메일과 `5인` 3건만 최소 수정.
- 재-fetch와 공개 URL 확인.
- 기존 Smilegate URL은 범용 내용으로 동결하고 펄어비스용 페이지는 별도로 생성한다.

## 2. 저장소 정리 감사 PLAN 작성

- `.md/plan/2026-07-21_WINTERS_PUBLIC_REPOSITORY_CLEANUP_PLAN.md`를 새로 작성한다.
- 실제 파일별 tracked/untracked, 크기, 소비자, 생성 가능 여부를 표로 만든다.
- 삭제·이동 전 독립 sub-agent read-only 비평을 받고 P0/P1 잔존 0을 기록한다.
- 현재 dirty worktree의 다른 변경은 건드리지 않는다.

## 3. 비파괴 분리

- 외부 archive 목적지를 만들고 manifest와 SHA-256을 기록한다.
- 먼저 복사·해시 검증, 그 다음 현재 트리에서 제거 여부를 판단한다.
- recursive move/delete는 해석된 절대 경로가 Winters 또는 명시한 archive 내부인지 확인한 뒤 수행한다.
- Git 이력 재작성, force push, 대량 `git rm`은 별도 사용자 승인 전 금지.

## 4. 공개면 정리

- README를 `무엇을 만들었는가 -> 실행/영상 -> 핵심 구조 -> 검증 수치 -> 한계 -> 문서 지도` 순서로 정리한다.
- 과거 지원사 문서가 공개 첫 화면과 검색 결과를 오염하지 않도록 현재 트리에서 분리한다.
- 링크 200, 이미지/GIF 로드, 기본 branch에서 README 노출을 확인한다.

## 5. 펄어비스 전환

- 현재 공고·인재풀 입력 항목과 평가 기준을 공식 채용 페이지에서 다시 조사한다.
- 기존 범용 포트폴리오를 복제하거나 별도 landing page를 만들어 Pearl Abyss 게임플레이/클라이언트 직무에 맞춘다.
- 실제 플레이하지 않은 게임을 플레이했다고 쓰지 않는다. 검은사막·붉은사막은 플레이/조사 후 관찰 근거를 기록한다.
- 한 세션의 최소 30%는 실제 지원 자산 생성·공고 제출 같은 천장 작업에 쓴다. 저장소 청소만으로 세션을 끝내지 않는다.

# 검증

예측:

- Notion의 공식 연락처와 팀 인원 숫자가 지원서·첨부 PDF와 일치한다.
- 외부 archive의 파일 수·총 바이트·SHA-256 manifest가 이동 전 원본과 일치한다.
- `git status`에서 사용자 기존 변경은 보존되고 정리 PLAN에 명시한 파일만 delta로 나타난다.
- README와 공개 데모 링크가 기본 branch에서 정상 노출된다.
- source/build 파일을 정리하지 않았다면 빌드 결과는 불변이어야 한다. build contract 또는 source 경계를 건드렸다면 관련 build/smoke를 다시 수행한다.

확인 필요:

- 펄어비스용 Notion을 새 페이지로 만들지, 범용 페이지의 child page로 만들지 사용자 선택.
- Elden 관련 코드와 문서를 Winters 핵심 범위로 유지할지 사용자 선택.
- 외부 archive를 Desktop 폴더로 둘지 별도 private repository로 둘지 사용자 선택.

# 다음 세션 시작 프롬프트

`2026-07-21_SMILEGATE_SUBMITTED_REPO_NOTION_PEARL_ABYSS_HANDOFF.md를 읽고 시작한다. 먼저 현재 Notion을 다시 fetch해 이메일 1건과 5인 표기 3건만 최소 수정·재검증한다. 그 다음 저장소 전체를 KEEP/MOVE_EXTERNAL/ARCHIVE_PRIVATE/DELETE_GENERATED/CONFIRM_NEEDED로 감사하고, 실제 이동·삭제 전에 dated PLAN과 독립 비평 게이트를 통과한다. Smilegate 제출 URL은 범용 포트폴리오로 유지하고 펄어비스는 별도 페이지로 분기한다. 현재 dirty worktree와 사용자 변경을 절대 초기화하지 않는다.`

