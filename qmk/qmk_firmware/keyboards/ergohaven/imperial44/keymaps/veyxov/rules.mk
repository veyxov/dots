SRC += features.c display.c keycat.c
VPATH += keyboards/gboards

LTO_ENABLE = yes

RAW_ENABLE = yes
OLED_ENABLE = yes
RGBLIGHT_ENABLE = yes
EXTRAKEY_ENABLE = yes
MOUSEKEY_ENABLE = yes # NAV right click and scroll
COMBO_ENABLE = yes
REPEAT_KEY_ENABLE = yes
KEY_OVERRIDE_ENABLE = yes
CAPS_WORD_ENABLE = yes
WPM_ENABLE = yes

GRAVE_ESC_ENABLE = no
SPACE_CADET_ENABLE = no
MAGIC_ENABLE = no
