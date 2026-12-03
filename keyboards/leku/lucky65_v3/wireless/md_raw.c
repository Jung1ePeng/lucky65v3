// Copyright 2024 QMK
// SPDX-License-Identifier: GPL-2.0-or-later
// Modified for pengjiang/lucky65-v3 on 2026-12-03. Forward Raw HID through the linker wrapper on both QMK bases.

#if RAW_ENABLE

#    include "quantum.h"
#    include "wireless.h"
#    include "raw_hid.h"
#    include "usb_endpoints.h"

void __real_raw_hid_send(uint8_t *data, uint8_t length);

void __wrap_raw_hid_send(uint8_t *data, uint8_t length) {

    if (length != RAW_EPSIZE) {
        return;
    }

    if (get_transport() == TRANSPORT_USB) {
        __real_raw_hid_send(data, length);
    } else {
        md_send_raw(data, length);
    }
}

void md_receive_raw_cb(uint8_t *data, uint8_t length) {

    raw_hid_receive(data, length);
}

#endif
