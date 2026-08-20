// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include "../default/keymap.c"

#include "print.h"

void keyboard_post_init_user(void) {
    uprintf("DO52PRO DPAD probe ready; press one key at a time.\n");
}

void matrix_scan_user(void) {
    static matrix_row_t previous[MATRIX_ROWS];

    if (!is_keyboard_master()) {
        return;
    }

    for (uint8_t row = 0; row < MATRIX_ROWS; ++row) {
        matrix_row_t current = matrix_get_row(row);
        matrix_row_t changed = current ^ previous[row];

        if (!changed) {
            continue;
        }

        for (uint8_t col = 0; col < MATRIX_COLS; ++col) {
            matrix_row_t mask = (matrix_row_t)1 << col;
            if (changed & mask) {
                uprintf("MATRIX row=%u col=%u state=%s raw=0x%02X\n", row, col, current & mask ? "DOWN" : "UP", (unsigned int)current);
            }
        }

        previous[row] = current;
    }
}
