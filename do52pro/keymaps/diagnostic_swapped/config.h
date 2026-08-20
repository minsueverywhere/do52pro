// Copyright 2025 do52pro Project
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#undef PS2_DATA_PIN
#undef PS2_CLOCK_PIN
#define PS2_DATA_PIN GP23
#define PS2_CLOCK_PIN GP22

#undef DO52PRO_TP_DATA_GPIO
#undef DO52PRO_TP_CLOCK_GPIO
#undef DO52PRO_TP_DRIVER_LABEL
#undef DO52PRO_TP_MODE_LABEL
#define DO52PRO_TP_DATA_GPIO 23
#define DO52PRO_TP_CLOCK_GPIO 22
#define DO52PRO_TP_DRIVER_LABEL "bitbang"
#define DO52PRO_TP_MODE_LABEL "remote"
