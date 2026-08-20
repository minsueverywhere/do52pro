// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include "../default/keymap.c"

#include "gpio.h"
#include "print.h"
#include "timer.h"
#include "wait.h"

static void print_gp28_selftest(void) {
    setPinInputHigh(GP28);
    wait_us(100);
    bool pullup = readPin(GP28);

    setPinInputLow(GP28);
    wait_us(100);
    bool pulldown = readPin(GP28);

    // Restore the normal COL2ROW matrix row state.
    setPinInputHigh(GP28);

    uprintf("GP28 SELFTEST pullup=%u pulldown=%u result=%s\n",
            pullup, pulldown, pullup && !pulldown ? "PASS" : "FAIL");
}

void keyboard_post_init_user(void) {
    uprintf("DO52PRO left-master GP28 self-test ready.\n");
    print_gp28_selftest();
}

void housekeeping_task_user(void) {
    static uint32_t last_test;

    if (timer_elapsed32(last_test) >= 2000) {
        last_test = timer_read32();
        print_gp28_selftest();
    }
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
                uprintf("MATRIX row=%u col=%u state=%s raw=0x%02X\n",
                        row, col, current & mask ? "DOWN" : "UP", (unsigned int)current);
            }
        }

        previous[row] = current;
    }
}
