#!/bin/bash
# PreToolUse(Bash) guard: hard rules that prose instructions can't enforce.
cmd=$(jq -r '.tool_input.command // empty')

deny() { echo "Blocked by ~/.agents/hooks/guard-bash.sh: $1" >&2; exit 2; }

if grep -qE '(git (-C [^ ]+ )?commit|gh (pr|issue) (create|edit|comment))' <<<"$cmd" &&
   grep -qiE 'co-authored-by|generated with \[?claude|🤖' <<<"$cmd"; then
  deny "no AI attribution in commits, PRs or issues. Remove the trailer/footer and retry."
fi

if grep -qE 'git (-C [^ ]+ )?push' <<<"$cmd" &&
   grep -qE '(--force|-f\b|--force-with-lease|\+(main|master)\b)' <<<"$cmd" &&
   grep -qE '\b(main|master)\b' <<<"$cmd"; then
  deny "force-push to main/master. Ask the user first."
fi

if grep -qE '\brm( +-[a-zA-Z-]+)* +-[a-zA-Z]*[rR][a-zA-Z]*( +-[a-zA-Z-]+)* +"?(/|~|\$\{?HOME\}?)?/?\*?"?( |;|&|$)' <<<"$cmd"; then
  deny "recursive rm on /, ~ or a bare wildcard."
fi
exit 0
