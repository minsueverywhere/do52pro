// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

// Intentionally empty: trackpoint.c only implements the QMK pointing-device
// driver hooks (pointing_device_driver_init / pointing_device_driver_get_report),
// whose prototypes already come from QMK's own "pointing_device.h". This
// header exists so trackpoint.c has a matching .h to #include, in case
// board-specific declarations need to be shared with other files later.
