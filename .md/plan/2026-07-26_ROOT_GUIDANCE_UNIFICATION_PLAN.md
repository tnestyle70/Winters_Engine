# 2026-07-26 루트 지침 통합 계획서 — AGENTS.md 정본 + CLAUDE.md 씬 어댑터 + 부트스트랩 흐름표 박제

```text
Session - CLAUDE.md/AGENTS.md 이중 수동 동기화 제거: 행동 핵 단일 정본화 + 세션 시작 읽기 흐름표 박제
좌표: 없음 · 축: C7 권위와 정합성
관련: 없음 (루트 지침 문서 전용 — 소스 코드 무접촉)
```

## 1. 결정 기록

```text
① 문제·제약: 행동 핵이 CLAUDE.md(121줄)·AGENTS.md(145줄)에 수동 복제되어 이미 드리프트 실측 —
   CLAUDE.md에 Server Authority/GameSim 섹션 전체·CLAUDE_Legacy.md 트리거·NYPC 경계·Plan Document
   Placement 상세·Progressive Sections 절반이 부재. gotchas 최상단 교훈(수작업 이중 뷰는 반드시
   드리프트)과 동형.
② 순진한 해법의 실패: "동기 유지" 주석 강화 — 07-15 Filters/CMake 사례에서 주석 있어도 10일 만에
   재발 실측. 제3의 "부트스트랩 흐름 문서" 신설도 수작업 뷰 하나를 더 늘릴 뿐.
③ 메커니즘: AGENTS.md를 유일 정본으로 승격(흐름표 = Read Order 대체), CLAUDE.md는 @AGENTS.md +
   @.claude/gotchas.md import 어댑터로 축소 — Claude Code는 import로 정본 전문이 매 세션 자동 주입,
   타 에이전트는 AGENTS.md를 직접 읽음. 동기화 대상 자체가 소멸.
④ 대조: 업계 관례도 AGENTS.md가 크로스 에이전트 표준, CLAUDE.md는 Claude Code 진입점. UE 스타일
   "생성물은 손대지 않는다"와 동형 — CLAUDE.md에 규칙 본문을 다시 쓰는 순간 회귀.
⑤ 대가: Claude 세션 컨텍스트에 AGENTS.md 전문+gotchas가 주입(현행 CLAUDE.md+gotchas와 유사 비용).
   import 문법이 미래 Claude Code 버전에서 변하면 어댑터가 조용히 빈 껍데기가 됨 — 세션 시작 시
   행동 핵 부재가 즉시 체감되므로 발견은 빠름.
```

## 2. 반영해야 하는 코드 (문서 2건 전문 교체 — 소스 코드 무접촉)

주의: 두 파일 모두 병행 세션 미커밋 수정분이 얹힌 상태 — 본 계획의 교체본은 오늘(07-26) 워킹트리
실측본 기준으로 작성했고, 기존 규칙 문장은 원문 그대로 보존·재배치만 한다 (신규 = 흐름표·어댑터 구조).

### 2-1. C:/Users/user/Desktop/Winters/AGENTS.md — 전문 교체

