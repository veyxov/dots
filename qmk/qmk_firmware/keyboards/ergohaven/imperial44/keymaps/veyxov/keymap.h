#pragma once

#include "layers.h"

enum custom_keycodes {
    LANG_SW = SAFE_RANGE,
    NUMWORD,
    REP,
    QU_SOFT, // "qu" on BASE, ь on CYR
};

#define LTNAV LT(_NAV, KC_T)
#define SYM_SPC LT(_SYM, KC_SPC)
#define OS_SFT OSM(MOD_LSFT)
#define CTL_LFT MT(MOD_LCTL, KC_LEFT)
#define ALT_RGT MT(MOD_LALT, KC_RGHT)
#define SCRNSHT C(A(G(KC_4)))  // Vorssaint screenshot
#define CLIP C(A(G(KC_V)))     // Vorssaint clipboard
#define MON_TOG HYPR(KC_N) // Rift: focus the other monitor
#define MON_MOV HYPR(KC_P) // Rift: move the workspace there
#define OS_LOCK G(C(KC_Q)) // macOS Lock Screen
#define WIN_TAB LT(_WIN, KC_NO)  // tap Alt+Tab (features.c), hold WIN
#define TAB_WIN LT(_WIN, KC_TAB) // tap Tab, hold WIN (right hand on the mouse)
