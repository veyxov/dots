#include QMK_KEYBOARD_H
#include <string.h>

#include "raw_hid.h"
#include "keymap.h"
#include "adaptive.h"

#define BOOTLOADER_MAGIC "BOOTLDR1"
#define LANGUAGE_MAGIC "SETLANG"
#define LANGUAGE_ARG (sizeof(LANGUAGE_MAGIC) - 1)
#define RAW_HID_REPORT_SIZE 32

// CYR: letter + REP gives the Tajik/Russian letter macOS hides behind Option
// (и->ӣ у->ӯ г->ғ з->ж е->ё ш->щ т->ц ь->ъ) or on digit keys (ч->ҷ я->ю).
static uint16_t cyr_rep_target(uint16_t last) {
    switch (last) {
        case KC_I: return A(KC_I);
        case KC_U: return A(KC_U);
        case KC_G: return A(KC_G);
        case KC_Z: return A(KC_Z);
        case KC_E: return A(KC_E);
        case KC_W: return A(KC_Y);
        case KC_T:
        case LTNAV: return A(KC_W);
        case QU_SOFT: return A(KC_H);
        case KC_C: return KC_2;
        case KC_SLSH: return KC_3;
        default: return KC_NO;
    }
}

static bool cyr_rep_used;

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

    switch (keycode) {
        case LANG_SW:
            if (record->event.pressed) {
                reset_adaptive_user();
                set_single_default_layer(get_highest_layer(default_layer_state) == _BASE ? _CYR : _BASE);
                tap_code16(C(KC_SPC));
            }
            return false;
        case NUMWORD:
            if (record->event.pressed) layer_invert(_NUM);
            return false;
        case QU_SOFT:
            if (record->event.pressed) {
                if (get_highest_layer(default_layer_state) == _CYR) {
                    tap_code(KC_RBRC);
                } else {
                    SEND_STRING("qu");
                }
            }
            return false;
        case REP:
            if (record->event.pressed && get_highest_layer(default_layer_state) == _CYR) {
                uint16_t target = cyr_rep_target(get_last_keycode());
                if (target != KC_NO) {
                    uint16_t last = get_last_keycode();
                    // On a fast roll the letter is still held; release it or the
                    // host ignores the Option+letter press as a repeat.
                    if (IS_BASIC_KEYCODE(last)) unregister_code(last);
                    tap_code(KC_BSPC);
                    tap_code16(target);
                    set_last_keycode(target);
                    cyr_rep_used = true;
                    return false;
                }
            }
            if (!record->event.pressed && cyr_rep_used) {
                cyr_rep_used = false;
                return false;
            }
            if (!record->event.pressed) {
                keyevent_t press_event = record->event;
                press_event.pressed = true;
                // Ctrl+Repeat re-invokes the alt-repeat (e.g. Ctrl+C twice = exit).
                if (get_mods() & MOD_MASK_CTRL) {
                    uint8_t temp_mods = get_mods();
                    del_mods(MOD_MASK_CTRL);
                    alt_repeat_key_invoke(&press_event);
                    alt_repeat_key_invoke(&record->event);
                    set_mods(temp_mods);
                } else {
                    repeat_key_invoke(&press_event);
                    repeat_key_invoke(&record->event);
                }
            }
            return false;
        default:
            return true;
    }
}

// Arrow-thumb mod-taps resolve hold on next keypress (fast Alt+M rolls);
// LTNAV still waits out TAPPING_TERM since T is too common to misread as NAV.
bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == ALT_RGT || keycode == CTL_LFT;
}

// Repeated taps must stay within a nonzero window for QMK to reach
// ONESHOT_TAP_TOGGLE. Keep quick-tap disabled for every other dual-role key.
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return keycode == OSL(_NUM) || keycode == OS_SFT ? TAPPING_TERM : QUICK_TAP_TERM;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == LANG_SW) return process_record_features(keycode, record);

    switch (keycode) {
        case QK_MOD_TAP ... QK_MOD_TAP_MAX:
        case QK_LAYER_TAP ... QK_LAYER_TAP_MAX:
            if (record->tap.count == 0) return true; // let QMK resolve tap/hold first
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

void matrix_scan_user(void) {
    matrix_adaptive_user();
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
