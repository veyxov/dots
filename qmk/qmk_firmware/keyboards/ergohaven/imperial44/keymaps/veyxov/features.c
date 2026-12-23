#include QMK_KEYBOARD_H
#include <string.h>

#include "raw_hid.h"
#include "keymap.h"
#include "adaptive.h"

#define BOOTLOADER_MAGIC "BOOTLDR1"
#define LANGUAGE_MAGIC "SETLANG"
#define LANGUAGE_ARG (sizeof(LANGUAGE_MAGIC) - 1)
#define RAW_HID_REPORT_SIZE 32

static bool cyrillic(void) {
    return get_highest_layer(default_layer_state) == _CYR;
}

// CYR: letter + REP gives the Tajik/Russian letter macOS hides behind Option
// (и->ӣ у->ӯ г->ғ з->ж е->ё ш->щ т->ц ь->ъ ч->ҷ я->ю). Needs RussianTajikPhonetic2:
// з is on the ' key (its ж stays on Option+z), ҷ on Option+c, ю on Option+.
static uint16_t cyr_rep_target(uint16_t last) {
    switch (last) {
        case KC_I: return A(KC_I);
        case KC_U: return A(KC_U);
        case KC_G: return A(KC_G);
        case KC_QUOT: return A(KC_Z);
        case KC_E: return A(KC_E);
        case KC_W: return A(KC_Y);
        case KC_T:
        case LTNAV: return A(KC_W);
        case QU_SOFT: return A(KC_H);
        case KC_C: return A(KC_C);
        case KC_SLSH: return A(KC_DOT);
        default: return KC_NO;
    }
}

// CYR: Phonetic 2 types з я ь (З Я Ь) on these keycodes and keeps the ASCII
// symbol behind Left Option. ' and / are the letters з я on BASE, symbols on SYM.
static bool cyr_symbol(uint16_t keycode) {
    switch (keycode) {
        case S(KC_SLSH):
        case S(KC_QUOT):
        case KC_RBRC:
        case S(KC_RBRC):
            return true;
        case KC_QUOT:
        case KC_SLSH:
            return layer_state_is(_SYM);
        default:
            return false;
    }
}

static bool process_record_features(uint16_t keycode, keyrecord_t *record) {
    // Escape also clears a NUM layer locked by double-tapping OSL(_NUM).
    // reset_oneshot_layer() only clears one-shot bookkeeping; layer_off() is
    // still needed to drop the layer itself.
    if (keycode == KC_ESC && record->event.pressed && get_oneshot_layer() == _NUM) {
        reset_oneshot_layer();
        layer_off(_NUM);
    }

    // NUMWORD: smart num layer (T-34 style), self-exits on any key not in
    // this allowlist. Let QMK consume single and locked one-shot layers itself.
    if (get_oneshot_layer() != _NUM && keycode != NUMWORD && layer_state_is(_NUM) && record->event.pressed) {
        switch (keycode) {
            case KC_1 ... KC_0:
            case KC_DOT:
            case KC_MINS:
            case S(KC_EQL):
            case KC_BSPC:
            case REP:
                break;
            default:
                layer_off(_NUM);
        }
    }

    // Left Option only: Right Option is the dictation hotkey.
    if (cyrillic() && cyr_symbol(keycode)) {
        if (record->event.pressed) {
            uint16_t out = LALT(keycode);
            // Key overrides never see these keys, so apply the two Shift pairs here.
            if (get_mods() & MOD_MASK_SHIFT) {
                if (keycode == S(KC_SLSH)) out = S(KC_1); // ? gives !
                if (keycode == KC_SLSH) out = S(KC_7);    // SYM / gives &
            }
            tap_code16(out);
            set_last_keycode(out); // REP repeats the symbol, not the letter rule
        }
        return false;
    }

    switch (keycode) {
        case LANG_SW:
            if (record->event.pressed) {
                reset_adaptive_user();
                set_single_default_layer(cyrillic() ? _BASE : _CYR);
                // Same as the laptop (K9): Ctrl, 20 ms, Space, 20 ms, Ctrl up.
                SEND_STRING(SS_DOWN(X_LCTL) SS_DELAY(20) SS_TAP(X_SPC) SS_DELAY(20) SS_UP(X_LCTL));
            }
            return false;
        case NUMWORD:
            if (record->event.pressed) layer_invert(_NUM);
            return false;
        case QU_SOFT:
            if (record->event.pressed) {
                if (cyrillic()) {
                    tap_code(KC_RBRC);
                } else {
                    SEND_STRING("qu");
                }
            }
            return false;
        case REP:
            if (!record->event.pressed) return false;
            // After a Cmd/Ctrl shortcut (or with Cmd/Ctrl held) REP is a plain repeat in both languages.
            if (cyrillic() && !((get_mods() | get_last_mods()) & MOD_MASK_CG)) {
                const uint16_t last   = get_last_keycode();
                uint16_t       target = cyr_rep_target(last);
                if (target != KC_NO) {
                    if (get_last_mods() & MOD_MASK_SHIFT) target = S(target); // includes one-shot Shift: Ч REP = Ҷ
                    // On a fast roll the letter is still held; release it or the
                    // host ignores the Option+letter press as a repeat.
                    if (IS_BASIC_KEYCODE(last)) unregister_code(last);
                    tap_code(KC_BSPC);
                    tap_code16(target);
                    set_last_keycode(target); // a second REP repeats the REP letter
                    return false;
                }
            }
            // Tap the repeat on press so a key rolled in after REP lands after it.
            keyevent_t release = record->event;
            release.pressed    = false;
            // Ctrl+Repeat re-invokes the alt-repeat (e.g. Ctrl+C twice = exit).
            if (get_mods() & MOD_MASK_CTRL) {
                const uint8_t mods = get_mods();
                del_mods(MOD_MASK_CTRL);
                alt_repeat_key_invoke(&record->event);
                alt_repeat_key_invoke(&release);
                set_mods(mods);
            } else {
                repeat_key_invoke(&record->event);
                repeat_key_invoke(&release);
            }
            return false;
        default:
            return true;
    }
}

