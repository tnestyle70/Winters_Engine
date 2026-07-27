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
  contains (a mistake term AND a persist term) or a "다시는" phrase (script :58-63). Prompts that
  match the broader `AGENTS.md` → Gotchas Persistence rule without the literal `CLAUDE.md`
  mention are handled by the rule itself, hook-less.
- Slash commands live in `.claude/commands/` (6 today). Primary: `/review` — review the current
  dirty change, apply only necessary fixes, run `git diff --check`, and build the relevant
  target. See `.claude/commands/review.md`.

## Gotchas

@.claude/gotchas.md
