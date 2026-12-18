@/Users/shekhovismoil/.codex/RTK.md

## Efficient sessions

- Read only the sections needed for the task; use bounded searches and tool output, then expand around relevant results. Preserve errors and enough context to diagnose failures.
- Coordinate checks across concurrent work: avoid running the same expensive suite against the same changes at the same time. Run required checks after the final relevant change, and rerun when changes or failures justify it.
- Keep long tasks focused; use the client's compaction or a fresh thread with a concise handoff when context becomes unwieldy. Retain decisions, constraints, and unfinished work.
- Delegate only when the expected benefit warrants the extra context and usage; respect explicit delegation requests and project rules.
- Brief long delegated work with its own worktree and branch, and have it push WIP commits early, so a stopped agent (rate limit, compaction) can be relaunched from that state.

## Documents

- Final specs, plans and handoff docs state the current decision and why. Leave out Q&A, review rounds, scores, rejected-option tables and "was X / changed on" history unless asked.

## Tools

- `ast-grep` (`sg`) is installed: use it for syntax-aware search and rewrites, for example `sg -p '$A.Result' -l csharp`, when a text grep would match comments or strings.
- `mise` is installed: when a project has a `mise.toml`, run its tools and tasks through it (`mise exec -- <cmd>`, `mise run <task>`) so versions match the project.

<!-- CODEGRAPH_START -->
## CodeGraph

In repositories indexed by CodeGraph (a `.codegraph/` directory exists at the repo root), reach for it BEFORE grep/find or reading files when you need to understand or locate code:

- **MCP tool** (when available): `codegraph_explore` answers most code questions in one call — the relevant symbols' verbatim source plus the call paths between them, including dynamic-dispatch hops grep can't follow. Name a file or symbol in the query to read its current line-numbered source. If it's listed but deferred, load it by name via tool search.
- **Shell** (always works): `codegraph explore "<symbol names or question>"` prints the same output.

If there is no `.codegraph/` directory, skip CodeGraph entirely — indexing is the user's decision.
<!-- CODEGRAPH_END -->

## Cua Driver (macOS GUI control)

The `cua-driver` MCP server can see and operate Mac apps (if its tools are deferred, load them by name; shell: `cua-driver`).

- Use it only when no CLI, API, file or built-in browser tool can do the job, or to verify something on screen.
- Ask before sending or posting messages, deleting data, buying, or changing system or security settings.
- Never type passwords or secrets. Stay in the background; don't steal focus.