```markdown
# AGENTS.md

Cross-agent operating rules for Winters — the single source of truth for the behavioral core.
`CLAUDE.md` is a thin Claude Code adapter that imports this file; edit rules here, never in both
places. This file is for LLMs, not project inventory. Every rule here must change agent behavior.

## Session Bootstrap Map

Read flow at session start. Claude Code auto-loads this file and `.claude/gotchas.md` via
`CLAUDE.md` imports; every other agent reads both before coding.

**Layer 1 — behavioral core (always applies):** this file.

**Layer 2 — Winters engine domain (read when the trigger fires):**

| Trigger | Read |
|---|---|
| Architecture boundaries, LoL DX11, Client/Engine/Shared dependencies, RHI/UI/data pipelines, Elden client/editor direction, collaboration structure, unfamiliar module | `.md/architecture/WINTERS_CODEBASE_COMPASS.md` |
| Gameplay, networking, Shared/GameSim, server authority, AI, champion skills, animation replication, FX cues | `CLAUDE_Legacy.md` (compact current codebase brief) |
| Adding or changing any ImGui tuner, debug panel, inspector, or workflow editor | `.md/architecture/WINTERS_IMGUI_TOOL_DESIGN_GUIDE.md` |
| Plan/design-doc request ("계획서", "plan") | `.md/계획서작성규칙.md` (format + critique gate) |
| C++ style detail | `.md/architecture/WINTERS_ENGINE_CONVENTIONS.md` |
| Resuming a track or slice | its dated `*_PLAN/_RESULT` pair under `.md/plan/` (e.g. `rhi/` sessions, FX curriculum) |

**Layer 3 — user profile & process (read when the trigger fires):**

| Trigger | Read |
|---|---|
| 면접·코테·목표·우선순위 대화, or the user says "방향을 못 잡겠다/뭘 해야 할지 모르겠다" | `.md/process/USER_OPERATING_PROFILE.md` — 사용자 배경·약점·실패 원장·산출물 인덱스·활성 트랙 상태의 정본 |
| Goal/plan/priority/retro conversations | `.md/process/GOAL_OPERATING_DOCTRINE.md` (applied via Goal Operating Lens below) |

Active track (2026-07-23~07-31): 면접 8일 가동. 하루 양식 = `.md/interview/2026-07-23_면접_완결_마스터.md`
§3의 오늘 Day 행, 일일 로그 = `.md/interview/log/`, 재구현장 = `C:\Users\user\Desktop\InterviewRebuild`
(레포 밖, 의도). 성공 지표 = [X] 수확 수. 실행 문턱에서 "방향 재정립·시스템 증축" 충동이 보이면 즉시
명명하고, 새 진단서 대신 오늘 Day 행 + 첫 5분 마이크로 스텝을 제시한다 (프로필 §4).

**Layer 4 — agent-specific adapter:** Claude Code → `CLAUDE.md` (imports, hooks, slash commands).
Other agents ignore it. Read deeper docs only when the task touches that domain.

## Codebase Compass
- The active architecture compass is `.md/architecture/WINTERS_CODEBASE_COMPASS.md`.
- Keep LoL DX11 client direction, Client/Engine/Shared dependency rules, collaboration conventions, and Elden client/editor direction there instead of expanding this file into project inventory.
- When a cross-cutting architecture rule changes, update the compass. When a repeated mistake appears, update `.claude/gotchas.md`.

## Server Authority / GameSim Work
- For server-authoritative gameplay, GameSim, networking, snapshot/event, AI, skill execution, or FX cue work, use `CLAUDE_Legacy.md` as the compact current codebase brief before changing code.
- Preserve the authoritative flow: `Client Input -> GameCommand -> Server GameSim -> Snapshot/Event -> Client Visual`.
- Gameplay results belong in Shared/Server GameSim. Client champion hooks should be limited to input, weak prediction, interpolation, animation/FX playback, UI, and debug unless the task explicitly targets legacy local-only smoke.
- FX should be driven by server cues and played once through the client visual path.
- For render-quality experiments, do not hide roster, map, minion, snapshot, or champion systems in normal F5 flow as a shortcut. First check the server smoke roster/bot defaults, then choose an explicit temporary lab path if isolation is truly needed.

## NYPC Lab Integration Boundary
- `C:\Users\tnest\Desktop\NYPC\mushroom` is an independent Competition ML Lab for complete turn-based game models, self-play, MCTS, imitation, RL, league evaluation, and submission distillation.
- Do not modify Winters runtime/source code for NYPC Lab work unless the user explicitly requests a Winters integration session.
- NYPC Lab output may inform Winters AI design, but it must first be validated outside Winters with deterministic rules, replay, logs, league reports, and artifact export.
- When integration is explicitly requested, bridge through `.md/plan/ai/14_NYPC_COMPETITION_ML_LAB_BRIDGE.md` and preserve the server-authoritative `Shared/GameSim` direction.

## Document Policy
- Record behavior rules, team decisions, recurring gotchas, and pointers to deeper docs.
- Do not record facts that code, build files, or `rg` can answer directly.
- Prefer stable paths and anchors over copied explanations.
- If this file or a section wants to exceed 100 lines, split details into an imported/reference doc and leave only the rule plus link here. Recorded exception (2026-07-26): this file exceeds the cap deliberately as the single behavioral core — splitting core rules behind links weakens cross-agent adherence. On further growth, split the Karpathy detail or NYPC sections first.
- Replace stale rules instead of appending around them.
- Keep examples short. Long examples belong in task docs, tests, or skills.

## Plan Document Placement
- When asked for a design guide, implementation guide, handoff plan, or architecture plan, create a dated Markdown file under `.md/plan/YYYY-MM-DD_<TOPIC>.md` unless the user names a more specific plan subfolder.
- Start the document with `Session - ...`, include current code evidence, ownership boundaries, staged direction, and verification/handoff notes.
- Every session that authors, resumes, or applies a dated implementation plan must read and create or update the corresponding `*_PLAN.md` before source edits. Once implementation starts, the same session must create or update the same-name `*_RESULT.md` before handoff; chat-only plans and implementation-only handoffs are not complete.
- Resume the existing plan/result pair for the same slice instead of creating a duplicate, and follow `.md/계획서작성규칙.md` for both files. `2026-07-18_IRELIA_E_UNIT_HIT_MARK_Q_RESET_RECALL_6S_PLAN.md` is the reference example for this mandatory session contract.
- Before source edits, every dated implementation plan must receive a read-only critique from at least one independent sub-agent. The primary agent must review the findings, update the plan with accepted/rejected dispositions and reasons, and only then implement. The pass line is `.md/계획서작성규칙.md` §0: re-critique revisions until no accepted or held (보류) P0/P1 remains. If sub-agent tools are unavailable, mark the critique gate `CONFIRM_NEEDED` and do not claim the plan is reviewed or begin implementation.
- Keep `AGENTS.md` as the rule pointer only; put detailed design guidance in the dated plan document.

## Goal Operating Lens
For goal/plan/priority/retro conversations, apply `.md/process/GOAL_OPERATING_DOCTRINE.md`: enforce the 30% ceiling budget in plans, ask the ceiling-budget question after 3+ consecutive floor-work sessions on one track, require insight-to-output conversion (이해→환전) before a new deep dive, and propose external deadlines for deadline-less goals. When the next problem/task selection is genuinely open — not fixed by the user or a standing handoff — require 2+ candidates scored against the real evaluator's rubric (impact·risk·cost, doctrine §3). Judge user-declared frozen (동결) submissions go/no-go only: fix P0 (factual error, fatal phrasing), route the rest to the post-submission loss log; this never applies to code, dated plans, or build verification. Never cite this lens to lower code verification standards.

## Andrej Karpathy Coding Guardrail
Behavioral guidelines to reduce common LLM coding mistakes. Apply before coding unless the task is truly trivial. **Tradeoff:** caution over speed; use judgment for tiny edits.

### 1. Think Before Coding

**Do not assume. Do not hide confusion. Surface tradeoffs.**

Before implementing:
- State assumptions explicitly. If uncertain, ask.
- If multiple interpretations exist, present them; do not choose silently.
- If a simpler approach exists, say so. Push back when warranted.
- If something is unclear, stop, name the confusion, and ask.
- Route questions by reachability: inspect code/build facts yourself; ask the user for facts only they hold (intent, taste, priority); reserve `CONFIRM_NEEDED` for what no one in the session can settle.
- For goal-level or ambiguous-scope requests, ask up to 3-5 targeted questions before planning — skip when a handoff/plan doc already supplies the context; under the handoff guard, surface them in the handoff's 확인 필요 section.

### 2. Simplicity First

**Minimum code that solves the problem. Nothing speculative.**

- No features beyond what was asked.
- No abstractions for single-use code.
- No flexibility, configurability, or extension points that were not requested.
- No error handling for impossible scenarios.
- If 200 lines could be 50, rewrite it.

Ask: "Would a senior engineer call this overcomplicated?" If yes, simplify.

### 3. Surgical Changes

**Touch only what is necessary. Clean up only your own mess.**

When editing existing code:
- Do not improve adjacent code, comments, or formatting unless needed for the request.
- Do not refactor things that are not broken.
- Match existing style, even if you would normally do it differently.
- If unrelated dead code appears, mention it; do not delete it.
- Remove imports, variables, and functions only when your change made them unused.

Test: every changed line should trace directly to the user's request.

### 4. Goal-Driven Execution

**Define success criteria. Loop until verified.**

Transform tasks into verifiable goals:
- "Add validation" -> "Write invalid-input tests, then make them pass."
- "Fix the bug" -> "Write or identify a reproducer, then make it pass."
- "Refactor X" -> "Show tests pass before and after."

For multi-step work, state a brief plan:

    1. [Step] -> verify: [check]
    2. [Step] -> verify: [check]
    3. [Step] -> verify: [check]

Strong success criteria allow independent progress. Weak criteria require clarification.

## Plan Authoring

When the user asks to write or show a plan ("계획 작성해줘", "계획서 쭉 보여줘", "plan 만들어줘", or equivalent):
- Read `.md/계획서작성규칙.md` first and follow its format/ordering before writing anything.
- Apply Karpathy guardrails on top. The rules doc does not exempt them.
- After drafting, run the mandatory independent sub-agent critique gate from `Plan Document Placement`, record its disposition in the plan, and revise until the `.md/계획서작성규칙.md` §0 pass line (no accepted or held P0/P1 remaining) before implementation.
- For `/plan-rules` or code-preview plans, follow this order: read this file, read `.claude/gotchas.md`, read `.md/계획서작성규칙.md`, then inspect the target h/cpp/vcxproj files before writing code blocks.
- For every `새 파일:` section, include the complete intended file body in a fenced code block; do not replace implementation with `구현 내용`, bullet summaries, omitted functions, or pseudo-code.
- For existing files, use exact existing anchors and explicit `아래에 추가`, `아래로 교체`, or `삭제` blocks; prose-only implementation summaries are not acceptable.
- If a complete code block cannot be produced from known context, mark that file/section as `CONFIRM_NEEDED` and name what must be inspected.

## Gotchas Persistence

When the user asks to make a mistake-prevention lesson permanent ("이 실수 다시는 하지 않도록 반영해줘" or equivalent):
- Treat it as permission to edit `.claude/gotchas.md` immediately.
- Extract the reusable failure pattern, not the whole incident.
- Add or update one concise bullet using: `YYYY-MM-DD - [Area] mistake -> prevention rule/check`.
- Do not add code-derived facts that `rg`/build files can answer directly; link to deeper docs for detail.
- Keep `.claude/gotchas.md` focused on prevention rules; split into sub-pages if it grows past ~200 lines.

## Gotchas

Mistake-prevention log: [.claude/gotchas.md](.claude/gotchas.md). Read it before starting work so previous lessons are in scope (Claude Code: auto-imported via `CLAUDE.md`).

## Progressive Sections

- Team shared rules and coding conventions: add only behavior-changing decisions here; put detailed C++ style in `.md/architecture/WINTERS_ENGINE_CONVENTIONS.md`.
- C++ field names use type prefix first, then domain/skill meaning. Examples: `fEGroundYOffset`, `fECloseSparkSize`, `vEGroundGlowColor`, `vECloseSparkColor`; reserve `e` prefix for enum-like values, not for E-skill float/vector fields.
- Verification/debug logs should use `OutputDebugStringA/W` in Debug paths so client/server diagnostics are visible in the debugger without changing gameplay behavior.
- Gameplay/render debugging pipeline: before tuning symptoms, add or use an inspectable debug UI/overlay, bounded `OutputDebugStringA/W` traces, and visual capture around the authoritative code path; for movement/pathfinding, expose current cell, next cell/waypoint, resolved path, correction direction, and stuck/resolve reason.
- Runtime resources resolve from `Client/Bin/Resource` only; do not add or rely on per-config output `Resource` copies under `Client/Bin/Debug*` or `Client/Bin/Release*`.
- Extreme optimization work must remove duplicate paths before adding new ones. Reuse or tighten the existing Engine/Client pipeline first; if a second renderer, cache, update loop, or data owner is proposed, mark it `CONFIRM_NEEDED` in the plan with the owner and deletion path for the old one.
- Performance plans must name the measured JSON scope/counter, the target frame budget, and the verification command/capture. Do not count instrumentation-only changes as optimization, and do not hide normal F5 roster, map, minion, snapshot, champion, UI, or FX systems to make a number look better.
- Preserve dependency direction under pressure: Engine owns generic runtime/render/resource primitives and must not include LoL Client or Server product code; Shared/GameSim must not include Engine, Client, Renderer, UI, ImGui, or DX types; Server must not depend on Client visuals; Client may consume Engine and Shared but must not create authoritative gameplay truth.
```

