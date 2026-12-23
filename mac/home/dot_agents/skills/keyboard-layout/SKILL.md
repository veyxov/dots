---
name: keyboard-layout
description: Use when editing, debugging, reviewing, or extending the user's Hands Down TSX keyboard setup across Kanata (macOS laptop), QMK (Ergohaven Imperial44), RussianTajikPhonetic2.keylayout, Rift, and Neru.
---

# Keyboard Layout & Input Architecture (Hands Down TSX)

## Design Principles & User Preferences
- **Minimal layers, zero transparency (`_`), block unused keys (`XX`)**: Never use `_` transparency on overlay layers. Unused keys on `nav`, `num`, `sym`, `win` must be `XX`.
- **Always show diff + visualization**: After any layout edit, show the `git diff` and render the updated layout visualization (`html_preview` → `html_render`).
- **Left-thumb primary**: User prefers the left thumb. Keep `T` + `NAV` on left thumb (`@ltnav`) and `SYM` + `Space` on `@symspc`.
- **Tajik 95% / Russian 5%**: Prioritize Tajik ergonomics (`з` on `'` base key, `ж` on `Repeat` after `з`).
- **Voice-first English, hand-typed Tajik**: FluidVoice (`Right Option`) handles most English prose (~441k chars / 72 days); Tajik is typed by hand, so Cyrillic ergonomics matter most.
- **Low hand-coded symbol volume**: KeyStats showed `(` 405× and `}` 2× in 34 days; digits `0, 2, 3, 1` account for 70.6% of digit presses and sit on index/middle home keys.
- **Workspace switching**: KeyStats showed ~35.7k switches in 34 days (mostly workspaces 1, 2, 4; `Opt+Tab` used 23×). Rift `workspace_auto_back_and_forth = true` handles repeat-press workspace toggling.

## Active Files & Components
- **Kanata config (laptop)**: `mac/home/dot_config/kanata/kanata.kbd` (live: `~/.config/kanata/kanata.kbd`, reload with `kr`, validate with `kanata --check --cfg ...`).
- **QMK firmware (split board)**: `qmk/qmk_firmware/keyboards/ergohaven/imperial44/keymaps/veyxov/` (`build.sh`, `tests/run.sh`, `FLASH-NOTE.md`). Kanata does **not** grab the Imperial44—QMK firmware alone drives it.
- **macOS input source**: `mac/home/Library/Keyboard Layouts/RussianTajikPhonetic2.keylayout` (installed to `~/Library/Keyboard Layouts/`). `lang-sync.swift` watches `TISCopyCurrentKeyboardInputSource` for `"Tajik"` in the ID and toggles Kanata's virtual `cyr` key.
- **Window & hint integration**: `mac/home/dot_config/rift/config.toml`, `mac/home/dot_config/neru/config.toml` (`label_alternation = "halves"` prevents hints from hitting same-hand chords/adaptives).
- **Behaviour tests**: `bin/kanata-test.py` runs the config through Kanata's simulator (build steps in its docstring). Run it after every edit and add a case for new behaviour. Look up physical letters in `defsrc` against `base`: `;` types O, `l` types U.
- **Lessons and timing data**: `docs/keyboard/lessons.md`.
- **Layout visualizer**: `bin/kanata-layout.py` + `bin/kanata-layout.html` → outputs interactive HTML (`~/.cache/kanata-layout.html`). Wrap `localStorage` in `try/catch` for sandboxed viewers.

## Kanata Layer Architecture (6 Layers)
| Layer | Trigger | Purpose |
|---|---|---|
| `base` | Default | Hands Down TSX alphas, adaptive keys, chords, thumb holds |
| `nav` | Hold `T` (`@ltnav`) | Editing, one-shot mods (`@osalt/ossft/osctl/osmet`), arrows, zoom, scroll (`@mwl/d/u/r`), `mrtp` |
| `num` | One-shot `1` (`@osl`) or toggle `v + spc` (`@numtog`) | Digits `0–9`, `+` (`S-=`), `.`, `-`, `bspc`, `rpt`, `spc`, `tab`, `esc` (exit) |
| `sym` | Hold `Space` (`@symspc`) | Programming/punctuation symbols, `S-ret` on thumb |
| `win` | Hold `.` (`@win`) or the Tab thumb (`@tabw`, for when the right hand is on the mouse) | Rift workspaces (`1–4`), scrolling/window move/resize, Neru modes, `Lock` (`win + esc`) |
| `standard` | `LShift + RShift` (`@std` / `@unstd`) | Plain QWERTY with Mac F-row legends for games/video |

