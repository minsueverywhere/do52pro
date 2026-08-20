# do52pro physical layout (`default` keymap)

This documents the `default` keymap — a generic, single-layer reference
layout. The keyboard actually ships with the `vial` keymap's own personalized
6-layer layout (see [`README.md`](README.md#keymaps-in-this-repo)); use this
file mainly to understand the physical matrix.

## Overview

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                         LEFT HALF          │        RIGHT HALF               │
├──────────────────────────────────────────┼──────────────────────────────────┤
│                                           │                                  │
│  ESC   1    2    3    4    5  │  6    7    8    9    0    BSPC            │
│  TAB   Q    W    E    R    T  │  Y    U    I    O    P    \               │
│  < >   A    S    D    F    G  │  H    J    K    L    ;    '               │
│  SHIFT Z    X    C    V    B  │  N    M    ,    .    /    SHIFT           │
│  CTRL  WIN  ---  ---  ALT  SPC│  SPC  ALT  ---  ---  WIN  CTRL            │
│                                           │                                  │
│  ┌─────────────────────────────┐  │  ┌─────────────────────────────┐      │
│  │ HOME  PGUP  PGDN  END  CLICK│  │  │ LEFT  RIGHT  DOWN  UP  CLICK│      │
│  └─────────────────────────────┘  │  └─────────────────────────────┘      │
│         LEFT D-PAD                 │         RIGHT D-PAD                    │
└─────────────────────────────────────────────────────────────────────────────┘
```

**Note**: `CONSOLE_ENABLE` is `yes` by default at the keyboard level (base
`rules.mk`) so `qmk console` shows TrackPoint/PS2 logs out of the box; some
keymaps (`vial`, `factory_raw`) turn it back off for their production build.

## Matrix, row by row

### Row 0 (top row)
```
┌──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┐
│ ESC  │  1   │  2   │  3   │  4   │  5   │  6   │  7   │  8   │  9   │  0   │ BSPC │
│ [0,0]│[0,1] │[0,2] │[0,3] │[0,4] │[0,5] │[6,0] │[6,1] │[6,2] │[6,3] │[6,4] │[6,5] │
└──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┘
```

### Row 1
```
┌──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┐
│ TAB  │  Q   │  W   │  E   │  R   │  T   │  Y   │  U   │  I   │  O   │  P   │  \   │
│ [1,0]│[1,1] │[1,2] │[1,3] │[1,4] │[1,5] │[7,0] │[7,1] │[7,2] │[7,3] │[7,4] │[7,5] │
└──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┘
```

### Row 2
```
┌──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┐
│  < > │  A   │  S   │  D   │  F   │  G   │  H   │  J   │  K   │  L   │  ;   │  '   │
│ [2,0]│[2,1] │[2,2] │[2,3] │[2,4] │[2,5] │[8,0] │[8,1] │[8,2] │[8,3] │[8,4] │[8,5] │
└──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┘
```
**Note**: `< >` is `KC_NUBS` (the ISO European key for `<`/`>`), replacing a
left CTRL slot.

### Row 3
```
┌──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┐
│SHIFT │  Z   │  X   │  C   │  V   │  B   │  N   │  M   │  ,   │  .   │  /   │SHIFT │
│ [3,0]│[3,1] │[3,2] │[3,3] │[3,4] │[3,5] │[9,0] │[9,1] │[9,2] │[9,3] │[9,4] │[9,5] │
└──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┘
```

### Row 4 (bottom row)
```
┌──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┬──────┐
│ CTRL │ WIN  │ ---  │ ---  │ ALT  │ SPC  │ SPC  │ ALT  │ ---  │ ---  │ WIN  │ CTRL │
│ [4,0]│[4,1] │[4,2] │[4,3] │[4,4] │[4,5] │[10,0]│[10,1]│[10,2]│[10,3]│[10,4]│[10,5]│
└──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┴──────┘
```

### Left D-pad (row 5)
```
┌──────┬──────┬──────┬──────┬──────┐
│ HOME │ PGUP │ PGDN │ END  │ CLICK│
│ [5,5]│ [5,1]│ [5,3]│ [5,4]│ [5,2]│
└──────┴──────┴──────┴──────┴──────┘
```

### Right D-pad (row 11)
```
┌──────┬──────┬──────┬──────┬──────┐
│ LEFT │RIGHT │ DOWN │  UP  │ CLICK│
│[11,1]│[11,0]│[11,2]│[11,3]│[11,4]│
└──────┴──────┴──────┴──────┴──────┘
```

70 keys total: 30 + 30 (main matrix) + 5 + 5 (D-pads, including the two CLICK
positions — `KC_NO` in the `default` keymap, remapped to TrackPoint/mouse
buttons in `vial`).

## Legend

- `[row,col]`: matrix position
- `---`: unassigned (`KC_NO`)
- `< >`: ISO key (`KC_NUBS`) for `<`/`>`

## Pin mapping

### Left half
- **Rows**: GP27, GP8, GP9, GP29, GP7, GP28 (D-pad row)
- **Cols**: GP0, GP1, GP2, GP4, GP5, GP6

### Right half
- **Rows**: GP27, GP8, GP9, GP29, GP7, GP28 (D-pad row)
- **Cols**: GP6, GP5, GP4, GP2, GP1, GP0 (mirrored)
- **PS/2 TrackPoint**: DATA=GP23, CLOCK=GP22 (right half only, see [`README.md`](README.md#trackpoint--ps2))

### Split communication
- **Serial pin**: GP3