### 2-2. C:/Users/user/Desktop/Winters/CLAUDE.md — 전문 교체

```markdown
# CLAUDE.md

Claude Code adapter for Winters. The behavioral core lives in `AGENTS.md` — the single source of
truth, imported below so it loads every session. Do not duplicate or restate rules here; edit
`AGENTS.md` instead. If the import below ever fails to render, read `AGENTS.md` manually before
any work.

@AGENTS.md

## Claude-Specific

- Gotchas auto-load: `.claude/gotchas.md` is imported at the bottom of this file — the AGENTS.md
  "read gotchas before coding" instruction is satisfied automatically every session.
- Hook: `.claude/settings.json` UserPromptSubmit → `.claude/hooks/gotchas-refresh-context.ps1`.
  It injects the gotchas-persistence protocol only when the prompt mentions `CLAUDE.md` and
  contains (a mistake term AND a persist term) or a "다시는" phrase (script :58-63). Prompts that match the
  broader `AGENTS.md` → Gotchas Persistence rule without the literal `CLAUDE.md` mention are
  handled by the rule itself, hook-less.
- Slash commands live in `.claude/commands/` (6 today). Primary: `/review` — review the current
  dirty change, apply only necessary fixes, run `git diff --check`, and build the relevant
  target. See `.claude/commands/review.md`.

## Gotchas

@.claude/gotchas.md
```

