#!/usr/bin/env python3
"""Render the live Kanata layout as an interactive HTML page.

Reads ~/.config/kanata/kanata.kbd and names Hyper/Option chords from the
Rift and Neru bindings. Usage: bin/kanata-layout.py > layout.html
"""

import html
import json
import re
import sys
import tomllib
from datetime import datetime
from pathlib import Path

HOME = Path.home()
KBD = HOME / ".config/kanata/kanata.kbd"
RIFT = HOME / ".config/rift/config.toml"
NERU = HOME / ".config/neru/config.toml"
TEMPLATE = Path(__file__).with_name("kanata-layout.html")
KEYLAYOUT = HOME / "Library/Keyboard Layouts/RussianTajikPhonetic2.keylayout"
# Kanata key name -> macOS virtual keycode (ANSI/ISO), keycodes 0..47 in order; "_" = unused code.
VK = {k: i for i, k in enumerate("a s d f h g z x c v _ b q w e r y t 1 2 3 4 6 5 = 9 7 - 8 0 ] o u [ "
                                 "i p _ l j ' k ; \\ , / n m .".split()) if k != "_"} | {"grv": 50}

GLYPH = {
    "mrtp": "right click", "spc": "␣", "bspc": "⌫", "del": "⌦", "ret": "⏎", "tab": "⇥", "esc": "esc",
    "left": "←", "rght": "→", "up": "↑", "down": "↓", "home": "home", "end": "end",
    "pgup": "pg↑", "pgdn": "pg↓", "rpt": "repeat", "grv": "`", "nubs": "§", "caps": "caps",
    "lmet": "⌘", "rmet": "⌘", "lctl": "⌃", "rctl": "⌃", "lalt": "⌥", "ralt": "⌥",
    "lsft": "⇧", "rsft": "⇧", "brdn": "☀−", "brup": "☀+", "prev": "⏮", "pp": "⏯",
    "next": "⏭", "mute": "mute", "vold": "vol−", "volu": "vol+",
}
SHIFTED = dict(zip("1234567890-=[]\\;',./", "!@#$%^&*()_+{}|:\"<>?")) | {"grv": "~"}
MODS = {"C": "⌃", "A": "⌥", "S": "⇧", "M": "⌘"}
MODS_OF = {"lmet": "M", "lctl": "C", "lalt": "A", "lsft": "S"}
MOD_KEYS = {"lmet", "rmet", "lctl", "rctl", "lalt", "ralt", "lsft", "rsft"}
EDIT_KEYS = {"spc", "bspc", "del", "ret", "tab", "esc", "left", "rght", "up", "down",
             "home", "end", "pgup", "pgdn", "rpt"}
# Chords that no config file names (macOS or app shortcuts).
# Scroll names follow the screen, not kanata: 1.12 and 1.13 post the sign macOS reads the other way round.
NAMED = {"mwheel-left": "scroll ←", "mwheel-right": "scroll →", "mwheel-up": "scroll ↓", "mwheel-down": "scroll ↑"}

SYSTEM = {
    "C-A-M-4": "Screenshot", "C-A-M-v": "Clipboard", "C-M-q": "Lock screen",
    "C-spc": "Input source", "A-spc": "Launcher",
    "A-bspc": "Delete word", "A-rght": "Word →", "A-left": "Word ←",
    "M-C-rght": "Next monitor", "M-C-S-rght": "Move to monitor",
    "M-c": "Copy", "M-v": "Paste", "M-a": "Select all",
}
KEY_ALIASES = {"minus": "-", "equal": "=", "right": "rght", "space": "spc", "semicolon": ";",
               "backslash": "\\", "backspace": "bspc", "enter": "ret", "slash": "/",
               "comma": ",", "period": ".", "quote": "'", "leftsquarebracket": "[",
               "rightsquarebracket": "]", "backtick": "grv", "escape": "esc"}


def keylayout():
    """{map index: {keycode: output}}; 0 plain, 1 Shift, 2 Option, 3 Option+Shift. None if not installed."""
    if not KEYLAYOUT.exists():
        return None
    # Regex, not an XML parser: the file has control-char entities (&#x01;) XML 1.0 rejects.
    src = KEYLAYOUT.read_text()
    return {int(i): {int(c): out for c, o in re.findall(r'<key code="(\d+)" output="([^"]*)"', body)
                     if (out := html.unescape(o)).isprintable()}
            for i, body in re.findall(r'<keyMap index="(\d)">(.*?)</keyMap>', src, re.S)}


