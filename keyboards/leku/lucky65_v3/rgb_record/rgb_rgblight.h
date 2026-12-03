// Modified for pengjiang/lucky65-v3 on 2026-12-03. Declare the battery status bar renderer.

#pragma once
#include QMK_KEYBOARD_H

void hs_battery_bar_render(bool active, bool charging, uint8_t battery);
