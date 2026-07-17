/*
 * Copyright (c) 2024 The ZMK Contributors
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>

#include <zephyr/logging/log.h>
LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#include <zmk/display.h>
#include <zmk/event_manager.h>
#include <zmk/events/keycode_state_changed.h>

#include "keystroke_count_status.h"

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);
static uint32_t keystroke_count = 0;

struct keystroke_count_state {
    uint32_t count;
};

static void set_keystroke_count(lv_obj_t *label, struct keystroke_count_state state) {
    lv_label_set_text_fmt(label, "#%u", state.count);
}

static void keystroke_count_status_update_cb(struct keystroke_count_state state) {
    struct zmk_widget_keystroke_count_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) {
        set_keystroke_count(widget->obj, state);
    }
}

static struct keystroke_count_state keystroke_count_status_get_state(const zmk_event_t *eh) {
    const struct zmk_keycode_state_changed *ev = as_zmk_keycode_state_changed(eh);
    if (ev != NULL && ev->state) {
        // Count presses only, not releases. Resets on reboot -- this is a
        // per-session counter, not a persisted lifetime total.
        keystroke_count++;
    }
    return (struct keystroke_count_state){.count = keystroke_count};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_keystroke_count_status, struct keystroke_count_state,
                            keystroke_count_status_update_cb, keystroke_count_status_get_state)

ZMK_SUBSCRIPTION(widget_keystroke_count_status, zmk_keycode_state_changed);

int zmk_widget_keystroke_count_status_init(struct zmk_widget_keystroke_count_status *widget,
                                           lv_obj_t *parent) {
    widget->obj = lv_label_create(parent);
    lv_label_set_text(widget->obj, "#0");

    sys_slist_append(&widgets, &widget->node);

    widget_keystroke_count_status_init();

    return 0;
}

lv_obj_t *zmk_widget_keystroke_count_status_obj(struct zmk_widget_keystroke_count_status *widget) {
    return widget->obj;
}
