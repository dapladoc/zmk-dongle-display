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
#include <dt-bindings/zmk/hid_usage.h>
#include <dt-bindings/zmk/hid_usage_pages.h>
#include <dt-bindings/zmk/modifiers.h>

#include "last_key_status.h"

static sys_slist_t widgets = SYS_SLIST_STATIC_INIT(&widgets);

struct last_key_state {
    uint16_t usage_page;
    uint32_t keycode;
    uint8_t modifiers;
};

// Maps the HID keyboard/keypad usage IDs actually reachable from this
// keymap (letters, digits, symbols, Enter/Esc/Tab/Backspace/Space, arrows,
// Home/End/PgUp/PgDn, F1-F20, and the modifier keys themselves, since home
// row mods raise their own keycode events) to a short display string.
// Anything outside this set falls back to a raw hex readout.
static const char *keycode_to_text(uint32_t keycode) {
    switch (keycode) {
    case HID_USAGE_KEY_KEYBOARD_A: return "A";
    case HID_USAGE_KEY_KEYBOARD_B: return "B";
    case HID_USAGE_KEY_KEYBOARD_C: return "C";
    case HID_USAGE_KEY_KEYBOARD_D: return "D";
    case HID_USAGE_KEY_KEYBOARD_E: return "E";
    case HID_USAGE_KEY_KEYBOARD_F: return "F";
    case HID_USAGE_KEY_KEYBOARD_G: return "G";
    case HID_USAGE_KEY_KEYBOARD_H: return "H";
    case HID_USAGE_KEY_KEYBOARD_I: return "I";
    case HID_USAGE_KEY_KEYBOARD_J: return "J";
    case HID_USAGE_KEY_KEYBOARD_K: return "K";
    case HID_USAGE_KEY_KEYBOARD_L: return "L";
    case HID_USAGE_KEY_KEYBOARD_M: return "M";
    case HID_USAGE_KEY_KEYBOARD_N: return "N";
    case HID_USAGE_KEY_KEYBOARD_O: return "O";
    case HID_USAGE_KEY_KEYBOARD_P: return "P";
    case HID_USAGE_KEY_KEYBOARD_Q: return "Q";
    case HID_USAGE_KEY_KEYBOARD_R: return "R";
    case HID_USAGE_KEY_KEYBOARD_S: return "S";
    case HID_USAGE_KEY_KEYBOARD_T: return "T";
    case HID_USAGE_KEY_KEYBOARD_U: return "U";
    case HID_USAGE_KEY_KEYBOARD_V: return "V";
    case HID_USAGE_KEY_KEYBOARD_W: return "W";
    case HID_USAGE_KEY_KEYBOARD_X: return "X";
    case HID_USAGE_KEY_KEYBOARD_Y: return "Y";
    case HID_USAGE_KEY_KEYBOARD_Z: return "Z";
    case HID_USAGE_KEY_KEYBOARD_1_AND_EXCLAMATION: return "1";
    case HID_USAGE_KEY_KEYBOARD_2_AND_AT: return "2";
    case HID_USAGE_KEY_KEYBOARD_3_AND_HASH: return "3";
    case HID_USAGE_KEY_KEYBOARD_4_AND_DOLLAR: return "4";
    case HID_USAGE_KEY_KEYBOARD_5_AND_PERCENT: return "5";
    case HID_USAGE_KEY_KEYBOARD_6_AND_CARET: return "6";
    case HID_USAGE_KEY_KEYBOARD_7_AND_AMPERSAND: return "7";
    case HID_USAGE_KEY_KEYBOARD_8_AND_ASTERISK: return "8";
    case HID_USAGE_KEY_KEYBOARD_9_AND_LEFT_PARENTHESIS: return "9";
    case HID_USAGE_KEY_KEYBOARD_0_AND_RIGHT_PARENTHESIS: return "0";
    case HID_USAGE_KEY_KEYBOARD_RETURN_ENTER: return "Enter";
    case HID_USAGE_KEY_KEYBOARD_ESCAPE: return "Esc";
    case HID_USAGE_KEY_KEYBOARD_DELETE_BACKSPACE: return "Bksp";
    case HID_USAGE_KEY_KEYBOARD_DELETE_FORWARD: return "Del";
    case HID_USAGE_KEY_KEYBOARD_TAB: return "Tab";
    case HID_USAGE_KEY_KEYBOARD_SPACEBAR: return "Space";
    case HID_USAGE_KEY_KEYBOARD_MINUS_AND_UNDERSCORE: return "-";
    case HID_USAGE_KEY_KEYBOARD_EQUAL_AND_PLUS: return "=";
    case HID_USAGE_KEY_KEYBOARD_LEFT_BRACKET_AND_LEFT_BRACE: return "[";
    case HID_USAGE_KEY_KEYBOARD_RIGHT_BRACKET_AND_RIGHT_BRACE: return "]";
    case HID_USAGE_KEY_KEYBOARD_BACKSLASH_AND_PIPE: return "\\";
    case HID_USAGE_KEY_KEYBOARD_SEMICOLON_AND_COLON: return ";";
    case HID_USAGE_KEY_KEYBOARD_APOSTROPHE_AND_QUOTE: return "'";
    case HID_USAGE_KEY_KEYBOARD_GRAVE_ACCENT_AND_TILDE: return "`";
    case HID_USAGE_KEY_KEYBOARD_COMMA_AND_LESS_THAN: return ",";
    case HID_USAGE_KEY_KEYBOARD_PERIOD_AND_GREATER_THAN: return ".";
    case HID_USAGE_KEY_KEYBOARD_SLASH_AND_QUESTION_MARK: return "/";
    case HID_USAGE_KEY_KEYBOARD_F1: return "F1";
    case HID_USAGE_KEY_KEYBOARD_F2: return "F2";
    case HID_USAGE_KEY_KEYBOARD_F3: return "F3";
    case HID_USAGE_KEY_KEYBOARD_F4: return "F4";
    case HID_USAGE_KEY_KEYBOARD_F5: return "F5";
    case HID_USAGE_KEY_KEYBOARD_F6: return "F6";
    case HID_USAGE_KEY_KEYBOARD_F7: return "F7";
    case HID_USAGE_KEY_KEYBOARD_F8: return "F8";
    case HID_USAGE_KEY_KEYBOARD_F9: return "F9";
    case HID_USAGE_KEY_KEYBOARD_F10: return "F10";
    case HID_USAGE_KEY_KEYBOARD_F11: return "F11";
    case HID_USAGE_KEY_KEYBOARD_F12: return "F12";
    case HID_USAGE_KEY_KEYBOARD_RIGHTARROW: return "Right";
    case HID_USAGE_KEY_KEYBOARD_LEFTARROW: return "Left";
    case HID_USAGE_KEY_KEYBOARD_DOWNARROW: return "Down";
    case HID_USAGE_KEY_KEYBOARD_UPARROW: return "Up";
    case HID_USAGE_KEY_KEYBOARD_HOME: return "Home";
    case HID_USAGE_KEY_KEYBOARD_END: return "End";
    case HID_USAGE_KEY_KEYBOARD_PAGEUP: return "PgUp";
    case HID_USAGE_KEY_KEYBOARD_PAGEDOWN: return "PgDn";
    case HID_USAGE_KEY_KEYBOARD_LEFTCONTROL: return "LCtrl";
    case HID_USAGE_KEY_KEYBOARD_LEFTSHIFT: return "LShift";
    case HID_USAGE_KEY_KEYBOARD_LEFTALT: return "LAlt";
    case HID_USAGE_KEY_KEYBOARD_LEFT_GUI: return "LGui";
    case HID_USAGE_KEY_KEYBOARD_RIGHTCONTROL: return "RCtrl";
    case HID_USAGE_KEY_KEYBOARD_RIGHTSHIFT: return "RShift";
    case HID_USAGE_KEY_KEYBOARD_RIGHTALT: return "RAlt";
    case HID_USAGE_KEY_KEYBOARD_RIGHT_GUI: return "RGui";
    default: return NULL;
    }
}

