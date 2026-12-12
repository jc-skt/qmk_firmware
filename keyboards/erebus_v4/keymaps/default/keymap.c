// Copyright 2026 jc-skt
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Erebus v4 default keymap (VIA enabled). Carried over from the Orcus ZMK keymap
// (jc-skt/zmk-config-orcus, master), Windows only.
#include QMK_KEYBOARD_H

enum layers { BASE, NUM, SYM, SYS, MOUSE };

enum tap_dances {
    TD_CTL, // tap or hold: Ctrl, double tap or double-tap-hold: Win
    TD_RP,  // hold: Shift, tap: Enter, double tap: Del
};

#define SFT_TAB LSFT_T(KC_TAB)
#define SPC_NUM LT(NUM, KC_SPC)
#define BSP_SYM LT(SYM, KC_BSPC)
#define CTL_GUI TD(TD_CTL)
#define SFT_ENT TD(TD_RP)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* BASE
     *          Q     W     E     R     T         Y     U     I     O     P
     *   Esc    A     S     D     F     G         H     J     K     L     ;    spare
     *  Sft/Tab Z     X     C     V     B         N     M     ,     .     /   Sft/Ent/Del
     *                    Alt  Ctl/Win Spc/NUM  Bsp/SYM Win  SYS
     *  trackball buttons: left, right, middle, drag scroll (hold)
     */
    [BASE] = LAYOUT(
                 KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_ESC,  KC_A,    KC_S,    KC_D,    KC_F,    KC_G,        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_NO,
        SFT_TAB, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,        KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, SFT_ENT,
                                   KC_LALT, CTL_GUI, SPC_NUM,     BSP_SYM, KC_RGUI, TG(SYS),
        MS_BTN1, MS_BTN2, MS_BTN3, DRAG_SCROLL
    ),
    [NUM] = LAYOUT(
                 _______, KC_7,    KC_8,    KC_9,    KC_ASTR,     _______, _______, KC_UP,   _______, _______,
        _______, KC_0,    KC_4,    KC_5,    KC_6,    KC_MINS,     _______, KC_LEFT, KC_DOWN, KC_RGHT, _______, _______,
        _______, _______, KC_1,    KC_2,    KC_3,    KC_PLUS,     _______, _______, _______, _______, _______, _______,
                                   _______, KC_PDOT, _______,     KC_DEL,  _______, _______,
        _______, _______, _______, _______
    ),
    [SYM] = LAYOUT(
                 _______, KC_EXLM, KC_AT,   KC_HASH, _______,     _______, KC_LPRN, KC_RPRN, _______, _______,
        _______, _______, KC_DLR,  KC_PERC, KC_CIRC, _______,     _______, KC_QUOT, KC_DQUO, _______, _______, _______,
        _______, _______, KC_AMPR, KC_ASTR, KC_LBRC, KC_RBRC,     _______, KC_LCBR, KC_RCBR, _______, _______, _______,
                                   _______, _______, _______,     _______, _______, _______,
        _______, _______, _______, _______
    ),
    /* SYS (toggled by the right outer thumb key)
     *  Q = switch to the MOUSE layer, T = next trackball DPI, right hand = lighting,
     *  right rear pinky (the spare key) = bootloader, for flashing with the case closed.
     */
    [SYS] = LAYOUT(
                 TO(MOUSE), _______, KC_BRID, KC_BRIU, DPI_CONFIG,  _______, RM_TOGG, RM_NEXT, RM_HUEU, RM_VALU,
        _______, _______, _______, KC_VOLD, KC_VOLU, KC_MUTE,     _______, _______, RM_PREV, RM_HUED, RM_VALD, QK_BOOT,
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
                                   _______, _______, _______,     _______, _______, TG(SYS),
        _______, _______, _______, _______
    ),
    /* MOUSE (entered from SYS Q, left with the right outer thumb key)
     *  J K L = left, middle, right click
     */
    [MOUSE] = LAYOUT(
                 _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______,     _______, MS_BTN1, MS_BTN3, MS_BTN2, _______, _______,
        _______, _______, _______, _______, _______, _______,     _______, _______, _______, _______, _______, _______,
                                   _______, _______, _______,     _______, _______, TO(BASE),
        _______, _______, _______, _______
    ),
};

// Ring encoder round the ball: scroll, and volume while SYS is on.
// If the ring scrolls the wrong way, swap the two keycodes (or do it in VIA).
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [BASE]  = {ENCODER_CCW_CW(MS_WHLU, MS_WHLD)},
    [NUM]   = {ENCODER_CCW_CW(_______, _______)},
    [SYM]   = {ENCODER_CCW_CW(_______, _______)},
    [SYS]   = {ENCODER_CCW_CW(KC_VOLD, KC_VOLU)},
    [MOUSE] = {ENCODER_CCW_CW(_______, _______)},
};
// clang-format on

/* ---- tap dances ---------------------------------------------------------- */

static bool td_rp_shift = false;

static void td_rp_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        if (state->pressed) {
            td_rp_shift = true;
            register_code(KC_RSFT);
        } else {
            tap_code(KC_ENT);
        }
    } else {
        tap_code(KC_DEL);
    }
}

static void td_rp_reset(tap_dance_state_t *state, void *user_data) {
    if (td_rp_shift) {
        unregister_code(KC_RSFT);
        td_rp_shift = false;
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_CTL] = ACTION_TAP_DANCE_DOUBLE(KC_LCTL, KC_LGUI),
    [TD_RP]  = ACTION_TAP_DANCE_FN_ADVANCED(NULL, td_rp_finished, td_rp_reset),
};

/* ---- hold-tap flavours, as on the Orcus ---------------------------------- */

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    return keycode == SPC_NUM ? 180 : TAPPING_TERM;
}

bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return keycode == SPC_NUM;
}

bool get_hold_on_other_key_press(uint16_t keycode, keyrecord_t *record) {
    return keycode == SFT_TAB;
}

/* ---- layer colours ------------------------------------------------------- */
// While NUM, SYM, SYS or MOUSE is the top layer, every key that layer defines
// lights in the layer's colour, at the brightness currently set.

static const uint8_t layer_hue[] = {[NUM] = 170 /* blue */, [SYM] = 85 /* green */, [SYS] = 0 /* red */, [MOUSE] = 213 /* magenta */};

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t layer = get_highest_layer(layer_state);
    if (layer == BASE || layer >= ARRAY_SIZE(layer_hue)) {
        return true;
    }
    uint8_t val = rgb_matrix_get_val();
    if (val < 16) {
        val = 16;
    }
    rgb_t rgb = hsv_to_rgb((hsv_t){layer_hue[layer], 255, val});
    for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
        for (uint8_t col = 0; col < MATRIX_COLS; col++) {
            uint8_t index = g_led_config.matrix_co[row][col];
            if (index >= led_min && index < led_max && index != NO_LED && keymap_key_to_keycode(layer, (keypos_t){col, row}) > KC_TRNS) {
                rgb_matrix_set_color(index, rgb.r, rgb.g, rgb.b);
            }
        }
    }
    return true;
}
