#!/bin/bash
H=${H:-~/.agents/hooks/guard-bash.sh}; fail=0
t(){ printf '%s' "$2" | jq -Rs '{tool_input:{command:.}}' | bash "$H" >/dev/null 2>&1; r=$?; [ "$r" = "$1" ] || { echo "FAIL got $r want $1: $2"; fail=1; }; }
t 2 $'git commit -m "x\n\nCo-Authored-By: Claude <noreply@anthropic.com>"'
t 2 'gh pr create --body "🤖 Generated with [Claude Code]"'
t 0 'git commit -m "fix: dispatch ring radius"'
t 2 'git push --force origin main'
t 0 'git push --force-with-lease origin feat/x'
t 0 'git push origin main'
t 2 'rm -rf ~'
t 0 'rm -rf ./bin ./obj'
t 2 'rm -rf ~/'
t 2 'rm -rf /*'
t 2 'rm -Rf ~'
t 2 'rm -r -f ~'
t 2 'rm -rf "$HOME"'
t 2 'git push origin +main'
t 0 'rm -rf ~/tmp/x'
t 0 'grep -r "Co-Authored-By" .'
[ $fail = 0 ] && echo "guard-bash: all checks pass"; exit $fail
