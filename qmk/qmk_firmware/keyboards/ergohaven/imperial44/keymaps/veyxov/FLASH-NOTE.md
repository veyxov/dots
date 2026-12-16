# Before you flash

The keymap here compiles (`../../build.sh`) and its logic has host tests (`tests/run.sh`). It has not run on the board yet.
Flash both halves with the same build. LAYOUT.md describes what the new firmware does.

## Until the board is flashed
The firmware on the board predates the RussianTajikPhonetic2 keylayout. With that old firmware and the new input source, in Cyrillic:
- REP after ч sends the digit 2 and REP after я the digit 3, so ҷ and ю are lost.
- REP after the ' key (now з) does nothing, and REP after M+P (now ы) gives ж.
- `?` types Я, Shift+я types `&`, and SYM `'` `"` `]` `}` `/` type letters.
- The right thumb next to Ctrl/← locks the Mac (the new firmware: tap Alt+Tab, hold WIN).

Use the old input source (RussianTajikPhonetic) with the unflashed board, or flash first.
