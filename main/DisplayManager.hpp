// ======================================================================================
// SYSTEM: 7-ZOLL MIPI-DSI 1:1 WEB-UI SHELL (DisplayManager.hpp) - Rev. 04.00.00         ===
// ======================================================================================
#ifndef DISPLAY_MANAGER_HPP
#define DISPLAY_MANAGER_HPP

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "config.h"
#include "WLANManager.hpp"
#include "EspNowMaster.hpp"
#include "DisplayTheme.hpp"
#include "DisplayHomeView.hpp"
#include "DisplayTrumaView.hpp"
#include "DisplayTrumaExtraView.hpp"
#include "DisplaySystemViews.hpp"
#include <stdio.h>
#include <string.h>

#if CONFIG_IDF_TARGET_ESP32P4
#include "lvgl.h"

extern "C" {
    lv_disp_t* womo_bsp_display_init(void);
    void womo_bsp_display_lock(void);
    void womo_bsp_display_unlock(void);
}
#endif

class DisplayManager {
private:
    static inline const char* TAG = "DISP_MGR";
#if CONFIG_IDF_TARGET_ESP32P4
    static inline WLANManager* s_wlan = nullptr;
    static inline char s_current_tab[24] = "home";
    static inline bool s_in_truma_carousel = false;
    static inline int s_carousel_offset = 0;

    static inline const char* s_main_names[MAX_THEORETISCHE_MODULE] = {};
    static inline const char* s_main_tabs[MAX_THEORETISCHE_MODULE] = {};
    static inline int s_main_count = 0;

    static inline lv_obj_t* view_home = nullptr;
    static inline lv_obj_t* view_truma = nullptr;
    static inline lv_obj_t* view_truma_w = nullptr;
    static inline lv_obj_t* view_truma_n = nullptr;
    static inline lv_obj_t* view_truma_t = nullptr;
    static inline lv_obj_t* view_truma_s1 = nullptr;
    static inline lv_obj_t* view_truma_s2 = nullptr;
    static inline lv_obj_t* view_espnow = nullptr;
    static inline lv_obj_t* view_admin = nullptr;
    static inline lv_obj_t* view_placeholder = nullptr;
    static inline lv_obj_t* lbl_ph_title = nullptr;
    static inline lv_obj_t* nav_tabs[6] = {};

    static constexpr const char* TRUMA_NAMES[6] = {"HEIZUNG", "WASSER", "NACHT", "TIMER", "SYSTEM 1", "SYSTEM 2"};
    static constexpr const char* TRUMA_TABS[6]  = {"truma", "truma_wasser", "truma_nacht", "truma_timer", "truma_system1", "truma_system2"};

    static void init_module_matrix() {
        s_main_count = 0;
        #define MODUL_EINTRAG(EnumName, DisplayName, TabId, Reihenfolge, Aktiv) \
            if ((Aktiv) == 1 && s_main_count < MAX_THEORETISCHE_MODULE) { \
                s_main_names[s_main_count] = DisplayName; \
                s_main_tabs[s_main_count]  = TabId; \
                s_main_count++; \
            }
        ALL_MODULES_MATRIX
        #undef MODUL_EINTRAG
    }

    static void hide_all_views() {
        lv_obj_t* all[10] = {
            view_home, view_truma, view_truma_w, view_truma_n, view_truma_t,
            view_truma_s1, view_truma_s2, view_espnow, view_admin, view_placeholder
        };
        for (int i = 0; i < 10; i++) {
            if (all[i]) lv_obj_add_flag(all[i], LV_OBJ_FLAG_HIDDEN);
        }
    }

    static void render_carousel() {
        const char* const* names = s_in_truma_carousel ? TRUMA_NAMES : s_main_names;
        const char* const* tabs  = s_in_truma_carousel ? TRUMA_TABS  : s_main_tabs;
        int total = s_in_truma_carousel ? 6 : s_main_count;

        for (int i = 0; i < 6; i++) {
            int idx = s_carousel_offset + i;
            if (!nav_tabs[i]) continue;
            if (idx < total) {
                lv_obj_clear_flag(nav_tabs[i], LV_OBJ_FLAG_HIDDEN);
                lv_obj_t* lbl = lv_obj_get_child(nav_tabs[i], 0);
                if (lbl) lv_label_set_text(lbl, names[idx]);
                bool act = (strcmp(tabs[idx], s_current_tab) == 0);
                lv_obj_set_style_bg_color(nav_tabs[i], lv_color_hex(act ? 0x111111 : DisplayTheme::COL_BG_BTN), 0);
                lv_obj_set_style_border_side(nav_tabs[i], act ? LV_BORDER_SIDE_BOTTOM : LV_BORDER_SIDE_FULL, 0);
                lv_obj_set_style_border_color(nav_tabs[i], lv_color_hex(act ? DisplayTheme::COL_GREEN : DisplayTheme::COL_BORDER), 0);
                lv_obj_set_style_border_width(nav_tabs[i], act ? 4 : 1, 0);
            } else {
                lv_obj_add_flag(nav_tabs[i], LV_OBJ_FLAG_HIDDEN);
            }
        }
    }

