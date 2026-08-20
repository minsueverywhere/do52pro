// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// DPAD row. Note: this macro is not currently read by any matrix-scan code —
// the D-pad keys are just ordinary matrix positions described in
// keyboard.json (see the LAYOUT_5x6 "layout" array). It is kept as a
// human-readable pointer to which GPIO row 5 / row 11 physically is.
#define DPAD_PIN GP28

// The TrackPoint connector is on the right half, which is also the USB master.
#define MASTER_RIGHT

// The split (half-to-half) serial link uses PIO0. If you ever switch the
// PS/2 driver back to "vendor" (RP2040 PIO), keep it on PIO1 so the two
// peripherals don't fight over the same state machine block.
#define PS2_PIO_USE_PIO1

// The known-good RP2040 DO52 pin map reports movement rotated by 90 degrees.
#define POINTING_DEVICE_ROTATION_90

// Labels only (printed over QMK Console / used in comments) — keep these in
// sync with keyboard.json's "ps2" block and with rules.mk's PS2_DRIVER.
// Current shipped default: bit-bang driver, remote-poll mode, DATA=GP23,
// CLOCK=GP22. This is the pin/driver combination that was actually verified
// against the real TrackPoint wiring — see TRACKPOINT_TEST_KO.md for the
// bring-up log that confirms it (the earlier DATA=GP22/CLOCK=GP23 + PIO
// combination failed the PS/2 reset handshake).
#define DO52PRO_TP_DATA_GPIO 23
#define DO52PRO_TP_CLOCK_GPIO 22
#define DO52PRO_TP_DRIVER_LABEL "bitbang"
#define DO52PRO_TP_MODE_LABEL "remote"