def chord_id(mods, key):
    key = key.lower()
    return "".join(sorted(mods)) + "-" + KEY_ALIASES.get(key, key)


def app_bindings():
    """Map normalized chord -> (short name, source command) from Rift and Neru."""
    out = {}
    mod_of = {"cmd": "M", "meta": "M", "alt": "A", "ctrl": "C", "shift": "S", "primary": "M", "option": "A"}
    key_map = {"minus": "-", "equal": "=", "backslash": "\\"}
    if RIFT.exists():
        keys = tomllib.loads(RIFT.read_text()).get("keys", {})
        for combo, val in keys.items():
            parts = [p.strip().lower() for p in combo.split("+")]
            *mods, key = parts
            if all(x in mod_of for x in mods):
                key = key_map.get(key, key)
                out[chord_id({mod_of[x] for x in mods}, key)] = (rift_name(val), "Rift: " + str(val))
    if NERU.exists():
        for m in re.finditer(r'"((?:\w+\+)+\w+)"\s*=\s*"([^"]+)"', NERU.read_text()):
            *mods, key = m[1].split("+")
            if all(x.lower() in mod_of for x in mods):
                out[chord_id({mod_of[x.lower()] for x in mods}, key)] = (neru_name(m[2]), "Neru: " + m[2])
    return out


def rift_name(val):
    if isinstance(val, str):
        return {
            "switch_to_last_workspace": "Last workspace",
            "prev_window": "Previous window",
            "next_window": "Next window",
            "resize_window_shrink": "Narrower",
            "resize_window_grow": "Wider",
            "center_selection": "Center",
            "switch_preset_column_width": "Column width",
            "toggle_fullscreen": "Fullscreen",
            "close_window": "Close window",
            "show_mission_control_all": "Overview",
        }.get(val, val.replace("_", " "))
    if isinstance(val, dict):
        if "switch_to_workspace" in val:
            return f"Workspace {val['switch_to_workspace'] + 1}"
        if "move_window_to_workspace" in val:
            return f"Send to {val['move_window_to_workspace'] + 1}"
        if "move_node" in val:
            d = val["move_node"].replace("left", "←").replace("right", "→").replace("down", "↓").replace("up", "↑")
            return f"Move {d}"
        if "toggle_window_floating" in val:
            return "Float"
        if "focus_display" in val:
            return "Next monitor"
        if "move_workspace_to_display" in val:
            return "Workspace to monitor"
    return str(val)


def neru_name(cmd):
    word = cmd.split()[0]
    return {"recursive_grid": "Fine grid", "monitor_select": "Pick monitor"}.get(word, word.capitalize())


# --- kanata s-expressions -------------------------------------------------

def tokenize(src):
    """Tokens with line numbers, plus the trailing ;; comment of each line."""
    src = re.sub(r"#\|.*?\|#", lambda m: "\n" * m[0].count("\n"), src, flags=re.S)
    tokens, notes = [], {}
    for n, line in enumerate(src.splitlines(), 1):
        code, _, note = line.partition(";;")
        if note.strip() and code.strip():
            notes[n] = note.strip()
        tokens += [(t, n) for t in re.findall(r'"[^"]*"|[()]|[^\s()]+', code)]
    return tokens, notes


def parse(tokens):
    """Nested lists; each list remembers the line it ends on as .end."""
    stack = [Node()]
    for tok, line in tokens:
        if tok == "(":
            stack.append(Node())
        elif tok == ")":
            node = stack.pop()
            node.end = line
            stack[-1].append(node)
        else:
            stack[-1].append(Atom(tok, line))
    return stack[0]


class Node(list):
    end = 0


class Atom(str):
    def __new__(cls, s, line):
        obj = super().__new__(cls, s)
        obj.end = line
        return obj


def show(x):
    return x if isinstance(x, str) else "(" + " ".join(show(i) for i in x) + ")"


