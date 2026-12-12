// Copyright 2026 jc-skt
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include "quantum.h"

typedef union {
    uint32_t raw;
    struct {
        uint8_t dpi_config;
    };
} keyboard_config_t;

extern keyboard_config_t keyboard_config;

// Same numbering as the Ploopy keyboards, so VIA shows them the same way.
enum erebus_keycodes {
    DPI_CONFIG  = QK_KB_0, // step to the next trackball DPI
    DRAG_SCROLL = QK_KB_1, // while held, the ball scrolls instead of moving the cursor
};

void cycle_dpi(void);
