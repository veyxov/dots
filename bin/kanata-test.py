#!/usr/bin/env python3
"""Behaviour checks for the Kanata config, run through Kanata's own simulator.

Usage: KANATA_SIM=<path to kanata_simulated_input> bin/kanata-test.py [config.kbd]
Homebrew does not ship the simulator. Build it from the installed version's tag:
  git clone --depth 1 -b v1.12.0 https://github.com/jtroo/kanata && cd kanata && cargo build -p kanata-sim
Keys are physical QWERTY names; expected values are what macOS receives (A Option, C Ctrl, M Cmd, S Shift).
"""

import os, re, subprocess, sys, tempfile

SIM = os.environ.get("KANATA_SIM") or sys.exit("set KANATA_SIM")
CFG = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "../mac/home/dot_config/kanata/kanata.kbd")
MODS = {"LCtrl": "C", "RCtrl": "C", "LShift": "S", "RShift": "S", "LAlt": "A", "RAlt": "A", "LGui": "M", "RGui": "M"}


def run(script):
    with tempfile.NamedTemporaryFile("w", suffix=".txt") as f:
        f.write(script)
        f.flush()
        r = subprocess.run([SIM, "--cfg", CFG, "--sim", f.name], capture_output=True, text=True, timeout=60)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    held, out = [], []
    for way, key in re.findall(r"out:([↓↑])(\S+)", r.stdout):
        if key in MODS:
            held.append(MODS[key]) if way == "↓" else held.remove(MODS[key])
        elif way == "↓":
            out.append("".join(sorted(set(held))) + ("-" if held else "") + key)
    return " ".join(out)


def tap(k, hold=60, gap=90):
    return f"d:{k} t:{hold} u:{k} t:{gap} "


def taps(ks):
    return "".join(tap(k) for k in ks.split())


def hold(k, inner, pre=230):
    return f"d:{k} t:{pre} {inner}u:{k} t:300 "


def ch(ks, g=4):
    return "".join(f"d:{k} t:{g} " for k in ks.split()) + "t:50 " + "".join(f"u:{k} " for k in ks.split()) + "t:300 "


CYR = "vk:cyr:press t:300 "

