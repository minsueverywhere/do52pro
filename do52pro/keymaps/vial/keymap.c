// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum do52pro_custom_keycodes {
    TP_SCROLL = QK_KB_0,
};

// Firmware defaults migrated from do52pro.json.  The left D-pad arguments use
// the corrected factory matrix coordinates while preserving its visible
// LEFT/UP/DOWN/RIGHT assignments from the saved Vial layout.
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_5x6(
        KC_ESC,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,
        KC_LSFT, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,
        KC_LCTL, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,
        KC_LALT, KC_LGUI, KC_NO,   KC_NO,   MO(3),   LT(1, KC_SPC),
        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_DEL,
        KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
        KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_RSFT,
        KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_RCTL,
        LT(1, KC_ENT), LT(2, KC_RALT), KC_NO, KC_NO, KC_RGUI, KC_APP,
        KC_LEFT, KC_UP,   KC_DOWN, KC_RGHT, KC_NO,
        KC_BTN3, TP_SCROLL, KC_BTN1, KC_BTN2, KC_NO
    ),

    [1] = LAYOUT_5x6(
        KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,
        KC_TAB,  KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
        KC_LSFT, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,
        KC_LCTL, KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_QUOT,
        KC_LALT, KC_BSLS, KC_NO,   KC_NO,   KC_GRV,  KC_NO,
        KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,
        KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_BSPC,
        KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_RSFT,
        KC_QUOT, KC_LBRC, KC_RBRC, KC_EQL,  KC_MINS, KC_RCTL,
        KC_NO,   KC_GRV,  KC_NO,   KC_NO,   KC_BSLS, KC_APP,
        KC_WH_L, KC_WH_U, KC_WH_D, KC_WH_R, KC_TRNS,
        KC_HOME, KC_END,  KC_PGDN, KC_PGUP, KC_TRNS
    ),

    [2] = LAYOUT_5x6(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_VOLU,
        KC_TRNS, KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_MUTE,
        KC_TRNS, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_VOLD,
        KC_TRNS, KC_TRNS, KC_NO,   KC_NO,   KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_MRWD, KC_NUM,  KC_CAPS, KC_SCRL, KC_INS,  KC_TRNS,
        KC_MPLY, KC_LEFT, KC_UP,   KC_RGHT, KC_WH_U, KC_TRNS,
        KC_MFFD, KC_WH_L, KC_DOWN, KC_WH_R, KC_WH_D, KC_TRNS,
        KC_TRNS, KC_NO,   KC_NO,   KC_NO,   KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_HOME, KC_END,  KC_PGDN, KC_PGUP, KC_TRNS
    ),

    [3] = LAYOUT_5x6(
        KC_DEL,  KC_6,    KC_7,    KC_8,    KC_9,    KC_0,
        KC_BSPC, KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,
        KC_LSFT, KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN,
        KC_LCTL, KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH,
        KC_ENT,  KC_RALT, KC_NO,   KC_NO,   KC_NO,   KC_SPC,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_F21,  KC_F22,  KC_F23,  KC_F24,  KC_TRNS,
        KC_TRNS, KC_F17,  KC_F18,  KC_F19,  KC_F20,  KC_TRNS,
        KC_TRNS, KC_F13,  KC_F14,  KC_F15,  KC_F16,  KC_TRNS,
        KC_TRNS, KC_TRNS, KC_NO,   KC_NO,   KC_TRNS, KC_TRNS,
        KC_HOME, KC_PGUP, KC_PGDN, KC_END,  KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    [4] = LAYOUT_5x6(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_NO,   KC_NO,   KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_NO,   KC_NO,   KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),

    [5] = LAYOUT_5x6(
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_NO,   KC_NO,   KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_NO,   KC_NO,   KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS,
        KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS
    ),
};

static bool    trackpoint_scroll;
static int16_t scroll_accumulated_h;
static int16_t scroll_accumulated_v;

#define TRACKPOINT_SCROLL_DIVISOR_H 2
#define TRACKPOINT_SCROLL_DIVISOR_V 2

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == TP_SCROLL) {
        trackpoint_scroll = record->event.pressed;
        if (!trackpoint_scroll) {
            scroll_accumulated_h = 0;
            scroll_accumulated_v = 0;
        }
        return false;
    }

    return true;
}

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    if (!trackpoint_scroll) {
        return mouse_report;
    }

    scroll_accumulated_h += mouse_report.x;
    scroll_accumulated_v += mouse_report.y;

    mouse_report.h = scroll_accumulated_h / TRACKPOINT_SCROLL_DIVISOR_H;
    mouse_report.v = -scroll_accumulated_v / TRACKPOINT_SCROLL_DIVISOR_V;

    scroll_accumulated_h -= mouse_report.h * TRACKPOINT_SCROLL_DIVISOR_H;
    scroll_accumulated_v += mouse_report.v * TRACKPOINT_SCROLL_DIVISOR_V;

    mouse_report.x = 0;
    mouse_report.y = 0;
    return mouse_report;
}
