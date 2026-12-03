// Copyright 2024 SDK (@sdk66)
// SPDX-License-Identifier: GPL-2.0-or-later
// Modified for pengjiang/lucky65-v3 on 2026-12-03. Replace decorative lighting with a fixed battery status bar.

#include "rgb_rgblight.h"

void hs_battery_bar_render(bool active, bool charging, uint8_t battery) {
    const uint8_t charge_level = RGBLIGHT_LIMIT_VAL * 10 / 100;
    const uint8_t discharge_level = RGBLIGHT_LIMIT_VAL * 20 / 100;
    RGB color = {0, 0, 0};

    if (active) {
        if (charging) {
            color = (RGB){0, charge_level, 0};
        } else if (battery < 30) {
            color = (RGB){discharge_level, 0, 0};
        } else {
            color = (RGB){discharge_level * 9 / 10, discharge_level, discharge_level};
        }
    }

    for (uint8_t i = 0; i < RGBLED_NUM; ++i) {
        rgb_matrix_set_color(i, color.r, color.g, color.b);
    }
}
