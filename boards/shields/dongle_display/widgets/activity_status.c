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

#ifndef LV_ATTRIBUTE_MEM_ALIGN
#define LV_ATTRIBUTE_MEM_ALIGN
#endif

#ifndef LV_ATTRIBUTE_IMG_CONTROL
#define LV_ATTRIBUTE_IMG_CONTROL
#endif

// 14x14 1-bit icons, same format/size as the existing modifier icons
// (widgets/modifiers_sym.c) -- generated and visually previewed before
// being encoded here, not hand-typed blind.
const LV_ATTRIBUTE_MEM_ALIGN LV_ATTRIBUTE_LARGE_CONST LV_ATTRIBUTE_IMG_CONTROL uint8_t activity_active_map[] = {
  0xff, 0xff, 0xff, 0xff, 	/*Color of index 0*/
  0x00, 0x00, 0x00, 0xff, 	/*Color of index 1*/

  0x00, 0x00,
  0x00, 0x00,
  0x10, 0x00,
  0x1c, 0x00,
  0x1f, 0x00,
  0x1f, 0xc0,
  0x1f, 0xf0,
  0x1f, 0xc0,
  0x1f, 0x80,
  0x1e, 0x00,
  0x1c, 0x00,
  0x10, 0x00,
  0x00, 0x00,
  0x00, 0x00,
};

const lv_img_dsc_t activity_active_icon = {
  .header.cf = LV_COLOR_FORMAT_I1,
  .header.w = 14,
  .header.h = 14,
  .data_size = 36,
  .data = activity_active_map,
};

const LV_ATTRIBUTE_MEM_ALIGN LV_ATTRIBUTE_LARGE_CONST LV_ATTRIBUTE_IMG_CONTROL uint8_t activity_idle_map[] = {
  0xff, 0xff, 0xff, 0xff, 	/*Color of index 0*/
  0x00, 0x00, 0x00, 0xff, 	/*Color of index 1*/

  0x00, 0x00,
  0x00, 0x00,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x1c, 0xe0,
  0x00, 0x00,
  0x00, 0x00,
};

const lv_img_dsc_t activity_idle_icon = {
  .header.cf = LV_COLOR_FORMAT_I1,
  .header.w = 14,
  .header.h = 14,
  .data_size = 36,
  .data = activity_idle_map,
};

const LV_ATTRIBUTE_MEM_ALIGN LV_ATTRIBUTE_LARGE_CONST LV_ATTRIBUTE_IMG_CONTROL uint8_t activity_sleep_map[] = {
  0xff, 0xff, 0xff, 0xff, 	/*Color of index 0*/
  0x00, 0x00, 0x00, 0xff, 	/*Color of index 1*/

  0x00, 0x00,
  0x00, 0x00,
  0x04, 0x00,
  0x08, 0x00,
  0x10, 0x00,
  0x30, 0x00,
  0x30, 0x00,
  0x30, 0x00,
  0x38, 0x00,
  0x1c, 0x00,
  0x0e, 0x00,
  0x07, 0x80,
  0x00, 0x00,
  0x00, 0x00,
};

const lv_img_dsc_t activity_sleep_icon = {
  .header.cf = LV_COLOR_FORMAT_I1,
  .header.w = 14,
  .header.h = 14,
  .data_size = 36,
  .data = activity_sleep_map,
};

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

struct activity_state {
    enum zmk_activity_state state;
};

// Play triangle / pause bars / crescent moon -- was "Active"/"Idle"/"Sleep"
// text, then single letters "A"/"I"/"S", both of which ate too much of a
// very tight 128px-wide screen. Icons are unambiguous at a glance and
// take a fixed 14px regardless of state.
static void set_activity_status(lv_obj_t *img, struct activity_state state) {
    switch (state.state) {
    case ZMK_ACTIVITY_ACTIVE:
        lv_img_set_src(img, &activity_active_icon);
        break;
    case ZMK_ACTIVITY_IDLE:
        lv_img_set_src(img, &activity_idle_icon);
        break;
    case ZMK_ACTIVITY_SLEEP:
        lv_img_set_src(img, &activity_sleep_icon);
        break;
    default:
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
    widget->obj = lv_img_create(parent);
    lv_img_set_src(widget->obj, &activity_active_icon);

    sys_slist_append(&widgets, &widget->node);

    widget_activity_status_init();

    return 0;
}

lv_obj_t *zmk_widget_activity_status_obj(struct zmk_widget_activity_status *widget) {
    return widget->obj;
}