// Digit row keycodes don't have their own HID usage IDs for the shifted
// symbol -- &kp EXCL etc. is really "shift + 1" on the wire, same raw
// keycode as the digit. Without checking the modifier bits, the widget
// would always show "1" and never "!". Only the digit row needs this:
// every other shifted symbol used in this keymap already has its own
// distinct keycode (e.g. LT/GT are their own usage IDs, not comma/period
// with shift).
static const char *shifted_digit_to_text(uint32_t keycode) {
    switch (keycode) {
    case HID_USAGE_KEY_KEYBOARD_1_AND_EXCLAMATION: return "!";
    case HID_USAGE_KEY_KEYBOARD_2_AND_AT: return "@";
    case HID_USAGE_KEY_KEYBOARD_3_AND_HASH: return "#";
    case HID_USAGE_KEY_KEYBOARD_4_AND_DOLLAR: return "$";
    case HID_USAGE_KEY_KEYBOARD_5_AND_PERCENT: return "%";
    case HID_USAGE_KEY_KEYBOARD_6_AND_CARET: return "^";
    case HID_USAGE_KEY_KEYBOARD_7_AND_AMPERSAND: return "&";
    case HID_USAGE_KEY_KEYBOARD_8_AND_ASTERISK: return "*";
    case HID_USAGE_KEY_KEYBOARD_9_AND_LEFT_PARENTHESIS: return "(";
    case HID_USAGE_KEY_KEYBOARD_0_AND_RIGHT_PARENTHESIS: return ")";
    default: return NULL;
    }
}

