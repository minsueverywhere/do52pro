# SPLIT_KEYBOARD est défini dans keyboard.json, pas besoin de le mettre ici
SERIAL_DRIVER = vendor

EXTRAKEY_ENABLE = yes

# Use a custom pointing-device wrapper so only the right/master half
# initializes and polls the TrackPoint over PS/2.
POINTING_DEVICE_ENABLE = yes
POINTING_DEVICE_DRIVER = custom
SRC += trackpoint.c

# PS/2 driver: bit-bang (busywait), remote mode. This is the combination that
# was actually verified against the real TrackPoint wiring (see
# TRACKPOINT_TEST_KO.md) — the RP2040 PIO ("vendor") driver was tried first
# but its timing path did not reliably talk to the TrackPoint, so busywait is
# the safe default for every keymap unless it explicitly overrides this.
PS2_DRIVER = busywait
OPT_DEFS += -DDO52PRO_PS2_BUSYWAIT

# The diagnostic firmware reports the PS/2 reset handshake over QMK Console.
CONSOLE_ENABLE = yes
