#pragma once

#include "test_common.h"
#include "keyboards/ergohaven/imperial44/keymaps/veyxov/config.h" // tests/ is mounted at qmk_firmware/tests/veyxov

// get_combo_term lives in keymap.c, which needs the board's LAYOUT macro; tests use COMBO_TERM for all combos.
#undef COMBO_TERM_PER_COMBO