    static void open_tab(const char* tab_id) {
        if (!tab_id) return;
        snprintf(s_current_tab, sizeof(s_current_tab), "%s", tab_id);
        hide_all_views();

        if (strcmp(tab_id, "home") == 0) {
            s_in_truma_carousel = false;
            s_carousel_offset = 0;
            if (view_home) lv_obj_clear_flag(view_home, LV_OBJ_FLAG_HIDDEN);
        } else if (strncmp(tab_id, "truma", 5) == 0) {
            s_in_truma_carousel = true;
            s_carousel_offset = 0;
            if (strcmp(tab_id, "truma") == 0 && view_truma) lv_obj_clear_flag(view_truma, LV_OBJ_FLAG_HIDDEN);
            else if (strcmp(tab_id, "truma_wasser") == 0 && view_truma_w) lv_obj_clear_flag(view_truma_w, LV_OBJ_FLAG_HIDDEN);
            else if (strcmp(tab_id, "truma_nacht") == 0 && view_truma_n) lv_obj_clear_flag(view_truma_n, LV_OBJ_FLAG_HIDDEN);
            else if (strcmp(tab_id, "truma_timer") == 0 && view_truma_t) lv_obj_clear_flag(view_truma_t, LV_OBJ_FLAG_HIDDEN);
            else if (strcmp(tab_id, "truma_system1") == 0 && view_truma_s1) lv_obj_clear_flag(view_truma_s1, LV_OBJ_FLAG_HIDDEN);
            else if (strcmp(tab_id, "truma_system2") == 0 && view_truma_s2) lv_obj_clear_flag(view_truma_s2, LV_OBJ_FLAG_HIDDEN);
        } else if (strcmp(tab_id, "espnow") == 0) {
            if (view_espnow) lv_obj_clear_flag(view_espnow, LV_OBJ_FLAG_HIDDEN);
        } else if (strcmp(tab_id, "admin") == 0) {
            if (view_admin) lv_obj_clear_flag(view_admin, LV_OBJ_FLAG_HIDDEN);
        } else {
            if (lbl_ph_title) {
                char b[64];
                snprintf(b, sizeof(b), "[%s MODUL] - BEREIT (1020x506px)", tab_id);
                lv_label_set_text(lbl_ph_title, b);
            }
            if (view_placeholder) lv_obj_clear_flag(view_placeholder, LV_OBJ_FLAG_HIDDEN);
        }
        render_carousel();
    }
    static void on_home_btn(lv_event_t* e) { (void)e; open_tab("home"); }

    static void on_scroll_btn(lv_event_t* e) {
        int dir = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        int total = s_in_truma_carousel ? 6 : s_main_count;
        if (dir < 0 && s_carousel_offset > 0) {
            s_carousel_offset = (s_carousel_offset >= 6) ? (s_carousel_offset - 6) : 0;
        } else if (dir > 0 && (s_carousel_offset + 6) < total) {
            s_carousel_offset += 6;
        }
        render_carousel();
    }

    static void on_tab_btn(lv_event_t* e) {
        int slot = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        int idx = s_carousel_offset + slot;
        const char* const* tabs = s_in_truma_carousel ? TRUMA_TABS : s_main_tabs;
        int total = s_in_truma_carousel ? 6 : s_main_count;
        if (idx < total) open_tab(tabs[idx]);
    }

