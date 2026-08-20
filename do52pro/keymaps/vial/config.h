// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#undef PS2_DATA_PIN
#undef PS2_CLOCK_PIN
#define PS2_DATA_PIN GP23
#define PS2_CLOCK_PIN GP22

#define VIAL_KEYBOARD_UID {0x21, 0x3C, 0x73, 0xEB, 0x9D, 0x2F, 0x6D, 0x62}
#define VIAL_UNLOCK_COMBO_ROWS {0, 6}
#define VIAL_UNLOCK_COMBO_COLS {0, 5}

#define DYNAMIC_KEYMAP_LAYER_COUNT 6