class Layout:
    def __init__(self, src):
        tokens, self.notes = tokenize(src)
        self.aliases, self.alias_notes, self.layers, self.chords = {}, {}, {}, []
        self.apps = app_bindings()
        self.kl, self.cyr = keylayout(), False
        for form in parse(tokens):
            head = form[0]
            if head == "defsrc":
                self.src = [str(k) for k in form[1:]]
            elif head == "defalias":
                for name, expr in zip(form[1::2], form[2::2]):
                    self.aliases[name] = expr
                    self.alias_notes[name] = self.notes.get(expr.end, "")
            elif head == "deflayer":
                self.layers[str(form[1])] = list(form[2:])
            elif head.startswith("defchordsv2"):
                for i in range(1, len(form) - 4, 5):
                    keys, action, _, _, off = form[i:i + 5]
                    self.chords.append({"keys": [str(k) for k in keys], "off": [str(l) for l in off],
                                        **self.both(action), "note": self.notes.get(off.end, "")})

    def both(self, x):
        """describe(x), plus the Cyrillic view under "cyr" when the keylayout is installed."""
        d = self.describe(x)
        if self.kl:
            self.cyr = True
            d["cyr"] = self.describe(x)
            self.cyr = False
        return d

    def describe(self, x, note=""):
        """{tap, hold, shift, kind, raw, note} for one action."""
        d = {"raw": show(x), "note": note}
        if isinstance(x, str):
            if x.startswith("@"):
                inner = self.describe(self.aliases[x[1:]], self.alias_notes.get(x[1:], ""))
                return inner | {"raw": f"{x} = {inner['raw']}"}
            return d | self.key(x)
        op, args = x[0], x[1:]
        if op.startswith("tap-hold"):
            tap, hold = self.describe(args[2]), self.describe(args[3])
            return d | {"tap": tap["tap"], "kind": tap["kind"], "shift": tap.get("shift", ""),
                        "hold": hold["tap"], "holdKind": hold["kind"]}
        if op == "layer-while-held":
            return d | {"tap": args[0], "kind": "layer", "layer": str(args[0])}
        if op == "layer-switch":
            return d | {"tap": "→ " + args[0], "kind": "layer", "layer": str(args[0])}
        if op.startswith("one-shot"):
            inner = self.describe(args[1])
            return d | inner | {"raw": d["raw"], "note": note, "hold": "sticky", "holdKind": "mod"}
        if op == "switch":
            if self.cyr and show(args[0]) == "((input virtual cyr))":
                return self.describe(args[1], note) | {"raw": d["raw"]}
            # Show the fallback branch: `() action break` at the end.
            for i in range(len(args) - 3, -1, -1):
                if isinstance(args[i], list) and not args[i]:
                    pick = args[i + 1] if args[i + 1] != "XX" else args[1]  # XX fallback: show the guarded action
                    return self.describe(pick, note) | {"raw": d["raw"], "adaptive": not self.cyr and "t! adapt" in d["raw"]}
        if op == "fork":
            a, b = self.describe(args[0]), self.describe(args[1])
            return d | {"tap": a["tap"], "kind": a["kind"], "shift": b["tap"]}
        if op in ("multi", "unshift"):
            parts = [p for p in args if not (isinstance(p, list) and p and p[0] == "layer-switch")
                     and p != "@exnw"]
            return self.describe(parts[0], note) | {"raw": d["raw"]}
        if d["raw"].replace(" ", "").startswith("(macroC-(") and "spc" in d["raw"]:
            return d | {"tap": "Language", "kind": "system"}
        if op == "macro":
            # Bare numbers in a macro are delays, not keys.
            return d | {"tap": "".join(self.describe(k)["tap"] for k in args if not str(k).isdigit()), "kind": "symbol"}
        if op.startswith("caps-word"):
            return d | {"tap": "Caps word", "kind": "mod"}
        if op == "t!":
            return self.describe(args[1], note) | {"raw": d["raw"]}
        if op in NAMED:
            return d | {"tap": NAMED[op], "kind": "system"}
        return d | {"tap": op, "kind": "symbol"}

    def key(self, k):
        if k == "XX":
            return {"tap": "", "kind": "dead"}
        if k == "_":
            return {"tap": "", "kind": "pass"}
        if m := re.fullmatch(r"((?:[CASM]-)+)(.+)", k):
            mods = set(m[1].split("-")) - {""}
            if (cid := chord_id(mods, m[2])) in self.apps:
                name, src = self.apps[cid]
                kind = "pointer" if src.startswith("Neru") else "window"
                return {"tap": name, "kind": kind, "app": src}
            if k in SYSTEM:
                return {"tap": SYSTEM[k], "kind": "system"}
            if self.cyr and mods <= {"S", "A"} and (out := self.typed(m[2], ("A" in mods) * 2 + ("S" in mods))):
                return out
            if mods == {"S"}:
                return {"tap": SHIFTED.get(m[2], "⇧" + m[2]), "kind": "symbol"}
            if mods | {MODS_OF.get(m[2], "")} == set("CASM"):
                return {"tap": "Hyper", "kind": "mod"}
            glyphs = "✦" if mods == set("CASM") else "".join(MODS[c] for c in "CASM" if c in mods)
            return {"tap": glyphs + GLYPH.get(m[2], m[2]), "kind": "system"}
        if self.cyr and (out := self.typed(k, 0)):
            return out
        if k in MOD_KEYS:
            return {"tap": GLYPH[k], "kind": "mod"}
        if k in EDIT_KEYS:
            return {"tap": GLYPH[k], "kind": "edit"}
        if re.fullmatch(r"[a-z]", k):
            return {"tap": k, "kind": "letter", "shift": k.upper()}
        if k in SHIFTED:
            return {"tap": GLYPH.get(k, k), "kind": "symbol", "shift": SHIFTED[k]}
        if re.fullmatch(r"f\d+", k):
            return {"tap": k.upper(), "kind": "system"}
        if k in GLYPH:
            return {"tap": GLYPH[k], "kind": "system"}
        return {"tap": GLYPH.get(k, k), "kind": "symbol"}

    def typed(self, k, level):
        """What key k types in the Cyrillic keylayout at map level (0-3), or None."""
        out = self.kl[level].get(VK.get(k))
        if out:
            return {"tap": out, "kind": "letter" if out.isalpha() else "symbol",
                    "shift": self.kl[level | 1].get(VK[k], "")}

    def repeat_turns(self):
        """[letter, letter]: REP after a letter sends (macro bspc A-x) in Cyrillic."""
        if not self.kl:
            return None
        raw = show(self.aliases.get("rep", []))
        return [[self.kl[0][VK[a]], self.kl[2][VK[b]]]
                for a, b in re.findall(r"\(release-key (\S+)\) \(macro bspc A-(?!S-)(\S+?)\)", raw)]

    def data(self):
        layers = []
        for name, acts in self.layers.items():
            keys = {src: self.both(a) for src, a in zip(self.src, acts)}
            layers.append({"name": name, "keys": keys, "reach": self.reach(name)})
        return {"layers": layers, "chords": self.chords, "repeat": self.repeat_turns(),
                "source": str(KBD).replace(str(HOME), "~"),
                "generated": datetime.now().strftime("%-d %b %Y, %H:%M")}

    def reach(self, name):
        """How to get to a layer: [{keys, how}] from base keys and chords."""
        out = []
        for src, act in zip(self.src, self.layers["base"]):
            d = self.describe(act)
            if d.get("holdKind") == "layer" and d.get("hold") == name:
                out.append({"keys": [src], "how": "hold"})
            elif f"(layer-switch {name})" in d["raw"] and "(input real lsft)" in d["raw"]:
                out.append({"keys": ["lsft", src], "how": "press both"})
            elif d.get("layer") == name:
                out.append({"keys": [src], "how": "tap once" if d.get("hold") == "sticky" else "tap"})
        out += [{"keys": c["keys"], "how": "chord"} for c in self.chords
                if f"(layer-switch {name})" in c["raw"] and name != "base"]
        return out


def main():
    layout = Layout(KBD.read_text())
    html = TEMPLATE.read_text().replace("/*DATA*/null", json.dumps(layout.data(), ensure_ascii=False))
    sys.stdout.write(html)


if __name__ == "__main__":
    main()
