#!/bin/bash
input=$(cat)

cs=("$HOME/.claude/plugins/cache"/caveman/caveman/*/src/hooks/caveman-statusline.sh)
badge=$(echo "$input" | bash "${cs[${#cs[@]}-1]}" 2>/dev/null)

read -r ctx five seven <<<"$(echo "$input" | jq -r '[
  (.context_window.used_percentage // 0 | floor),
  (.rate_limits.five_hour.used_percentage // "-" | if type=="number" then floor else . end),
  (.rate_limits.seven_day.used_percentage // "-" | if type=="number" then floor else . end)
] | join(" ")')"

echo "${badge:+$badge }ctx:${ctx}% 5h:${five}% 7d:${seven}%"
