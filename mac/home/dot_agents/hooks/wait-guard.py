#!/usr/bin/env python3
"""PreToolUse hook for Claude Code: blocks sleeping on a background task's output file.

Claude Code wakes the agent when a background task ends, so a sleep only adds the time it overshoots.
Subagents are left alone: their turn must not end while they wait. Self-check: wait-guard.py --test
"""
import json, re, sys

OK = "WAIT_GUARD_OK=1"
TASK = r"/tasks/[\w*]+\.output"


def blocked(cmd):
    cmd = re.sub(r"<<-?\s*(['\"]?)(\w+)\1([^\n]*)\n.*?^\s*\2\s*$", r"\3", cmd, flags=re.S | re.M)  # heredoc text
    if OK in cmd:
        return False
    for name, path in re.findall(rf"\b(\w+)=(\S*{TASK})", cmd):  # f=…/tasks/x.output; tail $f
        cmd = re.sub(rf"\$(?:{name}\b|{{{name}}})", lambda _: path, cmd)
    loop = r"\b(?:until|while|for)\b.*?[;\n]\s*done\b"
    if any(re.search(r"\bsleep\s+\d", x) and re.search(TASK, x) for x in re.findall(loop, cmd, flags=re.S)):
        return True
    # A long sleep whose next command (after any cd or assignment) reads the task's output.
    then = rf"\bsleep\s+(\d+)\s*(?:;|&&|\n)\s*(?:(?:\w+=\S*|cd \S+)\s*(?:;|&&|\n)\s*)*[^;&\n]*{TASK}"
    return any(int(n) >= 20 for n in re.findall(then, cmd))


def test():
    out = "/private/tmp/claude-502/p/s/tasks/b4neal6s7.output"
    bad = [f"sleep 200; cat {out}", f"cd x && sleep 60 && tail -3 {out}", "sleep 590; cat $S/tasks/*.output",
           f"until grep -q done {out}; do sleep 5; done", f"for i in $(seq 59); do grep -q x {out} && break; sleep 10; done",
           f"f={out}; for i in $(seq 59); do grep -q x $f && break; sleep 10; done", f"sleep 590; S=/a/b; cat {out}"]
    good = [f"cat {out}", f"sleep 2; cat {out}", "sleep 60; curl localhost:5000/health", f"{OK} sleep 60; cat {out}",
            "until curl -sf localhost:5000; do sleep 1; done", f"cat <<'E' > f\nsleep 99; cat {out}\nE", "ls", "",
            f"./serve & sleep 30; curl localhost:5000; cat {out}", f"while pgrep vite; do sleep 5; done; cat {out}"]
    for c in bad:
        assert blocked(c), f"should block: {c!r}"
    for c in good:
        assert not blocked(c), f"should allow: {c!r}"
    print(f"ok: {len(bad)} blocked, {len(good)} allowed")


if __name__ == "__main__":
    if sys.argv[1:] == ["--test"]:
        sys.exit(test())
    event = json.load(sys.stdin)
    if not event.get("agent_id") and blocked((event.get("tool_input") or {}).get("command") or ""):
        print(json.dumps({"hookSpecificOutput": {
            "hookEventName": "PreToolUse", "permissionDecision": "deny",
            "permissionDecisionReason":
                "Do not sleep on a background task: you are woken the moment it ends. Do other work, or end your turn "
                "(in T3 Code call t3_background_wait first). To look at progress now, read the output file without "
                f"sleeping. If the wake-up cannot work here, prefix the command with {OK}."}}))
