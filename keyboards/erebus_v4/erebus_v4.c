// Copyright 2026 jc-skt
// Copyright 2020 Christopher Courtney, aka Drashna Jael're (@drashna)
// Copyright 2020 Ploopy Corporation
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Trackball handling (DPI steps, drag scroll) taken from keyboards/ploopyco/ploopyco.c,
// as used on the Ploopy Adept, without the optical scroll-wheel code.

#include "erebus_v4.h"

keyboard_config_t keyboard_config;

static const uint16_t dpi_array[] = EREBUS_DPI_OPTIONS;
#define DPI_OPTION_SIZE ARRAY_SIZE(dpi_array)

static bool  is_drag_scroll       = false;
static float scroll_accumulated_h = 0;
static float scroll_accumulated_v = 0;

void cycle_dpi(void) {
    keyboard_config.dpi_config = (keyboard_config.dpi_config + 1) % DPI_OPTION_SIZE;
    eeconfig_update_kb(keyboard_config.raw);
    pointing_device_set_cpi(dpi_array[keyboard_config.dpi_config]);
}

report_mouse_t pointing_device_task_kb(report_mouse_t mouse_report) {
    mouse_report = pointing_device_task_user(mouse_report);
    if (is_drag_scroll) {
        scroll_accumulated_h += (float)mouse_report.x / EREBUS_DRAGSCROLL_DIVISOR_H;
        scroll_accumulated_v += (float)mouse_report.y / EREBUS_DRAGSCROLL_DIVISOR_V;

        mouse_report.h = (int8_t)scroll_accumulated_h;
#ifdef EREBUS_DRAGSCROLL_INVERT
        mouse_report.v = -(int8_t)scroll_accumulated_v;
#else
        mouse_report.v = (int8_t)scroll_accumulated_v;
#endif

        scroll_accumulated_h -= (int8_t)scroll_accumulated_h;
        scroll_accumulated_v -= (int8_t)scroll_accumulated_v;

        mouse_report.x = 0;
        mouse_report.y = 0;
    }
    return mouse_report;
}

bool process_record_kb(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_user(keycode, record)) {
        return false;
    }
    switch (keycode) {
        case DPI_CONFIG:
            if (record->event.pressed) {
                cycle_dpi();
            }
            return false;
        case DRAG_SCROLL:
            is_drag_scroll = record->event.pressed;
            if (!is_drag_scroll) {
                scroll_accumulated_h = 0;
                scroll_accumulated_v = 0;
            }
            return false;
    }
    return true;
}

void pointing_device_init_kb(void) {
    keyboard_config.raw = eeconfig_read_kb();
    if (keyboard_config.dpi_config >= DPI_OPTION_SIZE) {
        eeconfig_init_kb();
    }
    pointing_device_set_cpi(dpi_array[keyboard_config.dpi_config]);
    pointing_device_init_user();
}

void eeconfig_init_kb(void) {
    keyboard_config.raw        = 0;
    keyboard_config.dpi_config = EREBUS_DPI_DEFAULT;
    eeconfig_update_kb(keyboard_config.raw);
    eeconfig_init_user();
}
