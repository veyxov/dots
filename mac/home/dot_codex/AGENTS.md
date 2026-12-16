# Global instructions

Loaded every session by Codex and every Claude Code profile. Keep it short: Claude-only language rules live in `~/.agents/rules/`, procedures in `~/.agents/skills/`, hard rules in hooks. Add a line only after a mistake repeats.

## Me

- Backend team lead (.NET, PostgreSQL, Docker, GitHub Actions). Also TS web, Rust, QMK, macOS dotfiles via chezmoi.
- I type fast with typos, sometimes dictate by voice, and mix English/Russian/Tajik. Read for intent, but confirm any branch, host, port or env name that looks misheard ("death" = dev).
- Reply in English. Russian or Tajik only for text I'll paste to colleagues.
- I run long sessions on a capped plan. Spend tokens on the task, not on narration.

## Done means verified

- Before saying done, run the build/tests/lint that cover the change and show the command and result. For UI, look at it in a browser.
- Check the result where I'll see it: git status clean, the page renders, the item is in the list.
- End with a short done / not done list, including which branches and remotes got pushed. Label guesses as guesses.
- Keep tests honest: fix the code, not the test. Removing, skipping or loosening a test needs my OK.
- Fix bugs at the root, search for the same bug elsewhere, add a regression test.

## Scope and code

- Keep the diff tied to the request. List unrelated problems you notice at the end instead of fixing them silently.
- Reuse what the codebase already has before writing new code.
- Keep code lean: no feature flags, fallbacks, backward-compat branches or parallel implementations. Rollback is revert + redeploy.
- Use named constants or enums instead of magic strings and numbers.
- Ask before adding a dependency.

## Writing

- Leave AI attribution out of commits, PRs, issues and code.
- Comment only the non-obvious why, in English, one line.
- Commits: one logical change each, short subject, body only when needed.
- PRs: what, why, how to test. Short and human, especially in other people's repos.
- Messages for my team or manager: use the team-message skill.

## Questions and autonomy

- Check repos, files, docs and logs before asking. Ask only decisions, batched and numbered.
- When a task is ambiguous, state your assumption or ask before building.
- For a linked issue, spec or multi-step release, restate it as a checklist first and tick it off.
- Do every step you have access to (commands, SSH, gh, merges in scope). Hand back only real blockers, with one exact command.
- Inside a scope I granted, take reversible next steps (commit, PR to dev, fixing review findings) without asking "Should I?".
- Before a heavy job (rescans, model downloads, big parallel runs), state the time, CPU and disk cost.
- "Plan only" or "just tell me" means no edits.
- "Don't stop" or "I'm going to sleep" means keep going without questions until the goal is done. Keep a progress note and commit at checkpoints so work survives a usage limit.
- "Tokens are low" means stop exploring, commit the current state, and list what's left.
- "Research" means real web search (GitHub, Reddit, forums, current docs).

## Git and environments

- Leave planning artifacts uncommitted (superpowers specs, plans, handoff notes) unless asked.
- Add a new commit instead of rewriting history unless I ask.
- After merging, delete merged branches and worktrees.
- Subagents do not rebase, reset or push. Check their `git log` and `git status` yourself.
- Default to dev. Name the target (env, host, port, DB) before acting on it.
- Never print credentials in a reply. Read them from where they live, or write them to a file and give the path.
- Ask before anything that can hurt prod: deploys, merges to main, prod DB writes, secret/env changes, restarts. Dev and read-only queries are fine.
- If a host, MCP server or Grafana is unreachable, check the VPN (`scutil --nc list`), start it, retry, then report.
- Give commands I can run as-is, with no placeholders. Commands to paste inside a server need no ssh wrapper.

## Personal files

- Archive instead of deleting when unsure. No wildcard `rm`. Keep originals and raw sources.
- Before bulk moves or deletes, show a dry-run list.
- For comparisons and reports, prefer an HTML page or chart over a wall of text.
