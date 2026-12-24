#!/bin/bash
input=$(cat)

# Glob past the version dir so plugin updates don't silently drop the badge
cache="$HOME/.claude-personal/plugins/cache"
ps=("$cache"/ponytail/ponytail/*/hooks/ponytail-statusline.sh)
ponytail=$(echo "$input" | bash "${ps[${#ps[@]}-1]}" 2>/dev/null)

read -r ctx five seven <<<"$(echo "$input" | jq -r '[
  (.context_window.used_percentage // 0 | floor),
  (.rate_limits.five_hour.used_percentage // "-" | if type=="number" then floor else . end),
  (.rate_limits.seven_day.used_percentage // "-" | if type=="number" then floor else . end)
] | join(" ")')"

echo "[PERSONAL] ${ponytail:+$ponytail }ctx:${ctx}% 5h:${five}% 7d:${seven}%"
