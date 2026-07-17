/*
 * Copyright (c) 2024 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>

#include "build_info_status.h"

#ifndef ZMK_CONFIG_GIT_HASH
#define ZMK_CONFIG_GIT_HASH "unknown"
#endif

// Static: no event subscription needed. ZMK_CONFIG_GIT_HASH is injected by
// CMakeLists.txt (git rev-parse --short HEAD on the keymap config repo) --
// tells you which commit is actually flashed, not just "was this rebuilt
// at some point" (which is all a timestamp could tell you).
int zmk_widget_build_info_status_init(struct zmk_widget_build_info_status *widget,
                                      lv_obj_t *parent) {
    widget->obj = lv_label_create(parent);
    lv_label_set_text(widget->obj, ZMK_CONFIG_GIT_HASH);

    return 0;
}

lv_obj_t *zmk_widget_build_info_status_obj(struct zmk_widget_build_info_status *widget) {
    return widget->obj;
}
