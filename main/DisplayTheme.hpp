// ======================================================================================
// SYSTEM: LVGL 9 DESIGN-SYSTEM 1:1 WEB-UI (DisplayTheme.hpp) - Rev. 02.00.00          ===
// ======================================================================================
#ifndef DISPLAY_THEME_HPP
#define DISPLAY_THEME_HPP

#if CONFIG_IDF_TARGET_ESP32P4
#include "lvgl.h"

namespace DisplayTheme {
    static constexpr uint32_t COL_BG_MAIN      = 0x000000;
    static constexpr uint32_t COL_BG_BTN       = 0x222222;
    static constexpr uint32_t COL_BG_OPT       = 0x181818;
    static constexpr uint32_t COL_BG_HOME      = 0x444444;
    static constexpr uint32_t COL_BORDER       = 0xD4D4D4;
    static constexpr uint32_t COL_LINE_DIM     = 0x444444;
    static constexpr uint32_t COL_TEXT_WHITE   = 0xFFFFFF;
    static constexpr uint32_t COL_TEXT_SILVER  = 0xD4D4D4;
    static constexpr uint32_t COL_TEXT_MUTED   = 0x888888;
    static constexpr uint32_t COL_GREEN        = 0x00FF00;
    static constexpr uint32_t COL_GREEN_BG     = 0x005500;
    static constexpr uint32_t COL_YELLOW       = 0xFFFF00;
    static constexpr uint32_t COL_RED          = 0xFF0000;
    static constexpr uint32_t COL_RED_BG       = 0x440000;
    static constexpr uint32_t COL_RED_BORDER   = 0xFF4444;

    inline lv_obj_t* create_box(lv_obj_t* parent, int32_t w, int32_t h, int32_t pad = 10) {
        lv_obj_t* box = lv_obj_create(parent);
        lv_obj_set_size(box, w, h);
        lv_obj_set_style_bg_color(box, lv_color_hex(COL_BG_MAIN), 0);
        lv_obj_set_style_bg_opa(box, LV_OPA_COVER, 0);
        lv_obj_set_style_border_color(box, lv_color_hex(COL_BORDER), 0);
        lv_obj_set_style_border_width(box, 1, 0);
        lv_obj_set_style_radius(box, 0, 0);
        lv_obj_set_style_pad_all(box, pad, 0);
        lv_obj_clear_flag(box, LV_OBJ_FLAG_SCROLLABLE);
        return box;
    }

    inline lv_obj_t* create_btn(lv_obj_t* parent, const char* txt, int32_t w, int32_t h,
                                const lv_font_t* font, lv_event_cb_t cb, void* user_data = nullptr,
                                uint32_t bg_hex = COL_BG_BTN) {
        lv_obj_t* btn = lv_button_create(parent);
        lv_obj_set_size(btn, w, h);
        lv_obj_set_style_bg_color(btn, lv_color_hex(bg_hex), 0);
        lv_obj_set_style_border_color(btn, lv_color_hex(COL_BORDER), 0);
        lv_obj_set_style_border_width(btn, 1, 0);
        lv_obj_set_style_radius(btn, 0, 0);
        lv_obj_set_style_shadow_width(btn, 0, 0);
        lv_obj_set_style_pad_all(btn, 4, 0);
        if (cb) lv_obj_add_event_cb(btn, cb, LV_EVENT_CLICKED, user_data);

        lv_obj_t* lbl = lv_label_create(btn);
        lv_label_set_text(lbl, txt);
        lv_obj_set_style_text_color(lbl, lv_color_hex(COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl, font, 0);
        lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_center(lbl);
        return btn;
    }

    inline void set_btn_state(lv_obj_t* btn, bool active, bool danger = false) {
        if (!btn) return;
        if (active) {
            lv_obj_set_style_bg_color(btn, lv_color_hex(COL_GREEN_BG), 0);
            lv_obj_set_style_border_color(btn, lv_color_hex(COL_GREEN), 0);
            lv_obj_set_style_border_width(btn, 2, 0);
        } else if (danger) {
            lv_obj_set_style_bg_color(btn, lv_color_hex(COL_RED_BG), 0);
            lv_obj_set_style_border_color(btn, lv_color_hex(COL_RED_BORDER), 0);
            lv_obj_set_style_border_width(btn, 1, 0);
        } else {
            lv_obj_set_style_bg_color(btn, lv_color_hex(COL_BG_OPT), 0);
            lv_obj_set_style_border_color(btn, lv_color_hex(COL_BORDER), 0);
            lv_obj_set_style_border_width(btn, 1, 0);
        }
    }
}

#endif
#endif // DISPLAY_THEME_HPP



