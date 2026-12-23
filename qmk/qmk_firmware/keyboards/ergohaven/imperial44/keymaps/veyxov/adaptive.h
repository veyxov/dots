#pragma once

static uint8_t prior_saved_mods = 0;
static uint16_t prior_keycode = KC_NO, before_prior = KC_NO;
static uint32_t prior_keydown = 0;

// Pair rewrites: typing `prior` then `key` within ADAPTIVE_TERM emits `second`
// instead of `key`. If `first` is set, the already typed `prior` is
// backspaced and replaced by `first` (as on the laptop and in Hands Down).
// No rewrite after a letter in `not_after`, where the typed pair is the likely
// one: npm, yeah, rahmat, behind. These pairs also get the shorter
// ADAPTIVE_TERM_GUARDED. H is also never rewritten after a Backspace, where the
// letter before the pair is unknown.
#define L(kc) (1UL << ((kc) - KC_A))
typedef struct {
    uint16_t prior, key, first, second;
    uint32_t not_after;
} adaptive_pair_t;

static const adaptive_pair_t adaptive_pairs[] = {
    {KC_F, KC_M, KC_NO, KC_L},          // FM -> FL
    {KC_M, KC_V, KC_NO, KC_B},          // MV -> MB
    {KC_P, KC_V, KC_L, KC_V},           // PV -> LV
    {KC_P, KC_M, KC_NO, KC_L, L(KC_N) | L(KC_W)}, // PM -> PL
    {KC_G, KC_X, KC_NO, KC_S},          // GX -> GS
    {KC_U, KC_H, KC_NO, KC_A,           // UH -> UA
     L(KC_B) | L(KC_H) | L(KC_J) | L(KC_K) | L(KC_M) | L(KC_R) | L(KC_Z)},
    {KC_A, KC_H, KC_NO, KC_U,           // AH -> AU
     L(KC_B) | L(KC_D) | L(KC_E) | L(KC_G) | L(KC_H) | L(KC_J) | L(KC_K) | L(KC_M) |
         L(KC_N) | L(KC_P) | L(KC_Q) | L(KC_R) | L(KC_S) | L(KC_T) | L(KC_U) | L(KC_Y) | L(KC_Z)},
    {KC_E, KC_H, KC_NO, KC_O,           // EH -> EO
     L(KC_B) | L(KC_F) | L(KC_H) | L(KC_J) | L(KC_L) | L(KC_S) | L(KC_T) | L(KC_W) | L(KC_Z)},
    {KC_Y, KC_K, KC_NO, KC_I},          // YK -> YI
    {KC_N, KC_H, KC_NO, KC_L, L(KC_A) | L(KC_I)}, // NH -> NL
};
#undef L

// Forget the prior key when the host input source changes.
void reset_adaptive_user(void) {
    prior_keycode = before_prior = KC_NO;
}

bool process_adaptive_user(uint16_t keycode, const keyrecord_t *record) {
    if (!record->event.pressed) return true;

    const uint8_t mods = get_mods();
    const adaptive_pair_t *match = NULL;
    const uint32_t before = before_prior >= KC_A && before_prior <= KC_Z ? 1UL << (before_prior - KC_A) : 0;
    // No pairs across Ctrl/Alt/Cmd shortcuts; Shift is allowed.
    if (!(mods & MOD_MASK_CAG) && timer_elapsed32(prior_keydown) < ADAPTIVE_TERM) {
        for (uint8_t i = 0; i < ARRAY_SIZE(adaptive_pairs); i++) {
            const adaptive_pair_t *pair = &adaptive_pairs[i];
            if (pair->prior != prior_keycode || pair->key != keycode) continue;
            if (pair->not_after && (pair->not_after & before || (keycode == KC_H && before_prior == KC_BSPC) || timer_elapsed32(prior_keydown) >= ADAPTIVE_TERM_GUARDED)) break;
            match = pair;
            break;
        }
    }

    if (match) {
        if (match->first) {
            tap_code(KC_BSPC);
            set_mods(prior_saved_mods); // Shift+P V must stay "Lv"
            tap_code16(match->first);
            set_mods(mods);
        }
        tap_code(match->second);
    }

    // After a rewrite the prior key is what was emitted, as on the laptop.
    before_prior = prior_keycode;
    prior_keycode = mods & MOD_MASK_CAG ? KC_NO : match ? (match->second & QK_BASIC_MAX) : keycode;
    prior_saved_mods = mods;
    prior_keydown = timer_read32();
    return !match;
}