## Cyrillic / Tajik (`RussianTajikPhonetic2.keylayout`) & Repeat Rules
- **Why `Phonetic2` exists**: The old `RussianTajikPhonetic` mapped digits `1, 2, 3` to `қ, ҷ, ю` and Shift+`я`/`ы` to `?`/`ъ`. `Phonetic2` keeps ASCII digits and `Shift+я = Я`, `Shift+ы = Ы`.
- **Single-key vs Repeat letters**:
  - `'` → `з` (Base), `M+P` → `ы`, `F+M` → `ь`, `/` → `я`.
  - **Repeat (`@rep`)** in `cyr` mode backspaces and emits `Left Option` + letter (`A-` / `A-S-` for shifted):
    - `и→ӣ`, `у→ӯ`, `г→ғ`, `з→ж`, `е→ё`, `ш→щ`, `т→ц`, `ь→ъ`, `ч→ҷ`, `я→ю`.
- **Critical Kanata gotchas**:
  - **Never send `Right Option` (`ralt`)** from Kanata macros—`Right Option` is FluidVoice's dictation hotkey. Always use `Left Option` (`lalt` / `A-`).
  - **Never write `(macro bspc 2)`** in Kanata—bare digits in `macro` are parsed as millisecond delays!
  - **Release held letter before Repeat swap**: `(multi (release-key <k>) (macro bspc A-<k>))` prevents fast-roll `Option+<k>` misfires.
  - **Never press a virtual key repeatedly**: each `Press` of `cyr` fills one of 64 state slots until `Release`; when they run out no key works. `lang-sync` sends changes only and resends on `ConfigFileReload`.
  - **`rpt` drops modifiers**: `@rep` has explicit cases for Shift+Enter, Option+Backspace, workspace digits and Cmd/Ctrl shortcuts.
  - **`require-prior-idle` runs ~20 ms short** on `T`/`Space`, because chord keys are held back before the tap-hold sees them.
  - **SYM Cyrillic wrappers**: `@sq`, `@sdq`, `@srb`, `@srcb`, `@symslsh`, `@fques` use `switch ((input virtual cyr))` to send `Left Option` chords on keys that otherwise hold Cyrillic letters (`'`, `]`, `/`).
  - **Caps Word (`@cw`)**: Cyrillic mode uses `caps-word-custom-toggle` including `'`, `/`, `]` (`з`, `я`, `ь`) alongside `a–z`.

## Adaptive Keys (`base` only)
- `FM/PM → .L`, `MV → MB`, `PV → LV`, `GX → GS`, `UH → UA`, `AH → AU`, `EH → EO`, `NH → NL` (as tap macro), `YK → YI` (as tap macro).
- `PM` and the `H` rules skip the rewrite after letters where the typed pair is likelier (`adapt-not`), the `H` rules also after a Backspace: `npm`, `yeah`, `rahmat`, `muhammad`, `behind`. Keep the lists equal in `adaptive.h`.
- A rule earns its place only if it helps more pairs than it breaks. `VM → VL`, `LL → LM`, `DD → DC`, `GG → GF`, `LC → LP`, `FP → F{` broke more (`add` → `adc`, `welcome` → `welpome`), so they are not used.
- Note: `OH → OE` was intentionally dropped (`"oh"` is more frequent in dotfiles than `"oe"`).

## QMK Imperial44 Notes
- Build via `qmk/qmk_firmware/keyboards/ergohaven/imperial44/build.sh` (Docker) and run host tests via `tests/run.sh` (all must pass).
- `QK_MOUSE_BUTTON_2` was renamed `MS_BTN2` on current QMK; custom shift keys migrated to QMK key overrides.
- Before flashing the split board, check `FLASH-NOTE.md` (old board firmware predates `RussianTajikPhonetic2`).
