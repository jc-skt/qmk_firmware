// Copyright 2026 jc-skt
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* Trackball sensor: PMW3360 on SPI0 (Erebus-v4 docs/pin-map.md) */
#define SPI_DRIVER SPID0
#define SPI_SCK_PIN GP22
#define SPI_MISO_PIN GP20
#define SPI_MOSI_PIN GP23
#define PMW33XX_CS_PIN GP21
#define PMW33XX_LIFTOFF_DISTANCE 0x00 // as the Ploopy Adept (same lens gap)

/* Sensor direction. NOT yet checked on hardware: start from the Adept's setting.
 * If the cursor moves the wrong way, change these (see readme.md). */
#define POINTING_DEVICE_INVERT_Y

/* The motion wire (GP16) is optional and left unused: the sensor is polled.
 * #define POINTING_DEVICE_MOTION_PIN GP16 */

/* Trackball behaviour, same choices as the Adept ergo mod 1.0.4 */
#define EREBUS_DPI_OPTIONS { 400, 800, 1200, 1600 }
#define EREBUS_DPI_DEFAULT 2 // start at 1200
#define EREBUS_DRAGSCROLL_DIVISOR_H 12.0
#define EREBUS_DRAGSCROLL_DIVISOR_V 12.0
#define EREBUS_DRAGSCROLL_INVERT // ball toward you scrolls the page down

/* 40 LEDs on a 500 mA port through thin wires: never raise without measuring. */
#define RGB_MATRIX_KEYPRESSES
