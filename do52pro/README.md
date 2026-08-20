# do52pro Keyboard

![do52pro](images/left_side.jpg)

A split ergonomic keyboard with an integrated D-pad and a PS/2 TrackPoint on
the right half, running on RP2040 controllers with QMK/Vial firmware.

## 📋 Table of Contents

- [Overview](#overview)
- [Hardware](#hardware)
- [TrackPoint / PS2](#trackpoint--ps2)
- [Layout](#layout)
- [Keymaps in this repo](#keymaps-in-this-repo)
- [Building](#building)
- [Flashing](#flashing)
- [Configuration](#configuration)
- [Troubleshooting](#troubleshooting)

## 🎯 Overview

- **70 keys** total (30 per side + 10 D-pad keys, including the two center clicks)
- **6×6 matrix** per side with the D-pad folded into row 5 (left) / row 11 (right)
- **RP2040** microcontroller (Raspberry Pi Pico compatible), USB-C
- **Soft serial** link between halves (`MASTER_RIGHT`: the right half is the USB master)
- **PS/2 TrackPoint** wired to the right half only
- **ISO** `< >` key support

## 🔧 Hardware

### Microcontroller
- **Processor**: RP2040 (Raspberry Pi Pico compatible)
- **Bootloader**: RP2040 UF2 bootloader (BOOTSEL)
- **USB**: USB-C connector

### Matrix
- **Type**: COL2ROW (diodes on columns)
- **Size**: 6 columns × 6 rows per side
- **Total keys**: 70 (30 per side + 10 D-pad)

### Pin Mapping

| Signal | Left | Right |
|---|---|---|
| **Rows** | GP27, GP8, GP9, GP29, GP7, GP28 (D-pad row) | GP27, GP8, GP9, GP29, GP7, GP28 (D-pad row) |
| **Cols** | GP0, GP1, GP2, GP4, GP5, GP6 | GP6, GP5, GP4, GP2, GP1, GP0 *(mirrored)* |
| **Split serial** | GP3 (soft serial, 1-wire) | GP3 |
| **PS/2 TrackPoint** | — (not wired) | DATA=GP23, CLOCK=GP22 |

## 🖱️ TrackPoint / PS2

The right half (USB master) also has a PS/2 TrackPoint. This is handled by a
custom pointing-device driver in [`trackpoint.c`](trackpoint.c) — it only
initializes/polls PS/2 on the master half, so the left half's key scan and
split-serial link are never delayed waiting on the TrackPoint.

Current shipped default (see `keyboard.json`'s `"ps2"` block, `config.h`, and
base `rules.mk`):

- Driver: `busywait` (bit-bang GPIO), **not** the RP2040 PIO ("vendor") driver
- Mode: remote-poll (`DO52PRO_PS2_BUSYWAIT` defined by default)
- Pins: `DATA = GP23`, `CLOCK = GP22`

This exact combination is the one that was verified against the real
TrackPoint wiring — see [`TRACKPOINT_TEST_KO.md`](TRACKPOINT_TEST_KO.md) for
the bring-up log. The `diagnostic_same` / `diagnostic_swapped` keymaps are
kept in this repo as a reference for how that was diagnosed (they intentionally
test the *wrong* pin pairing too, for comparison) — you generally don't need
them unless you're bringing up a new PCB and something isn't responding.

## ⌨️ Layout

See [`KEYBOARD_LAYOUT.md`](KEYBOARD_LAYOUT.md) for the physical matrix diagram
and the `default` keymap's key assignments. The day-to-day keymap actually
shipped (`vial`) has its own, personalized 6-layer layout — open
`keymaps/vial/keymap.c` or load it into the [Vial](https://get.vial.today/)
app to see/edit it live.

## 🗂️ Keymaps in this repo

| Keymap | Purpose |
|---|---|
| `default` | Generic/factory keymap, single layer, no VIA/Vial |
| `vial` | **The one to actually use.** VIA + Vial enabled, 6 layers, TrackPoint scroll-lock keycode |
| `factory_raw` | Minimal VIA-less build used to sanity-check the matrix + TrackPoint on bare hardware |
| `diagnostic_same` / `diagnostic_swapped` | PS/2 pin bring-up diagnostics (see TRACKPOINT_TEST_KO.md) |
| `dpad_probe` / `dpad_probe_left_master` / `gp28_selftest_left_master` | One-off GP28/D-pad wiring probes used during bring-up |

## 🔨 Building

See the top-level repo [README.md](../README.md) for the exact clone + patch
+ build commands (this board needs one small platform-level patch to build
on RP2040 — see [`../patches/`](../patches/)).

Short version, from a `vial-qmk` checkout with this folder dropped into
`keyboards/do52pro` and the patch applied:

```bash
qmk compile -kb do52pro -km vial
```

## 📤 Flashing

1. Hold `BOOTSEL` on the RP2040 and plug in USB (or reset while holding `BOOTSEL`) — it appears as a `RPI-RP2` mass-storage drive.
2. Copy the built `.uf2` to that drive; it reboots automatically.
3. This board is `MASTER_RIGHT`: **flash both halves with the same firmware**, then connect USB to the **right** half for normal use. See [`../README.md`](../README.md) and [`VIA_VIAL_KO.md`](../VIA_VIAL_KO.md) (Korean) for the full flashing procedure, including the "wrong left D-pad coordinates after an update" EEPROM-reset step.

## ⚙️ Configuration

- **USB IDs**: `VID=0xFEED`, `PID=0x0000` in `keyboard.json` — these are QMK's generic placeholder values. If you flash more than one personal QMK/Vial board on the same PC, change `PID` to something unique to avoid the OS/Vial confusing devices.
- **Debugging**: base `rules.mk` already has `CONSOLE_ENABLE = yes`; some keymaps (`vial`, `factory_raw`) turn it back off for the production build. Run `qmk console` to read TrackPoint init/status logs (see `TRACKPOINT_TEST_KO.md` for how to read them).

## 🐛 Troubleshooting

### Right half / whole keyboard not working
- Check the GP3 split-serial connection between halves.
- Both halves must be flashed with the same firmware (this board doesn't build separate left/right images).
- Right half must be the one connected to USB (`MASTER_RIGHT`).

### TrackPoint not moving the cursor
- See [`TRACKPOINT_TEST_KO.md`](TRACKPOINT_TEST_KO.md) — it documents the exact `qmk console` log lines that mean "PS/2 link is up but no motion packets yet" vs "PS/2 not responding at all", and the A/B/C pin-driver comparison used to find the working configuration.

### D-pad not registering
- D-pad keys are ordinary matrix positions (row 5 / row 11), not a separate GPIO read path — a bad key means a matrix/diode problem, not a "D-pad" specific one.

## 📝 License

GPLv2-or-later, see [`LICENSE`](LICENSE).

## 👤 Maintainer & Contributors

- **Maintainer**: fifounet92-by-chatgpt
- **Manufacturer**: YK
- **Contributors**: ChatGPT (AI-assisted firmware/documentation work)
