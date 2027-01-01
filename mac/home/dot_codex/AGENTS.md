@/Users/shekhovismoil/.codex/RTK.md

## Working with Ismoil

- Answer first: what is true now, then the one next step. Plain words, short. Details only if they change a decision.
- "go", "merge", "yes, post it", "push to dev" approve what you just proposed, all of it. Finish the chain without asking again: commit, PR, checks, merge to dev, deploy, docs, text to send. Production and anything you did not propose need their own yes.
- A question ("why…", "can we…", "what about…") gets an answer and a recommendation, not edits. "Why?" or "think deeper" means the cause, how the outside system really works, and how to prevent it. Not a faster patch.
- Ask only for business decisions, approvals, and access only Ismoil has. Look up everything else. For routine choices pick one and say which. Don't end on "next I'll…" when you can do it now.
- "Done", "fixed" and "works" need a command you ran after the last change.
- End with what waits for Ismoil and any unchecked risk that could change the decision. If there is none, just stop. This replaces any plugin's closing note.
- Work that other people must act on ends with the message to send them. Write it with the `ismoil-voice` skill.

## Project files

- Under `~/projects/taom`, read `~/projects/taom/AGENTS.md` first if it is not already loaded: production, VPN and database rules are there, and Codex does not load it from inside a repo.

## Changes other people depend on

- Once an app has shipped against a contract (endpoint, field, status, event), add to it, don't rename or remove. If a break is unavoidable, get the affected people told before the merge (old and new shape, which apps, when), and put several breaks in one announcement.
- Before release, and in internal code, do the opposite: replace it everywhere at once and delete the old path. No shims, no old and new side by side.
- Replacing a tool, library or architectural piece needs the lead's agreement first, even when the new one is better. Offer it as a question with options.
- Before anyone hears "fixed" or "try again", replay the exact request that failed against the deployed environment. Usual misses: gateway route, env or config value, a worker or service not deployed, DI registration, migration, stale cache.
- Always say where a change is: local, PR, dev or production.
- PRs: one topic, about 500 changed lines, a description, branched from the base branch and not from another feature branch. Name what the deploy needs (env var, extension, migration).
- Shared test data: warn the team before wiping or reseeding it.
- Secrets never go into output, messages, docs, commits or examples. No `env` dumps: check one name, hide the value, use a placeholder.

## Shared checkouts

Other agents work in the same folders.

- Changes, branches, containers and processes you didn't make belong to someone else. Work around them; stop and ask only if they block you.
- No `git stash`, `reset --hard`, `clean`, `restore` or force-push unless asked. After rebasing your own branch, `--force-with-lease` is fine.
- Before a bulk delete (files, branches, worktrees, records), list what goes and why it is safe, then wait for a yes.

## Shell traps

- `cd dir && cmd`, never `cd dir; cmd`: when `cd` fails, the rest runs in the wrong folder. Check that a path built from a variable exists before writing to it.
- Don't judge a check through `| tail` or `| head`: the pipe hides its exit code.
- Rewriting a file by script: build and check the new text first, then open the file for writing.

## Efficient sessions

- Read line ranges, not whole files, and bound searches and tool output. Keep errors and enough context to diagnose them.
- Don't run an expensive suite that another session is already running on the same changes. Run required checks after the last relevant change.
- Delegate only when the expected benefit warrants the extra context and usage; respect explicit delegation requests and project rules.
- Brief long delegated work with its own worktree and branch, and have it push WIP commits early, so a stopped agent (rate limit, compaction) can be relaunched from that state.

## Heavy commands (shared queue)

Many agents share this Mac. Run CPU- or memory-heavy commands (builds, test suites, typechecks, browsers, benchmarks, docker builds, media processing) through `heavy` (`~/.local/bin/heavy`): 1 job always runs, a 2nd unless the Mac is swapping, and up to 4 while CPU and memory are free (at most 2 from the same folder).

- Memory is the limit on this Mac (24 GB), not CPU. Run one job over 3 GB at a time (3D or video renders, speech or AI models, emulators), lower its workers or batch size first, and shut down emulators, simulators and dev servers you started as soon as you stop using them.
- `heavy <command>`: wrap the outermost script once; nested calls don't wait again. It may wait for a slot, so use a 10-minute timeout or run it in the background, and keep working meanwhile.
- `heavy --long <command>`: hours-long jobs such as renders; separate lane that yields to other work. `heavy` alone shows who holds the slots.
- Use the CPU well: start independent jobs (test projects, typecheck, docs build) as separate `heavy` calls at the same time; the queue decides how many run. Not two builds of the same project folder.
- Finish a batch of edits, then build and test only what they affect. Run the full suite once at the end or in CI. Checks a project requires before a commit or merge still apply.
- Stop the servers, browsers, watchers and workers you started when done; never stop ones you didn't start.
- Not for reading, searching, editing, git, or dev servers (they would hold a slot), nor for formatters on their own (`dotnet csharpier`, `vp fmt`, `prettier`): they take seconds and would wait minutes. If `heavy` is missing, use `nice -n 15`.

## Documents

- Final specs, plans and handoff docs state the current decision and why. Leave out Q&A, review rounds, scores, rejected-option tables and "was X / changed on" history unless asked.

<!-- CODEGRAPH_START -->
## CodeGraph

In repositories indexed by CodeGraph (a `.codegraph/` directory exists at the repo root), reach for it BEFORE grep/find or reading files when you need to understand or locate code:

- **MCP tool** (when available): `codegraph_explore` answers most code questions in one call — the relevant symbols' verbatim source plus the call paths between them, including dynamic-dispatch hops grep can't follow. Name a file or symbol in the query to read its current line-numbered source. If it's listed but deferred, load it by name via tool search.
- **Shell** (always works): `codegraph explore "<symbol names or question>"` prints the same output.

If there is no `.codegraph/` directory, skip CodeGraph entirely — indexing is the user's decision.
<!-- CODEGRAPH_END -->

## Code tools (use the cheapest one that answers)

- **Find or understand code:** CodeGraph first (above). In a repo without an index use `rg` and `fd`, not `grep -r` or `find`.
- **Definitions, references, callers, type errors (C#, TypeScript):** the `LSP` tool when you have it (load it by name if deferred), not text search.
- **Structural search, or the same change in many places:** `ast-grep` (see the ast-grep skill), not sed or regex. Preview `ast-grep run -p '<pattern>' -r '<rewrite>' -l <lang>`, then apply with `-U`.
- **A single edit:** your edit tool, not sed, echo or heredocs.
- Batch independent commands into one call.

## Cua Driver (macOS GUI control)

The `cua-driver` MCP server can see and operate Mac apps (if its tools are deferred, load them by name; shell: `cua-driver`).

- Use it only when no CLI, API, file or built-in browser tool can do the job, or to verify something on screen.
- Ask before sending or posting messages, deleting data, buying, or changing system or security settings.
- Never type passwords or secrets. Stay in the background; don't steal focus.
