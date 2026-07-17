/*
 * Copyright (c) 2024 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>

#include "build_info_status.h"

// Static: no event subscription needed. __TIME__ is a compiler builtin
// evaluated at compile time, so this changes on every rebuild -- a quick
// way to confirm a given flash actually picked up new firmware, without
// needing to wire up a git hash from the keymap repo (which lives outside
// this module's own CMake scope). Time-only (not __DATE__ too) to stay
// safely under the screen width at this font's ~8px/char.
int zmk_widget_build_info_status_init(struct zmk_widget_build_info_status *widget,
                                      lv_obj_t *parent) {
    widget->obj = lv_label_create(parent);
    lv_label_set_text(widget->obj, __TIME__);

    return 0;
}

lv_obj_t *zmk_widget_build_info_status_obj(struct zmk_widget_build_info_status *widget) {
    return widget->obj;
}