    static void ui_timer_cb(lv_timer_t* t) {
        (void)t;
        static char pjson[1024];
        int active_cnt = 0;
        EspNowMaster::get_peers_json(pjson, sizeof(pjson), active_cnt);

        DisplayHomeView::update(s_wlan, active_cnt);
        if (strncmp(s_current_tab, "truma", 5) == 0) {
            DisplayTrumaView::update();
            DisplayTrumaExtraView::update(s_wlan);
        } else if (strcmp(s_current_tab, "espnow") == 0) {
            DisplaySystemViews::update_espnow(pjson, active_cnt);
        } else if (strcmp(s_current_tab, "admin") == 0) {
            DisplaySystemViews::update_admin(s_wlan);
        }
    }
#endif

public:
    static void init(WLANManager* wlan_mgr) {
#if CONFIG_IDF_TARGET_ESP32P4
        s_wlan = wlan_mgr;
        init_module_matrix();
        if (!womo_bsp_display_init()) return;
        womo_bsp_display_lock();

        lv_obj_t* scr = lv_screen_active();
        lv_obj_set_style_bg_color(scr, lv_color_hex(DisplayTheme::COL_BG_MAIN), 0);
        lv_obj_set_style_border_color(scr, lv_color_hex(DisplayTheme::COL_BORDER), 0);
        lv_obj_set_style_border_width(scr, 2, 0);
        lv_obj_clear_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

        auto make_panel = [&]() {
            lv_obj_t* p = lv_obj_create(scr);
            lv_obj_set_size(p, 1020, 506);
            lv_obj_align(p, LV_ALIGN_TOP_LEFT, 0, 0);
            lv_obj_set_style_bg_color(p, lv_color_hex(DisplayTheme::COL_BG_MAIN), 0);
            lv_obj_set_style_border_width(p, 0, 0);
            lv_obj_set_style_pad_all(p, 0, 0);
            lv_obj_clear_flag(p, LV_OBJ_FLAG_SCROLLABLE);
            return p;
        };

        view_home = make_panel();
        view_truma = make_panel();
        view_truma_w = make_panel();
        view_truma_n = make_panel();
        view_truma_t = make_panel();
        view_truma_s1 = make_panel();
        view_truma_s2 = make_panel();
        view_espnow = make_panel();
        view_admin = make_panel();
        view_placeholder = make_panel();

        DisplayHomeView::build(view_home, open_tab);
        DisplayTrumaView::build_heizung(view_truma);
        DisplayTrumaView::build_wasser(view_truma_w);
        DisplayTrumaExtraView::build_nacht(view_truma_n);
        DisplayTrumaExtraView::build_timer(view_truma_t);
        DisplayTrumaExtraView::build_sys1(view_truma_s1);
        DisplayTrumaExtraView::build_sys2(view_truma_s2);
        DisplaySystemViews::build_espnow(view_espnow);
        DisplaySystemViews::build_admin(view_admin);

        lbl_ph_title = lv_label_create(view_placeholder);
        lv_label_set_text(lbl_ph_title, "[MODUL] - BEREIT");
        lv_obj_set_style_text_color(lbl_ph_title, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_ph_title, &lv_font_montserrat_24, 0);
        lv_obj_center(lbl_ph_title);

        lv_obj_t* z2 = lv_obj_create(scr);
        lv_obj_set_size(z2, 1020, 88);
        lv_obj_align(z2, LV_ALIGN_BOTTOM_LEFT, 0, 0);
        lv_obj_set_style_bg_color(z2, lv_color_hex(DisplayTheme::COL_BG_MAIN), 0);
        lv_obj_set_style_border_width(z2, 2, 0);
        lv_obj_set_style_border_side(z2, LV_BORDER_SIDE_TOP, 0);
        lv_obj_set_style_border_color(z2, lv_color_hex(DisplayTheme::COL_BORDER), 0);
        lv_obj_set_style_pad_all(z2, 0, 0);
        lv_obj_clear_flag(z2, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t* b_home = DisplayTheme::create_btn(z2, "HOME", 110, 74, &lv_font_montserrat_14, on_home_btn, nullptr, DisplayTheme::COL_BG_HOME);
        lv_obj_align(b_home, LV_ALIGN_LEFT_MID, 4, 0);

        lv_obj_t* b_left = DisplayTheme::create_btn(z2, "<", 52, 74, &lv_font_montserrat_16, on_scroll_btn, reinterpret_cast<void*>(-1));
        lv_obj_align(b_left, LV_ALIGN_LEFT_MID, 118, 0);

        for (int i = 0; i < 6; i++) {
            nav_tabs[i] = DisplayTheme::create_btn(z2, "", 127, 74, &lv_font_montserrat_14, on_tab_btn, reinterpret_cast<void*>((intptr_t)i));
            lv_obj_align(nav_tabs[i], LV_ALIGN_LEFT_MID, 174 + i * 131, 0);
        }

        lv_obj_t* b_right = DisplayTheme::create_btn(z2, ">", 52, 74, &lv_font_montserrat_16, on_scroll_btn, reinterpret_cast<void*>(1));
        lv_obj_align(b_right, LV_ALIGN_RIGHT_MID, -4, 0);

        open_tab("home");
        lv_timer_create(ui_timer_cb, 500, nullptr);
        womo_bsp_display_unlock();
#else
        (void)wlan_mgr;
#endif
    }
};

#endif // DISPLAY_MANAGER_HPP








