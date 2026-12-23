# veyxov keymap — Imperial44 (Hands Down Gold–derived)

Ergohaven Imperial44: split, 3x6 per hand + 4 thumb keys per hand (44 keys total), RP2040.
Base alpha layout is [Hands Down Gold](https://sites.google.com/alanreiser.com/handsdown/home) ("Neu", T-on-thumb variant), with a handful of positions swapped and home-row mods replaced by thumb-cluster mods. Reference implementation used for comparison: [neonfuzz/HandsDown](https://github.com/neonfuzz/HandsDown), `layouts/community/hands_down_gold/hdgold.c` + `keyboards/ergodox_ez/keymaps/hands_down_gold/keymap.c`.

## BASE layer

```
┌─────┬─────┬─────┬─────┬─────┐         ┌─────┬─────┬─────┬─────┬─────┐
│OSL/N│  J  │  F  │  M  │  P  │  V       Scrn   │  .  │  /  │  ?  │  '  │  _  │
├─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┤
│BSPC │  R  │  S  │  N  │  D  │  W        ,    │  A  │  E  │  I  │  H  │  :  │
├─────┼─────┼─────┼─────┼─────┤         ├─────┼─────┼─────┼─────┼─────┤
│ HYP │  X  │  G  │  L  │  C  │  B        -    │  U  │  O  │  Y  │  K  │ GUI │
└─────┴─────┴─────┼─────┼─────┼─────┐ ┌─────┼─────┼─────┴─────┴─────┴─────┘
                   │ REP │ T/N │  Sh │TAB/W│ │⌥⇥/W │←/Ct │SPC/S│→/Alt│
                   └─────┴─────┴─────┘ └─────┴─────┴─────┴─────┘
```
- Shifted punctuation: `.`→`~`, `/`→`&` (on CYR the key is я and Shift gives Я), `?`→`!`, `,`→`|`, `_`→`` ` ``, `-`→`+`, `:`↔`;` (QMK Key Overrides, `keymap.c`).
- `OSL/N` = one-shot layer → NUM; double-tap locks NUM until the `S`+`N` Escape combo. `HYP` = plain Hyper modifier (`KC_HYPR`, `Ctrl+Alt+Shift+Cmd` while held); `GUI` = plain Cmd on the right corner. `Sh` = `OSM(MOD_LSFT)` (tap one-shot shift, hold for normal held Shift; double-tap locks Shift). `T/N` = LTNAV (tap T, hold → NAV). `←/Ct`, `→/Alt` = mod-tap arrows. `SPC/S` = tap space, hold → SYM. `TAB/W` = `TAB_WIN`: tap Tab, hold → WIN, so workspaces work while the right hand is on the mouse. `⌥⇥/W` = `WIN_TAB`: tap `Alt+Tab` (Rift: last workspace), hold → WIN (a key tapped inside the hold counts as held, like the laptop's tap-hold-release). `Scrn` = `Ctrl+Alt+Cmd+4` (Vorssaint screenshot).

### Differences from stock Hands Down Gold

Stock Hands Down Gold (Neu) base layer, for comparison:
```
left:  J G M P V  /  R S N D B  /  X F L C W
right: : . / ' ?  /  , A E I H  /  _ U O Y K
```
This keymap:
```
left:  J F M P V  /  R S N D W  /  X G L C B
right: . / ? ' _  /  , A E I H  /  - U O Y K
```

- **F ↔ G swapped** between top row and bottom row (stock top has G, bottom has F; here it's the reverse).
- **B ↔ W swapped** between home row and bottom row (stock home has B, bottom has W; here it's the reverse).
- Right-hand top row drops the leading `:` and shifts everything one slot left (`. / ? ' _` instead of `: . / ' ?`); `:` moved to the home-row pinky slot (shift-`;`), and `_` gained a slot on top row. Bottom-row `_` became `-` (shifted to `+`).
- Right hand `, A E I H` (home row) is unchanged from stock.
- **Home-row mods removed.** Stock Hands Down Gold puts Ctrl/Gui/Alt/Shift on `R S N D` (left) and `A E I H` (right, mirrored) as mod-taps. This keymap keeps those eight keys as plain letters and moves modifiers to the thumb cluster and the two outer bottom corners: `OSM(MOD_LSFT)` (shift), `LTNAV` (nav), mod-tap arrows (`Ctrl`, `Alt`), a plain Hyper key on the left, and plain `GUI` on the right. Trade-off: fewer simultaneous chorded mods, but no risk of a home-row letter misfiring as a modifier on a fast roll.
- T-on-thumb (the "Neu" variant) is preserved (`LTNAV = LT(_NAV, KC_T)`).
- Thumb cluster is 4+4 here vs. Ergodox's 6+6 — Emoji/Intl-layer/Fkeys thumb keys from stock don't exist; media/system keys live on the NUM layer.

## Other layers

**CYR** is the default layer while macOS is on the RussianTajikPhonetic2 input source. It is transparent to BASE except for the `/` key, so the same keycodes reach macOS and the keylayout picks the Cyrillic letter (`'` = з, `/` = я, `]` = ь). The `S`+`D` combo switches the QMK default layer and the macOS input source (`Ctrl` down, 20 ms, `Space`, 20 ms, `Ctrl` up, as on the laptop); QMK starts in English after power-up. If the input source changes some other way, the two drift until the next `S`+`D` or a `SETLANG0`/`SETLANG1` Raw HID message from a host helper.

On CYR:
- English adaptive pairs are off.
- A letter then `REP` swaps it for the letter macOS keeps behind Left Option: `и→ӣ у→ӯ г→ғ з→ж е→ё ш→щ т→ц ь→ъ ч→ҷ я→ю`. After Shift (held or one-shot) the REP letter is a capital (`Ч REP` = `Ҷ`). A second `REP` repeats the REP letter. After a Cmd/Ctrl shortcut, or with Cmd/Ctrl held, `REP` is a plain repeat.
- `?`, and SYM's `'` `"` `]` `}` `/`, are sent with Left Option, where Phonetic 2 keeps the ASCII symbol (plain, those keycodes type з я ь). `REP` after one repeats the symbol.
- Caps Word also capitalises з (`'`), я (`/`) and ь (`F`+`M`), and leaves `-` unshifted.
- `J`+`F` gives `э`, `M`+`P` gives `ы`, `F`+`M` gives `ь`. Firmware sends Left Option only: Right Option is the dictation hotkey.

**NAV** (hold `T`): undo, previous/next tab, Vorssaint clipboard (`Clip`, `Ctrl+Alt+Cmd+V`) and redo on the left top row; word delete and one-shot mods on the left home row (tap Cmd under NAV, release T, tap a letter for ⌘-letter; hold for a normal mod); right click, back (`⌘[`), `⌥→`, forward (`⌘]`) and Enter (`B`) on the left bottom row. Right hand: scroll left/down/up/right on the top row, zoom out (`⌘-`) `← ↓ ↑ →` zoom in (`⌘=`) on the home row, Enter on `-` below. `✦` = Hyper (`Ctrl+Alt+Shift+Cmd`); Neru (`✦S` scroll, `✦Spc` hints, `✦C` recursive grid) bind it. The Neru thumbs are board-only: the laptop has hints on Right Cmd, which the board lacks.

```
left:  ·   Undo  Tab←  Tab→  Clip  Redo  |  right:  ·  Wh←  Wh↓  Wh↑  Wh→   ·
     ⌥⌫    Alt   Sft   Ctl   Gui    ·    |         ⌘-    ←    ↓    ↑    →    ⌘=
       ·   RClk  ⌘[    ⌥→    ⌘]  Enter   |      Enter    ·  ⌘Spc   ·    ·    ·
thumbs:     ·     ·     ·     ·          |     ·   ✦S  ✦Spc  ✦C
```

**WIN** (hold the `⌥⇥/W` or `TAB/W` thumb): the laptop's WIN layer, letter for letter where the board has the key.

```
left: Lock  ⌘1   ⌘2   ⌘3   ⌘4  MonMov |  right:  ·     ·     ·     ·     ·     ·
        ·   ⌥1   ⌥2   ⌥3   ⌥4  MonTog |        Shrink Mv←   Mv↓   Mv↑   Mv→  Grow
       ⌘W    ·   ✦T   ✦F   ✦A    ·    |          ✦S   ✦C    ✦B    ✦V    ✦M   ✦G
thumbs:     ✦K   ✦J   Sh   ⌥⇥         |     ·    ·     ·     ·
```
- `⌘W` closes the tab (WIN+g on the laptop); `⌘1..4` jump to tab/thread 1–4; `⌥1..4` workspaces (one-shot Shift first = move the window there); `MonTog`/`MonMov` = focus / move window to the other monitor (`Cmd+Ctrl+→`, plus Shift to move).
- `Mv` = move window (`Ctrl+Alt+Shift+arrow`); `Shrink`/`Grow` = `Ctrl+Alt+-` / `Ctrl+Alt+=`.
- Rift: `✦T` float/tile, `✦F` fullscreen, `✦A` center column, `✦K`/`✦J` previous/next window. Neru: `✦S` scroll, `✦C` recursive grid, `✦B` bisect, `✦V` vim, `✦M` pick monitor, `✦G` grid.
- `Lock` = `Cmd+Ctrl+Q` on the outer top key (the laptop uses WIN+Esc; the board has no Esc key).
- Board deviations: `✦G` sits on the outer corner (its laptop key falls in the split gap), and `⌥⇥` sits on the left Tab thumb (the laptop's key has no board twin).

**NUM** (one-shot from `OSL/N`, double-tap locked from `OSL/N`, or NUMWORD combo) — numpad-style digits (`6 4 0 2` / `8` and `3 1 5 7` / `9`), `+` on right home pinky, `.`/`SPC`/`BSPC`/`-` on thumbs. The physical `S`+`N` Escape combo closes a locked NUM layer. The right top row provides macOS consumer controls (`Mute`, `Vol-`, `Bri-`, `Bri+`, `Vol+`), and the right bottom row provides media transport. `QK_BOOT` is deliberately left off — `reflash.sh` enters bootloader over raw HID (falling back to the physical board button), so a keymap bootloader key is only accidental-trigger risk.

**SYM** (hold `SPC/S`) — full symbol layer: brackets, quotes, math operators, `!@#$%^&*()`, backtick/tilde, with `BSPC`/`SPC`/`Shift+Enter` on thumbs (`Shift+Enter` is a newline in chat apps, as on the laptop).

## Behaviors (`features.c`, `adaptive.h`)

- **`REP`** — repeat key, fired as a tap on press (so a letter rolled in after REP lands after it). Plain: repeats last key (`repeat_key_invoke`). With Ctrl held: alt-repeat (`alt_repeat_key_invoke`), Ctrl stripped and reapplied around the call. Cyrillic rules: see CYR. Rationale for no dedicated `//`/`??` keys — just repeat.
- **`LTNAV`** — tap `T`, hold → NAV layer. Within `FLOW_TAP_TERM` of another letter it is always `T`, so a slow press inside a word cannot open NAV (`SYM_SPC` does the same). If a repeat sequence is active (`get_repeat_key_count() > 0`), a tap always sends `T` instead of participating in hold-detection, so `T` after `REP` doesn't misfire as nav.
- **`LANG_SW`** — combo `S`+`D`, switches BASE/CYR and sends the macOS input-source shortcut (`Ctrl` down, 20 ms, `Space`, 20 ms, `Ctrl` up).
- **`WIN_TAB`** — tap `Alt+Tab`, hold WIN (permissive hold).
- **OLED and RGB status** — see `README.md`.
- **`NUMWORD`** — combo `SPC/S`+`Sh` (mirror thumbs), smart NUM layer: stays active over `0-9 . - + BSPC REP`, self-deactivates on any other key (T-34 style). `OSL/N` still works for one-shot/held access.
- **Adaptive substitutions (`adaptive.h`, `ADAPTIVE_TERM` 300ms, 200ms for `P`+`M` and the `H` pairs)** — two keys typed in quick succession on English BASE produce a third key instead, active only on the English base layer and not when any Ctrl/Alt/Gui mod is held:
  - `F`+`M`→`FL`, `M`+`V`→`MB`, `P`+`V`→`LV`, `P`+`M`→`PL`, `G`+`X`→`GS`, `U`+`H`→`UA`, `A`+`H`→`AU`, `E`+`H`→`EO`, `Y`+`K`→`YI`, `N`+`H`→`NL`.
  - `P`+`V` types `p`, then Backspace, `l`, `v` (as on the laptop); every other pair only replaces the second key.
  - `P`+`M` and the `H` pairs do not fire after letters where the typed pair is the likely one, and the `H` pairs not after a Backspace, so `npm`, `yeah`, `rahmat`, `muhammad` and `behind` come out right.
- **Raw HID (`raw_hid_receive`)** — `"BOOTLDR1"` enters the bootloader; `"SETLANG0"` and `"SETLANG1"` set the default layer to BASE and CYR.

## Combos (`combos.def`)

| Keys | Result | Layer |
|---|---|---|
| `M`+`P` | `Z` | BASE, CYR |
| `J`+`F` | `Q` | BASE, CYR |
| `F`+`M` | `qu` (string); `ь` on CYR | BASE, CYR |
| `E`+`I` | Enter | BASE, CYR |
| `S`+`N` | Esc | BASE, CYR, NUM |
| `N`+`D` | Tab | BASE, CYR |
| `A`+`E` | word-backspace | BASE, CYR |
| `S`+`D` | `LANG_SW` (QMK base layer + OS input-source switch) | BASE, CYR |
| `G`+`L` | copy | BASE, CYR |
| `L`+`C` | paste | BASE, CYR |
| `G`+`L`+`C` | select-all | BASE, CYR |
| `A`+`E`+`I` | `;` | BASE, CYR |
| `SPC/S`+`T/N` | Caps-word toggle | BASE, CYR |
| `SPC/S`+`Sh` | NUMWORD toggle | BASE, CYR |
| `/`+`?` | Shift+Enter | BASE, CYR |
| `)`+`(` (shifted 0/9) | Enter | SYM |

`COMBO_TERM` 30 ms; `J`+`F`, `F`+`M`, `S`+`D`, `G`+`L`+`C` and `A`+`E`+`I` get 35 ms, the two thumb chords 20 ms and `N`+`D` 14 ms (`get_combo_term`, `keymap.c`). On CYR, `M`+`P` types ы, `J`+`F` э and `F`+`M` ь.

## Timing

| Constant | Value |
|---|---|
| `COMBO_TERM` | 30 ms (14 to 35 ms for some chords, see Combos) |
| `ADAPTIVE_TERM` | 300 ms (200 ms for `P`+`M` and the `H` pairs) |
| `TAPPING_TERM` | 200 ms (QMK default) |
| `FLOW_TAP_TERM` | 100 ms (`T` and Space) |
| `ONESHOT_TIMEOUT` | 3 s |
| `QUICK_TAP_TERM` | 0 (disabled — `REP` covers repeats) |

## File map

The laptop's Kanata config (`mac/home/dot_config/kanata/kanata.kbd`) is the reference behaviour; this keymap matches it, and the differences are noted above (board-only: NUM lock, media keys, Neru thumbs on NAV, Ctrl+REP, OLED/RGB; laptop-only: the `standard` layer, Cmd tap launcher, Right Cmd hints). Hold timing is not matched: here `T` and Space open their layer at 200 ms with a 100 ms guard after another key (laptop: 190 and 210 ms, guards 135 and 150 ms), only `B` and `-` end the wait after `T`, and the Tab thumb has no guard. See `AGENTS.md` in this keyboard's root for the full file map, build/flash workflow (`reflash.sh`), and Neovim/Rift cross-references. This file (`LAYOUT.md`) is the layout reference; `keymap.yaml` is the machine-readable source for the [keymap-drawer](https://keymap-drawer.streamlit.app) visualization.
