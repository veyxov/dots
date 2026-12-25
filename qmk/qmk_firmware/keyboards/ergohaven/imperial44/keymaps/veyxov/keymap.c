#include QMK_KEYBOARD_H

#include "display.h"
#include "keymap.h"
#include "g/keymap_combo.h"

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        OSL(_NUM), KC_J,    KC_F,    KC_M,    KC_P,    KC_V,       SCRNSHT, KC_DOT,  KC_SLSH, S(KC_SLSH), KC_QUOT, S(KC_MINS),
        KC_BSPC,   KC_R,    KC_S,    KC_N,    KC_D,    KC_W,       KC_COMM, KC_A,    KC_E,    KC_I,       KC_H,    S(KC_SCLN),
        KC_HYPR,   KC_X,    KC_G,    KC_L,    KC_C,    KC_B,       KC_MINS, KC_U,    KC_O,    KC_Y,       KC_K,    KC_LGUI,
                            REP,     LTNAV,   OS_SFT,  TAB_WIN,    WIN_TAB, CTL_LFT, SYM_SPC, ALT_RGT
    ),

    // Default layer while macOS is on RussianTajikPhonetic2: same keycodes as BASE,
    // except / is its own key here so Shift+я stays Я (key_overrides below).
    // The symbol keys that type letters in Cyrillic get Left Option in features.c.
    [_CYR] = LAYOUT(
        _______, _______, _______, _______, _______, _______,     _______, _______, KC_SLSH, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
                          _______, _______, _______, _______,     _______, _______, _______, _______
    ),

    [_NAV] = LAYOUT(
        _______, G(KC_Z),    C(S(KC_TAB)), C(KC_TAB), CLIP,    G(S(KC_Z)),  _______, MS_WHLL,    MS_WHLD,      MS_WHLU,    MS_WHLR, _______,
        A(KC_BSPC), OSM(MOD_LALT), OSM(MOD_LSFT), OSM(MOD_LCTL), OSM(MOD_LGUI), XXXXXXX,        G(KC_MINS), KC_LEFT,    KC_DOWN,      KC_UP,      KC_RGHT, G(KC_EQL),
        _______, MS_BTN2,    G(KC_LBRC), A(KC_RGHT), G(KC_RBRC), KC_ENT,      KC_ENT,  XXXXXXX,    G(KC_SPC),    XXXXXXX,    XXXXXXX, XXXXXXX,
                             _______,    _______,    _______, _______,     _______, HYPR(KC_S), HYPR(KC_SPC), HYPR(KC_C)
    ),

    [_NUM] = LAYOUT(
        _______, _______, _______, _______, _______, _______,     KC_MUTE, KC_VOLD, KC_BRID, KC_BRIU, KC_VOLU, _______,
        _______, KC_6,    KC_4,    KC_0,    KC_2,    _______,     _______, KC_3,    KC_1,    KC_5,    KC_7,    S(KC_EQL),
        _______, _______, _______, _______, KC_8,    _______,     _______, KC_9,    KC_MPRV, KC_MPLY, KC_MNXT, _______,
                          _______, KC_BSPC, _______, _______,     _______, KC_DOT,  KC_SPC,  KC_MINS
    ),

    [_SYM] = LAYOUT(
        _______, KC_QUOT, S(KC_COMM), S(KC_DOT), S(KC_EQL),  _______,     KC_DOT,    S(KC_7), KC_RBRC,    KC_LBRC,    S(KC_5), _______,
        _______, S(KC_1), KC_MINS,    S(KC_QUOT), KC_EQL,     S(KC_3),     KC_0,      KC_SCLN, S(KC_0),    S(KC_9),    S(KC_4), _______,
        _______, S(KC_6), KC_SLSH,    S(KC_2),   KC_BSLS,    _______,     S(KC_GRV), S(KC_8), S(KC_RBRC), S(KC_LBRC), KC_GRV,  _______,
                          KC_BSPC,    KC_SPC,    S(KC_ENT),  _______,     _______,   _______, _______,    _______
    ),

    // Hold the WIN thumb. Mirrors the laptop's WIN layer: Cmd+1..4, workspaces (+ one-shot Shift = move),
    // close tab, monitor focus/move, move window (arrows) and resize, Rift and Neru Hyper keys, Lock on the outer key.
    [_WIN] = LAYOUT(
        OS_LOCK, G(KC_1),    G(KC_2),    G(KC_3),    G(KC_4),    MON_MOV,     XXXXXXX,       XXXXXXX,          XXXXXXX,          XXXXXXX,        XXXXXXX,          XXXXXXX,
        XXXXXXX, A(KC_1),    A(KC_2),    A(KC_3),    A(KC_4),    MON_TOG,     C(A(KC_MINS)), C(A(S(KC_LEFT))), C(A(S(KC_DOWN))), C(A(S(KC_UP))), C(A(S(KC_RGHT))), C(A(KC_EQL)),
        G(KC_W), XXXXXXX,    C(A(KC_T)), C(A(KC_F)), C(A(KC_A)), XXXXXXX,     HYPR(KC_S),    HYPR(KC_C),       HYPR(KC_B),       HYPR(KC_V),     HYPR(KC_M),       HYPR(KC_G),
                             C(A(KC_K)), C(A(KC_J)), _______,    A(KC_TAB),   _______,       XXXXXXX,          XXXXXXX,          XXXXXXX
    ),
};

