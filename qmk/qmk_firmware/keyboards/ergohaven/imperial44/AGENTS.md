# AGENTS.md

## Scope
- Repository area: `keyboards/ergohaven/imperial44`
- Active keymap: `keymaps/veyxov`
- Hardware: Ergohaven Imperial44, split 44-key board with 4 thumb keys per hand
- MCU / bootloader: RP2040 / `rp2040`

## User Setup
- Primary alpha layout is Hands Down Gold, not QWERTY.
- User switches between English and Tajik (about 95% of their Cyrillic), through the RussianTajikPhonetic2 macOS keylayout.
- The `S`+`D` combo changes the English/Cyrillic default layer and emits `Ctrl+Space`, the macOS input-source-switch shortcut.
- macOS, Aerospace window manager, zsh. Keyboard config is related to local Neovim and Aerospace configs, so check those when changing navigation, symbols, or language toggles.

## Relevant External Configs
- Neovim: `~/.config/nvim`
- Aerospace: `~/.config/aerospace/aerospace.toml`
- Dotfiles repo root: `~/dots`

## Important Keyboard Files
- `keymaps/veyxov/keymap.c`: layer definitions, key overrides (shifted punctuation), combo terms and thin QMK hook wrappers
- `keymaps/veyxov/keymap.h`: custom keycodes and key aliases (`LTNAV`, `SYM_SPC`, `OS_SFT`, `CTL_LFT`, `ALT_RGT`, ...)
- `keymaps/veyxov/features.c`: language toggle, Cyrillic Left-Option symbols and REP letters, Caps Word, NUMWORD, repeat handling, WIN thumb, tap-hold tuning, raw HID commands
- `keymaps/veyxov/display.c` / `keycat.c`: OLED status, Keycat animation, RGB layer colors, Caps Word split sync
- `keymaps/veyxov/layers.h`: layer enum
- `keymaps/veyxov/combos.def`: combos
- `keymaps/veyxov/adaptive.h`: adaptive key behavior
- `keymaps/veyxov/config.h`: timing constants and tap-hold options
- `keymaps/veyxov/rules.mk`: keymap feature flags
- `keyboard.json`: board build marker and hardware metadata
- `config.h` / `rules.mk`: board-level split / RP2040 settings

## Layout
`keymaps/veyxov/LAYOUT.md` is the layout and behavior reference; `keymaps/veyxov/README.md` covers OLEDs, RGB and building.

## Build / Flash Workflow
- Normal path from this directory:
```bash
./reflash.sh
```
- `reflash.sh` symlinks this repo copy into `~/qmk_firmware/keyboards/ergohaven/imperial44`, tries to trigger the bootloader over Raw HID via `bootloader_rawhid.py`, falls back to "press the physical BOOT/RESET button" if Raw HID is unavailable, then runs `qmk flash -kb ergohaven/imperial44 -km veyxov`, which auto-detects the mounted `RPI-RP2` volume under `/Volumes/` and copies the UF2.
- `RAW_ENABLE = yes` in the active keymap, and `raw_hid_receive()` lives in `features.c`; it recognizes the `BOOTLDR1` command and calls `reset_keyboard()`.
- Raw HID also accepts `SETLANG0`/`SETLANG1` from a macOS input-source helper. The helper is not installed right now (see `keymaps/veyxov/README.md`).
- Bootstrap requirement: the first flash after introducing Raw HID (or after Raw HID gets removed then re-added) needs a manual bootloader entry, because the currently running firmware doesn't yet expose the Raw HID interface.
- Compile only, never flashes: `./build.sh` (Docker, QMK tree in `~/.cache/qmk_firmware`, prints the size). Host tests: `keymaps/veyxov/tests/run.sh`.
- For this split keyboard, flash both halves after firmware changes — physically switch the USB-C connection to the other half and re-run `./reflash.sh`.

## Working Notes
- Send Left Option only (`A()`/`LALT()`), never `RALT`: physical Right Option is the dictation hotkey.
- The laptop's Kanata config (`~/dots/mac/home/dot_config/kanata/kanata.kbd`) is the reference behaviour; keep the two in step.
- Prefer preserving the existing ergonomic model over introducing standard-QWERTY assumptions.
- Neovim has its own mapping layer.
- When changing symbols, navigation, thumbs, or language keys, also inspect the Neovim and Aerospace bindings for conflicts.
- When changing the keymap, also update the visualization files so they stay truthful.
- Prefer direct layer key definitions over adding `process_record_user()` custom handlers when standard QMK mod-tap, mod-combo, or one-shot-mod keycodes are sufficient (e.g. Shift is stock `OSM(MOD_LSFT)`, not a custom handler).
- User has two monitors only, so monitor focus and move-window actions (`NAV` layer) should use single toggle actions rather than separate previous/next buttons.

## User Preferences
- Uses Neovim
- Uses Aerospace (macOS tiling WM)
- Uses zsh
- Primary language: C#
- Switches frequently between English and Tajik (Telegram, etc.)
- Double characters easy via REP key — don't suggest dedicated keys for `//`, `??`, etc.
- Does NOT want Vim commands hardcoded (Neovim handles its own keybindings)
- Does NOT use Rust or C++

## keymap-drawer Visualization
- YAML: `keymaps/veyxov/keymap.yaml`
- Web app: https://keymap-drawer.streamlit.app
- `ergohaven/imperial44` NOT in their QMK DB — use `ortho_layout: {split: true, rows: 3, columns: 6, thumbs: 4}`
- Key order: row-by-row, left+right interleaved per row, thumbs last
- Key spec: `{t: tap, h: hold, s: shifted, type: layer/trans/held/ghost}`
- Combo spec: `{p: [positions], k: key, l: [layers]}` — always set `l:` to avoid showing on all layers