static void set_last_key(lv_obj_t *label, struct last_key_state state) {
    if (state.usage_page != HID_USAGE_KEY) {
        return;
    }

    const char *text = NULL;
    if (state.modifiers & (MOD_LSFT | MOD_RSFT)) {
        text = shifted_digit_to_text(state.keycode);
    }
    if (text == NULL) {
        text = keycode_to_text(state.keycode);
    }
    if (text != NULL) {
        lv_label_set_text(label, text);
    } else {
        lv_label_set_text_fmt(label, "0x%02X", state.keycode);
    }
}

static void last_key_status_update_cb(struct last_key_state state) {
    struct zmk_widget_last_key_status *widget;
    SYS_SLIST_FOR_EACH_CONTAINER(&widgets, widget, node) { set_last_key(widget->obj, state); }
}

// ZMK_DISPLAY_WIDGET_LISTENER coalesces rapid events: if a press and its
// release both fire before the display thread gets around to processing
// the (single, deferred) pending update, only the LAST get_state() result
// before that processing actually gets rendered. A fast tap's release
// event follows its press by only a few ms, so returning a "blank"
// sentinel on release (as this used to do) meant taps almost always lost
// that race and never displayed -- only holds (whose release comes much
// later) reliably won it. Fix: cache the last real press here and just
// keep re-returning it on release, so a release is a no-op instead of a
// value that can clobber the still-pending press.
static struct last_key_state cached_state = {.usage_page = 0, .keycode = 0, .modifiers = 0};

static struct last_key_state last_key_status_get_state(const zmk_event_t *eh) {
    const struct zmk_keycode_state_changed *ev = as_zmk_keycode_state_changed(eh);
    if (ev != NULL && ev->state) {
        // explicit_modifiers is only set when the pressed key IS itself a
        // modifier (e.g. tapping LShift directly); implicit_modifiers is
        // set when a non-modifier key has one bundled in, like &kp EXCL
        // (shift+1 packed together) -- shifted_digit_to_text() needs the
        // latter, so both are OR'd in here.
        cached_state = (struct last_key_state){
            .usage_page = ev->usage_page,
            .keycode = ev->keycode,
            .modifiers = ev->explicit_modifiers | ev->implicit_modifiers,
        };
    }
    return cached_state;
}

ZMK_DISPLAY_WIDGET_LISTENER(widget_last_key_status, struct last_key_state,
                            last_key_status_update_cb, last_key_status_get_state)

ZMK_SUBSCRIPTION(widget_last_key_status, zmk_keycode_state_changed);

int zmk_widget_last_key_status_init(struct zmk_widget_last_key_status *widget, lv_obj_t *parent) {
    widget->obj = lv_label_create(parent);
    // Fixed width + clip: neighboring widgets are positioned relative to
    // this one's edge only once, at init time (against the narrow "-"
    // placeholder) -- without a cap, later text like "RShift" grows past
    // that snapshot and overlaps whatever's next to it instead of pushing
    // it aside.
    lv_obj_set_width(widget->obj, 48);
    lv_label_set_long_mode(widget->obj, LV_LABEL_LONG_CLIP);
    lv_label_set_text(widget->obj, "-");

    sys_slist_append(&widgets, &widget->node);

    widget_last_key_status_init();

    return 0;
}

lv_obj_t *zmk_widget_last_key_status_obj(struct zmk_widget_last_key_status *widget) {
    return widget->obj;
}
