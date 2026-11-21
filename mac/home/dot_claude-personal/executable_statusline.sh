#!/bin/bash
input=$(cat)

# Glob past the version dir so plugin updates don't silently drop the badges
cache="$HOME/.claude-personal/plugins/cache"
cs=("$cache"/caveman/caveman/*/src/hooks/caveman-statusline.sh)
ps=("$cache"/ponytail/ponytail/*/hooks/ponytail-statusline.sh)
caveman=$(echo "$input" | bash "${cs[${#cs[@]}-1]}" 2>/dev/null)
ponytail=$(echo "$input" | bash "${ps[${#ps[@]}-1]}" 2>/dev/null)

read -r ctx five seven <<<"$(echo "$input" | jq -r '[
  (.context_window.used_percentage // 0 | floor),
  (.rate_limits.five_hour.used_percentage // "-" | if type=="number" then floor else . end),
  (.rate_limits.seven_day.used_percentage // "-" | if type=="number" then floor else . end)
] | join(" ")')"

badges="${caveman:+$caveman }${ponytail:+$ponytail }"
echo "[PERSONAL] ${badges}ctx:${ctx}% 5h:${five}% 7d:${seven}%"
