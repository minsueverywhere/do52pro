# patches/

`0001-rp2040-ps2-opendrain-fallback.patch` — modifies
`platforms/chibios/drivers/ps2/ps2_io.c` in a `vial-qmk` (or `qmk_firmware`)
checkout.

**Why it's needed**: ChibiOS's RP2040 port has no
`PAL_MODE_OUTPUT_OPENDRAIN`. The stock PS/2 GPIO driver assumes that mode
exists to drive the open-collector PS/2 CLOCK/DATA lines, so it doesn't build
(or doesn't behave correctly) on RP2040 without this. The patch swaps in a
drive-low / release-to-input-with-pullup implementation, which is
electrically equivalent to open-drain for PS/2's purposes.

Apply it from the `vial-qmk` repo root, after cloning and before building:

```bash
git apply /path/to/this/repo/patches/0001-rp2040-ps2-opendrain-fallback.patch
```
