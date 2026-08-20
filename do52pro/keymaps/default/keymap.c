// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

// Generic/factory keymap for the split 6x6 matrix with integrated D-pad
// (70 keys total). Argument order below follows keyboard.json's
// "layouts.LAYOUT_5x6.layout" array (physical left-to-right, top-to-bottom
// order), not raw matrix [row][col] order.
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_5x6(
        // Left half, matrix rows 0-4 (30 keys)
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,
        KC_NUBS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,  // KC_NUBS = ISO "< >" key, bottom-left of the alpha block
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,
        KC_LCTL, KC_LGUI, KC_NO,   KC_NO,   KC_LALT, KC_SPC,
        // Right half, matrix rows 6-9 (24 keys)
        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_BSPC,
        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSLS,
        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RSFT,
        // Right half, matrix row 10 (6 keys)
        KC_SPC,  KC_RALT, KC_NO,   KC_NO,   KC_RGUI, KC_RCTL,
        // Left D-pad, matrix row 5 (physical order: col5, col1, col3, col4, col2)
        KC_HOME, KC_PGUP, KC_PGDN, KC_END,  KC_NO,
        // Right D-pad, matrix row 11 (physical order: col1, col0, col2, col3, col4)
        KC_LEFT, KC_RIGHT, KC_DOWN, KC_UP,  KC_NO
    )
};