CASES = [
    ("S+Enter chord", "S-Enter", ch("0 -")),
    ("Enter chord", "Enter", ch("p [")),
    ("Tab tap", "Tab", tap("b") + "t:200"),
    ("Tab hold q w e r = ws1-4", "A-Kb1 A-Kb2 A-Kb3 A-Kb4", hold("b", taps("q w e r"))),
    ("Tab hold + Shift + r (move)", "AS-Kb4", hold("b", tap("spc") + tap("r"))),
    ("right WIN hold q", "A-Kb1", hold(".", tap("q"))),
    ("WIN+g", "M-W", hold(".", tap("g"))),
    ("NAV f / k Enter", "Enter Enter", hold("c", tap("f") + tap("k"))),
    ("NAV down, Enter", "Down Enter", hold("c", tap("p") + tap("k"))),
    ("NAV pinky word delete", "A-BSpace A-BSpace", hold("c", tap("tab") * 2)),
    ("NAV Cmd, then w", "M-W", hold("c", tap("r")) + tap("t")),
    ("NAV Shift held + arrow", "S-Left", hold("c", "d:w t:80 " + tap("o") + "u:w t:20 ")),
    ("Shift a a", "S-A A", tap("spc") + tap("o") * 2),
    ("Shift held a e", "S-A S-E", hold("spc", tap("o") + tap("p"))),
    ("word delete, REP, REP", "A-BSpace A-BSpace A-BSpace", ch("o p") + tap("x") * 2),
    ("paste then REP", "M-V", ch("s d") + tap("x")),
    ("undo then REP", "M-Z", hold("c", tap("2")) + tap("x")),
    ("e REP REP", "E E E", tap("p") + tap("x") * 2),
    ("Shift+e REP", "S-E E", tap("spc") + tap("p") + tap("x")),
    ("Bspc REP", "A BSpace BSpace", tap("o") + tap("tab") + tap("x")),
    ("cyr i REP", "I BSpace A-I", CYR + tap("[") + tap("x")),
    ("cyr I REP", "S-I BSpace AS-I", CYR + tap("spc") + tap("[") + tap("x")),
    ("cyr i REP REP", "I BSpace A-I A-I", CYR + tap("[") + tap("x") * 2),
    ("cyr wordbspc REP", "A-BSpace A-BSpace", CYR + ch("o p") + tap("x")),
    ("cyr S-ret REP", "S-Enter S-Enter", CYR + ch("0 -") + tap("x")),
    ("lang chord", "C-Space", ch("w r")),
    ("num one-shot 3", "Kb3", tap("1") + tap("o")),
    ("num expires in 4s", "A", tap("1") + "t:4000 " + tap("o")),
    ("ah->au fm->fl pm->pl gx->gs", "A U F L P L G S", "".join(tap(k, 50, 60) for k in "o ] 3 4 5 4 a caps".split())),
    ("yeah, rahmat, behind keep the h", "Y E A H R A H M A T B E H I N D",
     "".join(tap(k, 50, 60) for k in "' p o ] q o ] 4 o c f p ] [ e r".split())),
    ("because, author, only still rewrite", "B E C A U S E Space A U T H O R Space O N L Y",
     "".join(tap(k, 50, 60) for k in "f p d o ] w p v o ] c ] ; q v ; e ] '".split())),
    ("Shift, type T slow after pause", "T", "t:600 d:c t:120 u:c t:200"),
    ("T double", "T T", tap("c") * 2),
    ("held T + O no Enter", "M-Space", hold("c", tap(";"))),
    ("paste with T held", "A-Right M-RBracket", hold("c", ch("s d"))),
    ("Shift 7s Enter", "S-Enter", tap("spc") + "t:7000 " + ch("p [")),
    ("S-ret, REP on NAV", "S-Enter S-Enter", ch("0 -") + hold("c", tap("x"))),
    ("Shift held Enter x2 REP", "S-Enter S-Enter S-Enter", "d:spc t:80 " + ch("p [") * 2 + "u:spc t:200 " + tap("x")),
    ("Cmd+Tab slow", "M-Tab", "d:lmet t:250 d:b t:200 u:b t:90 u:lmet t:100 "),
    ("Shift+Tab slow", "S-Tab", "d:spc t:250 d:b t:200 u:b t:90 u:spc t:100 "),
    ("Tab right after typing, rolled into a letter", "A Tab S", tap("o", 60, 20) + "d:b t:80 d:w t:20 u:b t:40 u:w t:200"),
    ("NAV zoom", "M-Minus M-Equal", hold("c", tap("i") + tap("ret"))),
    ("quick b+w", "A-Kb2", "t:300 d:b t:60 d:w t:60 u:w t:30 u:b t:100 "),
    ("Cmd click, ee", "E E", "d:lmet t:300 u:lmet t:1500 " + tap("p") + tap("x")),
    ("?? )) !!", "S-Slash S-Slash S-Kb0 S-Kb0 S-Kb1 S-Kb1", tap("-") + tap("x") + hold("v", tap("p")) + tap("x") + hold("v", tap("q")) + tap("x")),
    ("cyr ?? Yu", "AS-Slash AS-Slash S-Slash BSpace AS-Dot", CYR + tap("-") + tap("x") + tap("spc") + tap("0") + tap("x")),
    ("num 11", "Kb1 Kb1", tap("1") + tap("p") + tap("x")),
    ("sym ( after pause", "S-Kb9", hold("v", tap("["))),
]

