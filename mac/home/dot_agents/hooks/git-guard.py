#!/usr/bin/env python3
"""PreToolUse hook for Claude Code and Codex: blocks `git stash` and `git reset --hard`.

Agents share checkouts, so both can destroy another session's work.
Reading a stash (list, show) is allowed. Self-check: git-guard.py --test
"""
import json, re, shlex, sys

OK = "GIT_GUARD_OK=1"
WRAPPERS = {"rtk", "bypass", "proxy", "heavy", "sudo", "command", "env", "time", "nice", "nohup", "exec",
            "timeout", "xargs", "if", "then", "else", "do", "while", "until", "!", "{", "$"}
SHELLS = {"bash", "sh", "zsh", "eval"}
GIT_OPTS_WITH_VALUE = {"-C", "-c", "--git-dir", "--work-tree", "--namespace"}


def segments(cmd):
    cmd = re.sub(r"<<-?\s*(['\"]?)(\w+)\1([^\n]*)\n.*?^\s*\2\s*$", r"\3", cmd, flags=re.S | re.M)  # heredoc text
    cmd = cmd.replace("\\\n", " ").replace("\n", " ; ").replace("`", " ; ")
    try:
        lex = shlex.shlex(cmd, posix=True, punctuation_chars="();<>|&")
        lex.whitespace_split, lex.commenters = True, ""
        tokens = list(lex)
    except ValueError:  # unbalanced quote: a rough split still catches the plain cases
        tokens = re.sub(r"([;&|()]+)", r" \1 ", cmd).split()
    seg = []
    for t in tokens:
        if t and set(t) <= set("();|&"):
            yield seg
            seg = []
        else:
            seg.append(t)
    yield seg


def blocked(cmd):
    """Return the name of the blocked git command, or None."""
    for seg in segments(cmd):
        i, allowed = 0, False
        while i < len(seg) and (seg[i] in WRAPPERS or re.match(r"\w+=|-|\d+[smh]?$", seg[i])):
            allowed |= seg[i] == OK
            i += 1
        if i == len(seg) or allowed:
            continue
        word, args = seg[i].rsplit("/", 1)[-1], seg[i + 1:]
        if word in SHELLS:
            for a in args:
                if " " in a and (hit := blocked(a)):
                    return hit
            if word == "eval" and (hit := blocked(" ".join(args))):
                return hit
        if word != "git":
            continue
        while args and args[0].startswith("-"):
            args = args[2 if args[0] in GIT_OPTS_WITH_VALUE else 1:]
        if args[:1] == ["stash"] and args[1:2] not in (["list"], ["show"]):
            return "git stash"
        if args[:1] == ["reset"] and "--hard" in args:
            return "git reset --hard"
    return None


def test():
    bad = ["git stash", "git stash pop", "git -C /a stash -u", "cd x && git reset --hard origin/dev",
           "rtk git stash", "git reset HEAD~1 --hard", "bash -c 'git stash'", "echo a\ngit stash\necho b",
           "x=$(git stash)", "FOO=1 git reset --hard", "/usr/bin/git stash push", "echo it's; git stash",
           "cat <<'E' > f\ntext\nE\ngit reset --hard", "cat <<E | tee f && git stash\ntext\nE",
           "if true; then git stash; fi", f"{OK} git stash; git reset --hard", "git stash;ls",
           "timeout 20 git reset --hard"]
    good = ["git stash list", "git stash show -p", "git reset --soft HEAD~1", "git reset file",
            "git commit -m 'stop using git stash'", "echo 'git reset --hard'", "rg 'git stash' docs",
            "cat <<'E' > f\ngit stash\nE\nls", f"{OK} git stash", f"cd x && {OK} git reset --hard",
            "git log --grep=stash", "git checkout stash", "# git stash", "", "ls"]
    for c in bad:
        assert blocked(c), f"should block: {c!r}"
    for c in good:
        assert not blocked(c), f"should allow: {c!r}"
    print(f"ok: {len(bad)} blocked, {len(good)} allowed")


if __name__ == "__main__":
    if sys.argv[1:] == ["--test"]:
        sys.exit(test())
    cmd = (json.load(sys.stdin).get("tool_input") or {}).get("command") or ""
    hit = blocked(cmd if isinstance(cmd, str) else shlex.join(cmd))
    if hit:
        print(json.dumps({"hookSpecificOutput": {
            "hookEventName": "PreToolUse", "permissionDecision": "deny",
            "permissionDecisionReason":
                f"`{hit}` is blocked: other agents may have work in this checkout. Save your own changes as a patch "
                f"file or a WIP commit, or use your own worktree. Only if Ismoil explicitly asked for this command, "
                f"prefix it with {OK}."}}))
