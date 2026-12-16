# Host tests for the veyxov keymap logic (features.c, adaptive.h, combos.def). Run: ./run.sh
KEYMAP_DIR := keyboards/ergohaven/imperial44/keymaps/veyxov
# test_common first so its keymap.c wins over the real one (QMK includes KEYMAP_C by name).
VPATH += tests/test_common $(KEYMAP_DIR) keyboards/gboards
SRC += $(KEYMAP_DIR)/features.c
INTROSPECTION_KEYMAP_C = test_combos.c
OPT_DEFS += -DQMK_KEYBOARD_H=\"quantum.h\"

COMBO_ENABLE = yes
REPEAT_KEY_ENABLE = yes
CAPS_WORD_ENABLE = yes
RAW_ENABLE = yes