# Limits: 2 ms inside gives the first result, 2 ms outside the second.
LIMITS = [
    ("Enter chord", 30, "Enter", "E I", lambda g: ch("p [", g)),
    ("Shift+Enter chord", 30, "S-Enter", "Slash S-Slash", lambda g: ch("0 -", g)),
    ("word delete chord", 30, "A-BSpace", "A E", lambda g: ch("o p", g)),
    ("Esc chord", 30, "Escape", "S N", lambda g: ch("w e", g)),
    ("copy chord", 30, "M-C", "G L", lambda g: ch("a s", g)),
    ("paste chord", 30, "M-V", "L C", lambda g: ch("s d", g)),
    ("z chord", 30, "Z", "M P", lambda g: ch("4 5", g)),
    ("language chord", 35, "C-Space", "S D", lambda g: ch("w r", g)),
    ("Tab chord", 14, "Tab", "N D", lambda g: ch("e r", g)),
    # the first letter is held back by its chord, or the output is a few ms late, so the real limit differs from the setting
    ("fm->fl", 295, "F L", "F M", lambda g: tap("3", 40, g - 40) + tap("4")),
    ("pm->pl", 195, "P L", "P M", lambda g: tap("5", 40, g - 40) + tap("4")),
    ("cah->cau", 235, "C A U", "C A H", lambda g: tap("d", 40, 160) + tap("o", 40, g - 40) + tap("]")),
    ("T tap", 188, "T", "", lambda g: tap("c", g)),
    ("Space tap", 208, "Space", "", lambda g: tap("v", g)),
    ("T guard", 113, "A T E", "A Down", lambda g: tap("o", 40, g - 40) + hold("c", tap("p", 40, 20), 260)),
    ("Space guard", 128, "A Space E", "A S-Kb0", lambda g: tap("o", 40, g - 40) + hold("v", tap("p", 40, 20), 260)),
    ("Tab thumb guard", 118, "A Tab S", "A A-Kb2", lambda g: tap("o", 40, g - 40) + "d:b t:80 d:w t:15 u:b t:40 u:w t:200"),
]
for name, limit, inside, outside, script in LIMITS:
    CASES += [(f"{name}, {g} ms", want, "t:300 " + script(g)) for g, want in ((limit - 2, inside), (limit + 2, outside))]

# A letter pressed before a slow thumb opens its layer stays a letter.
for thumb, name, early in (("c", "T", "l:U ':Y ;:O k:Minus f:B"), ("v", "Space", "6:V f:B ':Y c:T \\:K k:Minus ret:S-SColon")):
    for key, letter in (e.rsplit(":", 1) for e in early.split()):
        CASES.append((f"slow {name}, then {letter}", f"{name} {letter}", f"t:600 d:{thumb} t:150 d:{key} t:80 u:{thumb} t:40 u:{key} t:300"))

# Letter swaps by context; "<" is Backspace.
KEYS = dict(zip("jfmpvrsndwgBlcbaeihuoykt <", "2 3 4 5 6 q w e r t a - s d f o p [ ] l ; ' \\ c v tab".split()))
for typed, want in [w.split(">") for w in "npm>npm wpm>wpm vm>vm muhammad>muhammad shuhrat>shuhrat duh>dua ruh>ruh peh>peo beh>beh teh>teh inh>inh onh>onl yes<ah>yes<ah x<pm>x<pl x<uh>x<uh x<eh>x<eh x<nh>x<nh cah>cau bah>bah tah>tah gx>gs yk>yi mv>mb".split()]:
    keys = {**KEYS, "x": "caps"}
    script, last = "", ""
    for c in typed:
        script += tap("x" if c == last else keys[c], 50, 60)
        last = c
    CASES.append((f"typed {typed}", " ".join("BSpace" if c == "<" else c.upper() for c in want), "t:300 " + script))

bad = 0
for name, want, script in CASES:
    got = run(script)
    if got != want:
        bad += 1
        print(f"FAIL {name}\n  want {want}\n  got  {got}")
print(f"{len(CASES) - bad}/{len(CASES)} passed")
sys.exit(bool(bad))