// Caps Word: QMK's default list, plus the Cyrillic letters on ' / and the ь key (Kanata K2).
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        case KC_QUOT:
        case KC_SLSH:
            if (!cyrillic() || cyr_symbol(keycode)) return false;
            // fall through: з я
        case KC_A ... KC_Z:
        case QU_SOFT:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        case KC_MINS:
            if (!cyrillic()) add_weak_mods(MOD_BIT(KC_LSFT)); // - stays - in Cyrillic, as on the laptop
            return true;
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
            return true;
        default:
            return false;
    }
}

// Arrow-thumb mod-taps resolve hold on next keypress (fast Alt+M rolls);
// LTNAV still waits out TAPPING_TERM since T is too common to misread as NAV.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == ALT_RGT || keycode == CTL_LFT;
}

// Kanata's require-prior-idle: mid-word, T and Space are always the letter.
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (!is_flow_tap_key(prev_keycode)) return 0;
    return keycode == LTNAV || keycode == SYM_SPC ? FLOW_TAP_TERM : 0;
}

// WIN thumb, like the laptop's tap-hold-release: a key tapped inside the hold is a WIN key.
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return keycode == WIN_TAB;
}

// Repeated taps must stay within a nonzero window for QMK to reach
// ONESHOT_TAP_TOGGLE. Keep quick-tap disabled for every other dual-role key.
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return keycode == OSL(_NUM) || keycode == OS_SFT ? TAPPING_TERM : QUICK_TAP_TERM;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint16_t nav_down = 0;
    // B or - rolled after a slow T must not send a message: NAV Enter counts only
    // when pressed after the hold term, as on the laptop. Otherwise type the letters.
    if (keycode == KC_ENT && record->event.pressed && IS_KEYEVENT(record->event) && layer_state_is(_NAV) &&
        TIMER_DIFF_16(record->event.time, nav_down) < TAPPING_TERM) {
        tap_code(KC_T);
        tap_code16(keymap_key_to_keycode(get_highest_layer(default_layer_state), record->event.key));
        return false;
    }

    switch (keycode) {
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX:
            if (record->tap.count == 0) { // let QMK resolve tap/hold first
                if (keycode == LTNAV && record->event.pressed) nav_down = record->event.time;
                return true;
            }
            if (keycode == WIN_TAB) { // tap: Alt+Tab, Rift's last workspace
                if (record->event.pressed) tap_code16(A(KC_TAB));
                return false;
            }
            // Tapping LTNAV mid-repeat sends plain T directly, bypassing repeat
            // bookkeeping, so T after REP can't disturb the sequence.
            if (keycode == LTNAV && get_repeat_key_count() > 0) {
                if (record->event.pressed) tap_code(KC_T);
                return false;
            }
            keycode = IS_QK_MOD_TAP(keycode) ? QK_MOD_TAP_GET_TAP_KEYCODE(keycode)
                                             : QK_LAYER_TAP_GET_TAP_KEYCODE(keycode);
            break;
    }

    // Adaptive pairs are base-layer-only; on other layers transparent keys
    // resolve to the same base keycodes and would misfire (e.g. F+M on NAV).
    if (get_highest_layer(layer_state | default_layer_state) == _BASE && !process_adaptive_user(keycode, record)) {
        return false;
    }

    return process_record_features(keycode, record);
}

bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    return keycode != REP;
}

void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (length != RAW_HID_REPORT_SIZE) {
        return;
    }

    if (memcmp(data, BOOTLOADER_MAGIC, sizeof(BOOTLOADER_MAGIC) - 1) == 0) {
        uint8_t response[RAW_HID_REPORT_SIZE] = {0};
        memcpy(response, "BOOTING", sizeof("BOOTING") - 1);
        raw_hid_send(response, sizeof(response));
        wait_ms(10);
        reset_keyboard();
    } else if (memcmp(data, LANGUAGE_MAGIC, LANGUAGE_ARG) == 0 &&
               (data[LANGUAGE_ARG] == '0' || data[LANGUAGE_ARG] == '1')) {
        const uint8_t layer = data[LANGUAGE_ARG] == '1' ? _CYR : _BASE;
        if (get_highest_layer(default_layer_state) != layer) {
            reset_adaptive_user();
            set_single_default_layer(layer);
        }
    }
}
