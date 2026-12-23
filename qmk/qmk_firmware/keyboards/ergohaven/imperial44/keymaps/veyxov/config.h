#pragma once

#define COMBO_TERM 30
#define COMBO_TERM_PER_COMBO // get_combo_term in keymap.c

#define ADAPTIVE_TERM 300
#define ADAPTIVE_TERM_GUARDED 200 // pairs that real words contain: AH, EH, UH, NH, PM

#define ONESHOT_TAP_TOGGLE 2
#define ONESHOT_TIMEOUT 3000 // a forgotten Shift must not hit a later click

#define FLOW_TAP_TERM 100 // T/Space right after another key is a tap, see get_flow_tap_term in features.c

#define QUICK_TAP_TERM 0 // REP covers repeats, no need for quick-tap
#define QUICK_TAP_TERM_PER_KEY

// per-key so LTNAV (T) isn't swept up — see get_hold_on_other_key_press in features.c
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
#define PERMISSIVE_HOLD_PER_KEY // WIN thumb only, see get_permissive_hold in features.c
