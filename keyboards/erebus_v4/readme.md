# Erebus v4

A 40-key keyboard in two halves joined to a centre part that carries the controller,
a 44 mm trackball (PMW3360), a scroll ring (rotary encoder) and four buttons.
One controller, one 4 x 11 matrix: QMK sees a single keyboard, not a split.

* Keyboard Maintainer: [jc-skt](https://github.com/jc-skt)
* Hardware Supported: Erebus v4 boards with a splitkb.com Liatris (RP2040)
* Hardware Availability: private build

Make example for this keyboard (after setting up your build environment):

    make erebus_v4:default

Flashing example for this keyboard:

    make erebus_v4:default:flash

See the [build environment setup](https://docs.qmk.fm/#/getting_started_build_tools) and the [make instructions](https://docs.qmk.fm/#/getting_started_make_guide) for more information. Brand new to QMK? Start with our [Complete Newbs Guide](https://docs.qmk.fm/#/newbs).

## Bootloader

Enter the bootloader in 3 ways:

* **Bootmagic reset**: hold the left Q key (matrix 0,0) while plugging in
* **Keycode in layout**: `QK_BOOT`, on the SYS layer at the right rear pinky key
* **Physical button**: hold the Liatris boot button while plugging in (case open)

## Pins

| Function | Pins |
|---|---|
| Columns 0-10 | GP0 GP1 GP2 GP3 GP4 GP29 GP28 GP27 GP26 GP9 GP8 |
| Rows 0-3 | GP12 GP13 GP14 GP15 |
| LED data (40 x SK6812 MINI-E) | GP5 |
| Ring encoder A / B | GP6 / GP7 |
| Sensor SCK / MISO / MOSI / CS | GP22 / GP20 / GP23 / GP21 |

## Things to set on the first power-up

* **Cursor direction** (`config.h`): the sensor direction is not yet checked on hardware.
  Left/right swapped: add `POINTING_DEVICE_INVERT_X`. Up/down swapped: remove
  `POINTING_DEVICE_INVERT_Y`. Axes exchanged: add `POINTING_DEVICE_ROTATION_90`.
* **Ring direction**: swap the two keycodes in `encoder_map` (keymap.c) or in VIA.
* **LED brightness** is capped at 40 of 255 (`rgb_matrix.max_brightness`). Measure the
  current before raising it.
