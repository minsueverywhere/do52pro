// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#include "trackpoint.h"

#include <stdbool.h>
#include <stdint.h>

#include "keyboard.h"
#include "pointing_device.h"
#include "ps2.h"
#include "timer.h"
#include "wait.h"

enum {
    TP_CMD_RESET            = 0xFF,
    TP_CMD_SET_STREAM_MODE  = 0xEA,
    TP_CMD_SET_REMOTE_MODE  = 0xF0,
    TP_CMD_ENABLE_REPORTING = 0xF4,
    TP_CMD_READ_DATA        = 0xEB,
    TP_BAT_OK               = 0xAA,
};

static bool trackpoint_active;

#ifndef DO52PRO_TP_POLL_INTERVAL_MS
#    define DO52PRO_TP_POLL_INTERVAL_MS 10
#endif

static bool trackpoint_is_local(void) {
    return is_keyboard_master() && !is_keyboard_left();
}

static uint8_t trackpoint_wait_for_bat(void) {
    uint32_t started_at = timer_read32();
    uint8_t  response;

    do {
        response = ps2_host_recv_response();
        if (response == TP_BAT_OK) {
            return response;
        }
    } while (timer_elapsed32(started_at) < 1000);

    return response;
}

void pointing_device_driver_init(void) {
    if (!trackpoint_is_local()) {
        return;
    }

    ps2_host_init();
    wait_ms(1000);

    if (ps2_host_send(TP_CMD_RESET) != PS2_ACK || trackpoint_wait_for_bat() != TP_BAT_OK) {
        return;
    }

    // Device ID follows BAT. It is consumed but otherwise left untouched.
    ps2_host_recv_response();

#ifdef DO52PRO_PS2_BUSYWAIT
    if (ps2_host_send(TP_CMD_SET_REMOTE_MODE) != PS2_ACK) {
        return;
    }
#else
    if (ps2_host_send(TP_CMD_SET_STREAM_MODE) != PS2_ACK || ps2_host_send(TP_CMD_ENABLE_REPORTING) != PS2_ACK) {
        return;
    }
#endif

    trackpoint_active = true;
}

report_mouse_t pointing_device_driver_get_report(report_mouse_t mouse_report) {
    if (!trackpoint_active || !trackpoint_is_local()) {
        return mouse_report;
    }

#ifdef DO52PRO_PS2_BUSYWAIT
    static uint32_t next_poll_at;
    uint32_t        now = timer_read32();
    if (next_poll_at && !timer_expired32(now, next_poll_at)) {
        return mouse_report;
    }
    next_poll_at = now + DO52PRO_TP_POLL_INTERVAL_MS;

    if (ps2_host_send(TP_CMD_READ_DATA) != PS2_ACK) {
        return mouse_report;
    }
#else
    if (!pbuf_has_data()) {
        return mouse_report;
    }
#endif

    ps2_host_recv_response(); // Status byte; DO52 Pro buttons use the matrix.
    uint8_t raw_x = ps2_host_recv_response();
    uint8_t raw_y = ps2_host_recv_response();

    // Pass the TrackPoint's two's-complement deltas directly to HID. The only
    // conversion is the required PS/2-up to USB-HID-down Y-axis convention.
    // The DO52 Pro mouse buttons are matrix keys configured by Vial, not
    // buttons carried by the TrackPoint's PS/2 packet.  Preserve QMK's
    // button state so a held mouse key remains held while the stick moves.
    mouse_report.x       = (int8_t)raw_x;
    mouse_report.y       = -(int8_t)raw_y;

    return mouse_report;
}
