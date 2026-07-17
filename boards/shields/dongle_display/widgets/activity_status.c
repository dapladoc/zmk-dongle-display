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
#include <zmk/events/activity_state_changed.h>
#include <zmk/activity.h>

#include "activity_status.h"

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

struct activity_state {
    enum zmk_activity_state state;
};

// Single-letter, not "Active"/"Idle"/"Sleep" -- the full words ate too much
// of a very tight 128px-wide screen.
static void set_activity_status(lv_obj_t *label, struct activity_state state) {
    switch (state.state) {
    case ZMK_ACTIVITY_ACTIVE:
        lv_label_set_text(label, "A");
        break;
    case ZMK_ACTIVITY_IDLE:
        lv_label_set_text(label, "I");
        break;
    case ZMK_ACTIVITY_SLEEP:
        lv_label_set_text(label, "S");
        break;
    default:
        lv_label_set_text(label, "?");
        break;
    }
}

static void activity_status_update_cb(struct activity_state state) {
    struct zmk_widget_activity_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_activity_status(widget->obj, state); }
}

static struct activity_state activity_status_get_state(const zmk_event_t *eh) {
    const struct zmk_activity_state_changed *ev = as_zmk_activity_state_changed(eh);
    return (struct activity_state){.state = ev ? ev->state : zmk_activity_get_state()};
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_activity_status, struct activity_state,
                            activity_status_update_cb, activity_status_get_state)

ZMK_SUBSCRIPTION(widget_activity_status, zmk_activity_state_changed);

int zmk_widget_activity_status_init(struct zmk_widget_activity_status *widget, lv_obj_t *parent) {
    widget->obj = lv_label_create(parent);
    lv_label_set_text(widget->obj, "A");

    sys_slist_append(&widgets, &widget->node);

    widget_activity_status_init();

    return 0;
}

lv_obj_t *zmk_widget_activity_status_obj(struct zmk_widget_activity_status *widget) {
    return widget->obj;
}
