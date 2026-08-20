# do52pro firmware

QMK/Vial firmware source for the **do52pro** split keyboard: RP2040, 6×6
matrix per side with an integrated D-pad, and a PS/2 TrackPoint on the right
(master) half.

This repo is **not** a full QMK fork — it's just the `do52pro` keyboard
folder plus the one small platform patch it needs, meant to be dropped into
a normal [vial-qmk](https://github.com/vial-kb/vial-qmk) checkout. That keeps
this repo small and lets it stay in sync with upstream Vial/QMK instead of
carrying its own stale copy of the entire firmware tree.

- Board source: [`do52pro/`](do52pro/) — see [`do52pro/README.md`](do52pro/README.md) for hardware/pin details and [`do52pro/KEYBOARD_LAYOUT.md`](do52pro/KEYBOARD_LAYOUT.md) for the key layout.
- Required patch: [`patches/`](patches/)
- Flashing / VIA / Vial usage guide (Korean): [`VIA_VIAL_KO.md`](VIA_VIAL_KO.md)

## Prerequisites

- [QMK CLI](https://docs.qmk.fm/newbs_getting_started) (`pip install qmk` or `python3 -m pip install qmk`), then `qmk setup` once to pull the ARM GCC toolchain.
- Git.

## Build

```bash
# 1. Get vial-qmk (recursive: pulls the RP2040/ChibiOS submodules do52pro needs)
git clone --recursive https://github.com/vial-kb/vial-qmk.git
cd vial-qmk

# 2. Apply the RP2040 PS/2 open-drain patch (required — the RP2040 ChibiOS
#    port has no PAL_MODE_OUTPUT_OPENDRAIN, so stock vial-qmk can't drive the
#    TrackPoint's PS/2 lines without this).
git apply /path/to/this/repo/patches/0001-rp2040-ps2-opendrain-fallback.patch

# 3. Drop the keyboard folder in
cp -r /path/to/this/repo/do52pro keyboards/do52pro

# 4. Build. `vial` is the day-to-day keymap (VIA + Vial, personalized 6-layer
#    layout already baked in). `default` is a generic single-layer fallback.
qmk compile -kb do52pro -km vial
```

The resulting UF2 lands at `vial-qmk/do52pro_vial.uf2`.

## Flash

1. Hold `BOOTSEL` on the RP2040 and plug in USB (or reset while holding it) — it shows up as a `RPI-RP2` drive.
2. Copy the `.uf2` onto that drive; it reboots on its own.
3. **Flash both halves with the same file.** This board is `MASTER_RIGHT`, so connect USB to the **right** half for normal use.
4. Full walkthrough, including VIA/Vial setup and the "left D-pad reports wrong coordinates after an update" EEPROM-reset step: [`VIA_VIAL_KO.md`](VIA_VIAL_KO.md).

## Customizing your keymap

- **Vial (recommended)**: open the [Vial app](https://get.vial.today/), connect the right half — no sideloaded JSON needed, the layout definition is baked into the `vial` firmware. Security is on, so unlocking (`Esc + Backspace`) is required to change protected settings. [`do52pro/keymaps/vial/vial_export.json`](do52pro/keymaps/vial/vial_export.json) is a snapshot of the current keymap you can re-`Import` from Vial's UI to restore it onto a freshly reflashed board without recompiling.
- **VIA**: open [usevia.app](https://usevia.app), turn on the Design tab, and load `do52pro/keymaps/vial/vial.json` as the device definition (this is an unofficial/personal board, so it isn't in VIA's official catalog).
- **Editing C source directly**: `do52pro/keymaps/vial/keymap.c`, then rebuild with the command above.

## Contributors

- **fifounet92-by-chatgpt** — original board bring-up
- **ChatGPT** — AI-assisted firmware/documentation work

## License

GPLv2-or-later, see [`LICENSE`](LICENSE). This firmware is built on top of
[QMK](https://github.com/qmk/qmk_firmware) / [Vial](https://github.com/vial-kb/vial-qmk),
themselves GPLv2-or-later.
