#!/bin/bash
input=$(cat)

badge=$(echo "$input" | bash "$HOME/.claude/plugins/cache/caveman/caveman/0d95a81d35a9/src/hooks/caveman-statusline.sh" 2>/dev/null)

read -r ctx five seven <<<"$(echo "$input" | jq -r '[
  (.context_window.used_percentage // 0 | floor),
  (.rate_limits.five_hour.used_percentage // "-" | if type=="number" then floor else . end),
  (.rate_limits.seven_day.used_percentage // "-" | if type=="number" then floor else . end)
] | join(" ")')"

echo "${badge:+$badge }ctx:${ctx}% 5h:${five}% 7d:${seven}%"