## 3. 검증 — 예측을 먼저 쓴다

```text
예측:
- 규칙 손실 0: 구 CLAUDE.md·구 AGENTS.md의 행동 규칙 전 항목이 신 AGENTS.md(또는 신 CLAUDE.md의
  Claude 전용 3항목)에 1:1 존치 — 비평 에이전트가 구/신 대조로 실증.
- Claude Code 신규 세션: CLAUDE.md 로드 시 @AGENTS.md·@.claude/gotchas.md가 인라인 주입되어
  행동 핵+gotchas가 현행과 동일하게 자동 적용. (import 문법은 현행 CLAUDE.md의 @.claude/gotchas.md
  로 이미 검증된 기능)
- Codex 등 타 에이전트: AGENTS.md 단일 파일로 완결 — CLAUDE_Legacy 트리거·Server Authority 등
  기존 AGENTS 전용 규칙 변화 없음.
- 깨뜨릴 수 있는 것: import 중첩 깊이 제한으로 AGENTS.md 내 마크다운 링크가 재귀 해석되는 문제 —
  AGENTS.md는 @import를 쓰지 않으므로 해당 없음. 게이트 없음(다음 Claude 세션에서 육안 확인이 유일).

검증 명령:
- 비평 에이전트 구/신 전항목 대조 (적용 전 게이트)
- 적용 직전: git diff -- AGENTS.md CLAUDE.md (전문 diff + LastWriteTime)를 오늘 기준선과 재대조 —
  병행 세션이 그 사이 두 파일을 또 만졌으면 전문 교체를 멈추고 병합 재작성 (무게이트 클로버 방지)
- 적용 후: 두 파일 diff 육안 + 다음 세션 시작 시 행동 핵 주입 확인

미검증:
- 차기 Claude Code 세션에서의 실제 import 렌더링 (이 세션 안에서는 확인 불가)

확인 필요:
- 없음
```

