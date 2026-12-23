// Host tests for features.c, adaptive.h and combos.def. Positions are arbitrary;
// only keycodes matter to the logic under test.
#include "keyboard_report_util.hpp"
#include "test_common.hpp"

extern "C" {
#include "keymap.h"
void reset_adaptive_user(void);
void raw_hid_receive(uint8_t *data, uint8_t length);
}

using testing::_;
using testing::InSequence;

class Veyxov : public TestFixture {
   protected:
    uint8_t next_col = 0, next_row = 0;

    // Same keycode on BASE and CYR, transparent on NAV/SYM, `num` on NUM.
    KeymapKey key(uint16_t kc, uint16_t num = KC_TRNS, uint16_t nav = KC_TRNS) {
        uint8_t col = next_col, row = next_row;
        if (++next_col == MATRIX_COLS) next_col = 0, next_row++;
        add_key(KeymapKey(_CYR, col, row, kc));
        add_key(KeymapKey(_NAV, col, row, nav));
        add_key(KeymapKey(_NUM, col, row, num));
        add_key(KeymapKey(_SYM, col, row, KC_TRNS));
        KeymapKey base(_BASE, col, row, kc);
        add_key(base);
        return base;
    }

    KeymapKey a = key(KC_A), h = key(KC_H), n = key(KC_N), y = key(KC_Y), k = key(KC_K);
    KeymapKey f = key(KC_F), p = key(KC_P), c = key(KC_C), s = key(KC_S, KC_4), d = key(KC_D);
    KeymapKey e = key(KC_E), i = key(KC_I), rep = key(REP), t = key(LTNAV), qu = key(QU_SOFT);
    KeymapKey numword = key(NUMWORD), one = key(KC_X, KC_1);
    KeymapKey slash = key(KC_SLSH), ques = key(S(KC_SLSH));
    KeymapKey b = key(KC_B, KC_TRNS, KC_ENT);
    KeymapKey m = key(KC_M), bspc = key(KC_BSPC);

    void SetUp() override {
        set_single_default_layer(_BASE);
        reset_adaptive_user();
        testing::NiceMock<TestDriver> driver; // idle_for needs a host driver
        idle_for(ADAPTIVE_TERM + 1);
    }
    void TearDown() override {
        set_single_default_layer(_BASE);
    }
    void cyrillic() {
        set_single_default_layer(_CYR);
    }
};

// Each pair below: tap two keys, expect two single-key reports.
#define EXPECT_TAPS(driver, k1, k2)  \
    EXPECT_REPORT(driver, (k1));     \
    EXPECT_EMPTY_REPORT(driver);     \
    EXPECT_REPORT(driver, (k2));     \
    EXPECT_EMPTY_REPORT(driver)

TEST_F(Veyxov, adaptive_ah_gives_au) {
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_A, KC_U);
    tap_keys(a, h);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, adaptive_nh_gives_nl) {
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_N, KC_L);
    tap_keys(n, h);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, adaptive_yk_gives_yi) {
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_Y, KC_I);
    tap_keys(y, k);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, double_letters_stay_doubled) {
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_D, KC_D);
    tap_keys(d, d);
    VERIFY_AND_CLEAR(driver);
}

// T held past TAPPING_TERM: a letter right after another letter, NAV after a pause.
TEST_F(Veyxov, slow_t_mid_word_is_a_letter) {
    TestDriver driver;
    InSequence seq;
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_REPORT(driver, (KC_T));
    tap_key(a);
    idle_for(60);
    t.press();
    idle_for(TAPPING_TERM + 50);
    EXPECT_FALSE(layer_state_is(_NAV));
    EXPECT_EMPTY_REPORT(driver);
    t.release();
    idle_for(1000);
    t.press();
    idle_for(TAPPING_TERM + 50);
    EXPECT_TRUE(layer_state_is(_NAV));
    t.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, adaptive_p_types_at_once) {
    TestDriver driver;
    InSequence seq;
    EXPECT_REPORT(driver, (KC_P));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(p);
    VERIFY_AND_CLEAR(driver);
    EXPECT_REPORT(driver, (KC_A));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(a);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, adaptive_keeps_h_after_likely_letters) {
    TestDriver driver;
    InSequence seq;
    EXPECT_REPORT(driver, (KC_E)); // yeah
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_TAPS(driver, KC_A, KC_H);
    tap_keys(e, a, h);
    VERIFY_AND_CLEAR(driver);
    EXPECT_REPORT(driver, (KC_C)); // because
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_TAPS(driver, KC_A, KC_U);
    tap_keys(c, a, h);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, adaptive_keeps_npm_and_pairs_after_backspace) {
    TestDriver driver;
    InSequence seq;
    EXPECT_REPORT(driver, (KC_N));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_TAPS(driver, KC_P, KC_M);
    tap_keys(n, p, m);
    VERIFY_AND_CLEAR(driver);
    EXPECT_REPORT(driver, (KC_BSPC));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_TAPS(driver, KC_A, KC_H);
    tap_keys(bspc, a, h);
    VERIFY_AND_CLEAR(driver);
    EXPECT_REPORT(driver, (KC_C));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_TAPS(driver, KC_P, KC_L);
    tap_keys(c, p, m);
    VERIFY_AND_CLEAR(driver);
    EXPECT_REPORT(driver, (KC_BSPC));
    EXPECT_EMPTY_REPORT(driver);
    EXPECT_TAPS(driver, KC_P, KC_L);
    tap_keys(bspc, p, m);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, adaptive_does_not_fire_after_term) {
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_A, KC_H);
    tap_key(a);
    idle_for(ADAPTIVE_TERM);
    tap_key(h);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, adaptive_is_off_in_cyrillic) {
    cyrillic();
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_A, KC_H);
    tap_keys(a, h);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, rep_repeats_last_key_in_latin) {
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_E, KC_E);
    tap_keys(e, rep);
    VERIFY_AND_CLEAR(driver);
}

