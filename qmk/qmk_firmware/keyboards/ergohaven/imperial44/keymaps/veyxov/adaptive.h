#pragma once

static uint8_t prior_saved_mods = 0;
static uint16_t prior_keycode = KC_NO;
static uint32_t prior_keydown = 0;

// Pair rewrites: typing `prior` then `key` within ADAPTIVE_TERM emits `second`
// instead of `key`. If `first` is set, the already typed `prior` is
// backspaced and replaced by `first` (as on the laptop and in Hands Down).
typedef struct {
    uint16_t prior, key, first, second;
} adaptive_pair_t;

static const adaptive_pair_t adaptive_pairs[] = {
    {KC_F, KC_M, KC_NO, KC_L},          // FM -> FL
    {KC_F, KC_P, KC_NO, S(KC_LBRC)},    // FP -> {
    {KC_V, KC_M, KC_NO, KC_L},          // VM -> VL
    {KC_M, KC_V, KC_NO, KC_B},          // MV -> MB
    {KC_P, KC_V, KC_L, KC_V},           // PV -> LV
    {KC_P, KC_M, KC_NO, KC_L},          // PM -> PL
    {KC_L, KC_C, KC_NO, KC_P},          // LC -> LP
    {KC_L, KC_L, KC_NO, KC_M},          // LL -> LM
    {KC_G, KC_X, KC_NO, KC_S},          // GX -> GS
    {KC_G, KC_G, KC_NO, KC_F},          // GG -> GF
    {KC_U, KC_H, KC_NO, KC_A},          // UH -> UA
    {KC_A, KC_H, KC_NO, KC_U},          // AH -> AU
    {KC_D, KC_D, KC_NO, KC_C},          // DD -> DC
    {KC_E, KC_H, KC_NO, KC_O},          // EH -> EO
    {KC_Y, KC_K, KC_NO, KC_I},          // YK -> YI
    {KC_N, KC_H, KC_NO, KC_L},          // NH -> NL
};

// Forget the prior key when the host input source changes.
void reset_adaptive_user(void) {
    prior_keycode = KC_NO;
}

bool process_adaptive_user(uint16_t keycode, const keyrecord_t *record) {
    if (!record->event.pressed) return true;

    const uint8_t mods = get_mods();
    const adaptive_pair_t *match = NULL;
    // No pairs across Ctrl/Alt/Cmd shortcuts; Shift is allowed.
    if (!(mods & MOD_MASK_CAG) && timer_elapsed32(prior_keydown) < ADAPTIVE_TERM) {
        for (uint8_t i = 0; i < ARRAY_SIZE(adaptive_pairs); i++) {
            if (adaptive_pairs[i].prior == prior_keycode && adaptive_pairs[i].key == keycode) {
                match = &adaptive_pairs[i];
                break;
            }
        }
    }

    if (match) {
        if (match->first) {
            tap_code(KC_BSPC);
            set_mods(prior_saved_mods); // Shift+P V must stay "Lv"
            tap_code16(match->first);
            set_mods(mods);
        }
        // tap_code16: 16-bit codes like S(KC_LBRC) would lose Shift with tap_code.
        tap_code16(match->second);
    }

    // After a rewrite the prior key is what was emitted, as on the laptop.
    prior_keycode = mods & MOD_MASK_CAG ? KC_NO : match ? (match->second & QK_BASIC_MAX) : keycode;
    prior_saved_mods = mods;
    prior_keydown = timer_read32();
    return !match;
}