// Shifted punctuation. Every layer, except that Shift+я on CYR stays Я.
static const key_override_t dot_tilde   = ko_make_basic(MOD_MASK_SHIFT, KC_DOT, S(KC_GRV));
static const key_override_t slash_amp   = ko_make_with_layers(MOD_MASK_SHIFT, KC_SLSH, S(KC_7), ~((layer_state_t)1 << _CYR));
static const key_override_t ques_exclam = ko_make_basic(MOD_MASK_SHIFT, S(KC_SLSH), S(KC_1));
static const key_override_t comma_pipe  = ko_make_basic(MOD_MASK_SHIFT, KC_COMM, S(KC_BSLS));
static const key_override_t unds_grave  = ko_make_basic(MOD_MASK_SHIFT, S(KC_MINS), KC_GRV);
static const key_override_t minus_plus  = ko_make_basic(MOD_MASK_SHIFT, KC_MINS, S(KC_EQL));
static const key_override_t colon_semi  = ko_make_basic(MOD_MASK_SHIFT, S(KC_SCLN), KC_SCLN);

const key_override_t *key_overrides[] = {
    &dot_tilde, &slash_amp, &ques_exclam, &comma_pipe, &unds_grave, &minus_plus, &colon_semi,
};
// clang-format on

// The RGB layer list and OLED layer names in display.c assume this order.
_Static_assert(_BASE == 0 && _CYR == 1 && _NAV == 2 && _NUM == 3 && _SYM == 4 && _WIN == 5, "Update display.c");

// Same windows as the laptop: longer where rolls rarely hit the pair, shorter where they often do.
// Names come from combos.def. Kanata equivalents: (2 3) (3 4) (a s d) (o p [) (w r); (, c) (v spc); (e r).
uint16_t get_combo_term(uint16_t combo_index, combo_t *combo) {
    switch (combo_index) {
        case jf_q:
        case fm_qu:
        case glc_all:
        case aei_scol:
        case sd_lang:
            return 35;
        case caps_combo:
        case numword:
            return 20;
        case nd_tab:
            return 14;
    }
    return COMBO_TERM;
}

void keyboard_post_init_user(void) {
    display_init();
}

void housekeeping_task_user(void) {
    display_sync();
}

layer_state_t layer_state_set_user(layer_state_t state) {
    display_layer_state_set(state | default_layer_state);
    return state;
}

layer_state_t default_layer_state_set_user(layer_state_t state) {
    display_layer_state_set(layer_state | state);
    return state;
}

#ifdef OLED_ENABLE
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return display_oled_init(rotation);
}

bool oled_task_user(void) {
    return display_oled_task();
}
#endif