// ч + REP: erase it and type ҷ (Left Option + c).
TEST_F(Veyxov, cyr_rep_after_c_sends_bspc_then_option_c) {
    cyrillic();
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_C, KC_BACKSPACE);
    EXPECT_REPORT(driver, (KC_LEFT_ALT));
    EXPECT_REPORT(driver, (KC_LEFT_ALT, KC_C));
    EXPECT_REPORT(driver, (KC_LEFT_ALT));
    EXPECT_EMPTY_REPORT(driver);
    tap_keys(c, rep);
    VERIFY_AND_CLEAR(driver);
}

// т (thumb LT key) + REP: ц via Left Option + w.
TEST_F(Veyxov, cyr_rep_after_thumb_t_sends_option_w) {
    cyrillic();
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_T, KC_BACKSPACE);
    EXPECT_REPORT(driver, (KC_LEFT_ALT));
    EXPECT_REPORT(driver, (KC_LEFT_ALT, KC_W));
    EXPECT_REPORT(driver, (KC_LEFT_ALT));
    EXPECT_EMPTY_REPORT(driver);
    tap_keys(t, rep);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, combo_sd_switches_to_cyrillic_and_sends_ctrl_space) {
    TestDriver driver;
    InSequence seq;
    EXPECT_REPORT(driver, (KC_LEFT_CTRL));
    EXPECT_REPORT(driver, (KC_LEFT_CTRL, KC_SPACE));
    EXPECT_REPORT(driver, (KC_LEFT_CTRL));
    EXPECT_EMPTY_REPORT(driver);
    tap_combo({s, d});
    VERIFY_AND_CLEAR(driver);
    EXPECT_EQ(get_highest_layer(default_layer_state), _CYR);
}

TEST_F(Veyxov, combo_ei_sends_enter) {
    TestDriver driver;
    InSequence seq;
    EXPECT_REPORT(driver, (KC_ENTER));
    EXPECT_EMPTY_REPORT(driver);
    tap_combo({e, i});
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, nav_enter_needs_the_full_hold) {
    TestDriver driver;
    InSequence seq;
    idle_for(1000);
    EXPECT_TAPS(driver, KC_T, KC_B);
    t.press();
    idle_for(TAPPING_TERM - 40);
    b.press();
    idle_for(60); // the hold resolves with B already down
    t.release();
    idle_for(20);
    b.release();
    idle_for(1000);
    VERIFY_AND_CLEAR(driver);

    EXPECT_REPORT(driver, (KC_ENTER));
    EXPECT_EMPTY_REPORT(driver);
    t.press();
    idle_for(TAPPING_TERM + 20);
    tap_key(b);
    t.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, combo_slash_question_sends_shift_enter) {
    TestDriver driver;
    InSequence seq;
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT));
    EXPECT_REPORT(driver, (KC_LEFT_SHIFT, KC_ENTER));
    EXPECT_EMPTY_REPORT(driver);
    tap_combo({slash, ques});
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, numword_keeps_digits_and_exits_on_letter) {
    TestDriver driver;
    InSequence seq;
    tap_key(numword);
    EXPECT_TRUE(layer_state_is(_NUM));
    EXPECT_TAPS(driver, KC_1, KC_4);
    tap_keys(one, s);
    EXPECT_TRUE(layer_state_is(_NUM));
    EXPECT_TAPS(driver, KC_A, KC_X);
    tap_keys(a, one);
    EXPECT_FALSE(layer_state_is(_NUM));
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, qu_key_types_qu_in_latin_and_soft_sign_in_cyrillic) {
    TestDriver driver;
    InSequence seq;
    EXPECT_TAPS(driver, KC_Q, KC_U);
    tap_key(qu);
    VERIFY_AND_CLEAR(driver);
    cyrillic();
    EXPECT_REPORT(driver, (KC_RIGHT_BRACKET));
    EXPECT_EMPTY_REPORT(driver);
    tap_key(qu);
    VERIFY_AND_CLEAR(driver);
}

TEST_F(Veyxov, raw_hid_setlang_switches_layer_without_typing) {
    TestDriver driver;
    EXPECT_NO_REPORT(driver);
    uint8_t msg[32] = "SETLANG1";
    raw_hid_receive(msg, sizeof msg);
    EXPECT_EQ(get_highest_layer(default_layer_state), _CYR);
    msg[7] = '0';
    raw_hid_receive(msg, sizeof msg);
    EXPECT_EQ(get_highest_layer(default_layer_state), _BASE);
    VERIFY_AND_CLEAR(driver);
}

// Key overrides never see the Cyrillic symbol keys, so Shift+? must give ! here.
TEST_F(Veyxov, cyr_shift_question_mark_gives_exclamation) {
    cyrillic();
    KeymapKey shift = key(KC_LSFT);
    KeymapKey qmark = key(S(KC_SLSH));
    TestDriver driver;
    EXPECT_CALL(driver, send_keyboard_mock(testing::_)).Times(testing::AnyNumber());
    EXPECT_REPORT(driver, (KC_LSFT, KC_1)).Times(1);
    shift.press();
    run_one_scan_loop();
    tap_key(qmark);
    shift.release();
    run_one_scan_loop();
    VERIFY_AND_CLEAR(driver);
}