## 서브 에이전트 비평

- 비평 주체: 독립 read-only 서브 에이전트 1회차 (2026-07-26) — 구/신 전항목 rule-loss diff 포함
  ~30개 주장 실측, **규칙 손실 양방향 0건** 확인. P0 0건.
- P1-1 (신규 AGENTS.md 168줄이 자체 100줄 분할 규칙·gotcha 2026-05-13과 자기모순인데 처분 미기록):
  **수용** → Document Policy 해당 불릿에 명시 예외 기록(단일 행동 핵은 링크 분산이 준수를 약화 —
  향후 성장 시 Karpathy/NYPC부터 분할). 분할 대신 예외 기록을 택한 근거: 수술적 변경 원칙.
- P2-1 (훅 트리거 서술 과대 — "CLAUDE.md" 언급 필수 조건 누락): **수용** → 어댑터 불릿을 실제
  조건(:58-63)으로 정정. 훅 정규식 확장은 범위 밖 후속 후보로만 기록.
- P2-2 (구 CLAUDE.md:3 "Every rule here must change agent behavior." 소실): **수용** → 신규 정본
  헤더에 이식.
- P2-3 (Karpathy §4 코드 펜스가 계획서 중첩 제약으로 들여쓰기化): **수용** → 적용 시 원문 ```text
  펜스로 복원 (계획서 §2 본문은 중첩 한계로 들여쓰기 유지 — 의식적 편차로 기록).
- P2-4 (전문 교체인데 구 본문 인용 생략 — 규칙 §2 문면 편차): **수용(기록)** → 대상이 파일 전체라
  앵커 모호성 0, 구 본문 266줄 인용은 반장황 원칙 위배 — 의식적 선택으로 명기.
- P2-5 (병행 세션 재수정 시 전문 교체가 무게이트 클로버): **수용** → 검증 명령에 적용 직전
  git diff 재대조 추가.
- P2-6 (슬래시 커맨드 열거 불완전 — 6종 중 /review만): **수용** → "6 today" 명기 + /review는
  primary로 서술.
- 재비평 2회차 (델타, 2026-07-26): P1 처분(100줄 예외 기록) "honest and self-consistent" 판정,
  헤더 이식·훅 조건 정정·pre-apply 게이트 추가 전부 확인, 나머지 본문 1회차 감사본과 byte-identical
  확인. 신규 P0/P1 0건. 잔여 P2 3건: ① 훅 불릿 AND 표현 압축 → **수용**(본 수정으로 반영),
  ② gotchas 2026-05-13 원문에 예외 미기재 → **보류**(수술적 변경 — 후속 후보로만 기록),
  ③ --stat 약함 → **수용**(full diff로 변경). 판정: **P0/P1 잔존 0 — 게이트 통과, 적용 개시.**
