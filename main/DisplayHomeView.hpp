// ======================================================================================
// SYSTEM: LVGL 9 STARTSEITE 1:1 WEB-UI (DisplayHomeView.hpp) - Rev. 01.00.01           ===
// ======================================================================================
#ifndef DISPLAY_HOME_VIEW_HPP
#define DISPLAY_HOME_VIEW_HPP

#if CONFIG_IDF_TARGET_ESP32P4
#include "lvgl.h"
#include "DisplayTheme.hpp"
#include "EspNowMaster.hpp"
#include "WLANManager.hpp"
#include <stdio.h>
#include <time.h>

class DisplayHomeView {
public:
    typedef void (*NavigateCb)(const char* tab_id);

private:
    static inline NavigateCb s_nav_cb = nullptr;
    static inline lv_obj_t* badge_espnow = nullptr;
    static inline lv_obj_t* lbl_espnow = nullptr;
    static inline lv_obj_t* lbl_net = nullptr;
    static inline lv_obj_t* lbl_date = nullptr;
    static inline lv_obj_t* lbl_time = nullptr;
    static inline lv_obj_t* lbl_soll = nullptr;
    static inline lv_obj_t* lbl_ist = nullptr;
    static inline lv_obj_t* lbl_truma_line = nullptr;

    static void on_card_click(lv_event_t* e) {
        const char* tab = static_cast<const char*>(lv_event_get_user_data(e));
        if (s_nav_cb && tab) s_nav_cb(tab);
    }

public:
    static void build(lv_obj_t* parent, NavigateCb nav_cb) {
        s_nav_cb = nav_cb;

        lv_obj_t* hdr = lv_obj_create(parent);
        lv_obj_set_size(hdr, 992, 42);
        lv_obj_align(hdr, LV_ALIGN_TOP_MID, 0, 8);
        lv_obj_set_style_bg_opa(hdr, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(hdr, 1, 0);
        lv_obj_set_style_border_side(hdr, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_color(hdr, lv_color_hex(DisplayTheme::COL_BORDER), 0);
        lv_obj_set_style_pad_all(hdr, 0, 0);
        lv_obj_clear_flag(hdr, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t* title = lv_label_create(hdr);
        lv_label_set_text(title, "WoMo-Master V01.01.00");
        lv_obj_set_style_text_color(title, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(title, &lv_font_montserrat_18, 0);
        lv_obj_align(title, LV_ALIGN_LEFT_MID, 2, -2);

        badge_espnow = DisplayTheme::create_box(hdr, 230, 30, 2);
        lv_obj_align(badge_espnow, LV_ALIGN_RIGHT_MID, -220, -2);
        lv_obj_add_flag(badge_espnow, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(badge_espnow, on_card_click, LV_EVENT_CLICKED, const_cast<char*>("espnow"));

        lbl_espnow = lv_label_create(badge_espnow);
        lv_label_set_text(lbl_espnow, "ESP-NOW: KEINE VERB.");
        lv_obj_set_style_text_color(lbl_espnow, lv_color_hex(DisplayTheme::COL_RED), 0);
        lv_obj_set_style_text_font(lbl_espnow, &lv_font_montserrat_14, 0);
        lv_obj_center(lbl_espnow);

        lbl_net = lv_label_create(hdr);
        lv_label_set_text(lbl_net, "VERBINDET...");
        lv_obj_set_style_text_color(lbl_net, lv_color_hex(DisplayTheme::COL_RED), 0);
        lv_obj_set_style_text_font(lbl_net, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_net, LV_ALIGN_RIGHT_MID, -4, -2);

        lv_obj_t* clock_box = DisplayTheme::create_box(parent, 490, 165, 8);
        lv_obj_align(clock_box, LV_ALIGN_TOP_LEFT, 14, 60);

        lbl_date = lv_label_create(clock_box);
        lv_label_set_text(lbl_date, "Freitag, 04.12.2026");
        lv_obj_set_style_text_color(lbl_date, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(lbl_date, &lv_font_montserrat_20, 0);
        lv_obj_align(lbl_date, LV_ALIGN_TOP_MID, 0, 14);

        lbl_time = lv_label_create(clock_box);
        lv_label_set_text(lbl_time, "00:00:00");
        lv_obj_set_style_text_color(lbl_time, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_time, &lv_font_montserrat_48, 0);
        lv_obj_align(lbl_time, LV_ALIGN_BOTTOM_MID, 0, -14);

        const char* ampel_names[4] = {"FRISCH", "ABWAS", "NETZ 230V", "BATT"};
        const char* ampel_tabs[4]  = {"wasser", "wasser", "stromnetz", "batterie"};
        for (int i = 0; i < 4; i++) {
            lv_obj_t* k = DisplayTheme::create_box(parent, 118, 76, 2);
            lv_obj_set_style_bg_color(k, lv_color_hex(DisplayTheme::COL_GREEN), 0);
            lv_obj_align(k, LV_ALIGN_TOP_LEFT, 14 + i * 124, 235);
            lv_obj_add_flag(k, LV_OBJ_FLAG_CLICKABLE);
            lv_obj_add_event_cb(k, on_card_click, LV_EVENT_CLICKED, const_cast<char*>(ampel_tabs[i]));

            lv_obj_t* kl = lv_label_create(k);
            lv_label_set_text(kl, ampel_names[i]);
            lv_obj_set_style_text_color(kl, lv_color_hex(0x000000), 0);
            lv_obj_set_style_text_font(kl, &lv_font_montserrat_14, 0);
            lv_obj_center(kl);
        }

        lv_obj_t* c_frz = DisplayTheme::create_box(parent, 490, 173, 10);
        lv_obj_align(c_frz, LV_ALIGN_TOP_LEFT, 14, 321);
        lv_obj_add_flag(c_frz, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(c_frz, on_card_click, LV_EVENT_CLICKED, const_cast<char*>("freezer"));
        lv_obj_t* frz_t = lv_label_create(c_frz);
        lv_label_set_text(frz_t, "FREEZER-CARD");
        lv_obj_set_style_text_color(frz_t, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(frz_t, &lv_font_montserrat_14, 0);
        lv_obj_t* frz_v = lv_label_create(c_frz);
        lv_label_set_text(frz_v, "Kuehl: 5.2 °C   |   Gefrier: -18.5 °C   |   Luefter: Auto");
        lv_obj_set_style_text_color(frz_v, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(frz_v, &lv_font_montserrat_16, 0);
        lv_obj_align(frz_v, LV_ALIGN_BOTTOM_LEFT, 0, -16);
        lv_obj_t* temp_box = DisplayTheme::create_box(parent, 490, 165, 8);
        lv_obj_align(temp_box, LV_ALIGN_TOP_RIGHT, -14, 60);

        lv_obj_t* l_sl = lv_label_create(temp_box);
        lv_label_set_text(l_sl, "RAUM SOLL");
        lv_obj_set_style_text_color(l_sl, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(l_sl, &lv_font_montserrat_14, 0);
        lv_obj_align(l_sl, LV_ALIGN_TOP_LEFT, 68, 16);

        lbl_soll = lv_label_create(temp_box);
        lv_label_set_text(lbl_soll, "--.- °C");
        lv_obj_set_style_text_color(lbl_soll, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_soll, &lv_font_montserrat_36, 0);
        lv_obj_align(lbl_soll, LV_ALIGN_BOTTOM_LEFT, 42, -24);

        lv_obj_t* div = lv_obj_create(temp_box);
        lv_obj_set_size(div, 1, 110);
        lv_obj_set_style_bg_color(div, lv_color_hex(DisplayTheme::COL_LINE_DIM), 0);
        lv_obj_set_style_border_width(div, 0, 0);
        lv_obj_align(div, LV_ALIGN_CENTER, 0, 0);

        lv_obj_t* l_il = lv_label_create(temp_box);
        lv_label_set_text(l_il, "RAUM IST");
        lv_obj_set_style_text_color(l_il, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(l_il, &lv_font_montserrat_14, 0);
        lv_obj_align(l_il, LV_ALIGN_TOP_RIGHT, -74, 16);

        lbl_ist = lv_label_create(temp_box);
        lv_label_set_text(lbl_ist, "--.- °C");
        lv_obj_set_style_text_color(lbl_ist, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_ist, &lv_font_montserrat_36, 0);
        lv_obj_align(lbl_ist, LV_ALIGN_BOTTOM_RIGHT, -42, -24);

        lv_obj_t* c_truma = DisplayTheme::create_box(parent, 490, 115, 10);
        lv_obj_align(c_truma, LV_ALIGN_TOP_RIGHT, -14, 235);
        lv_obj_add_flag(c_truma, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(c_truma, on_card_click, LV_EVENT_CLICKED, const_cast<char*>("truma"));
        lv_obj_t* tr_t = lv_label_create(c_truma);
        lv_label_set_text(tr_t, "TRUMA-CARD");
        lv_obj_set_style_text_color(tr_t, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(tr_t, &lv_font_montserrat_14, 0);

        lbl_truma_line = lv_label_create(c_truma);
        lv_label_set_text(lbl_truma_line, "Heizung: Aus   |   WW: Aus   |   Geblaese: Off");
        lv_obj_set_style_text_color(lbl_truma_line, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_truma_line, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_truma_line, LV_ALIGN_BOTTOM_LEFT, 0, -10);

        lv_obj_t* c_pwr = DisplayTheme::create_box(parent, 490, 134, 10);
        lv_obj_align(c_pwr, LV_ALIGN_TOP_RIGHT, -14, 360);
        lv_obj_add_flag(c_pwr, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(c_pwr, on_card_click, LV_EVENT_CLICKED, const_cast<char*>("stromnetz"));
        lv_obj_t* pw_t = lv_label_create(c_pwr);
        lv_label_set_text(pw_t, "NETZSTROM- & PREPAID-MONITOR");
        lv_obj_set_style_text_color(pw_t, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(pw_t, &lv_font_montserrat_14, 0);
        lv_obj_t* pw_v = lv_label_create(c_pwr);
        lv_label_set_text(pw_v, "Shelly: -- W   |   Trip: --.- kWh   |   Kosten: --.-- EUR");
        lv_obj_set_style_text_color(pw_v, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(pw_v, &lv_font_montserrat_16, 0);
        lv_obj_align(pw_v, LV_ALIGN_BOTTOM_LEFT, 0, -12);
    }

    static void update(WLANManager* wlan, int active_peers) {
        if (!lbl_time) return;
        static const char* WT[7] = {"Sonntag","Montag","Dienstag","Mittwoch","Donnerstag","Freitag","Samstag"};
        time_t now; struct tm ti; time(&now); localtime_r(&now, &ti);

        char dbuf[48], tbuf[24];
        snprintf(dbuf, sizeof(dbuf), "%s, %02d.%02d.%04d", WT[ti.tm_wday % 7], ti.tm_mday, ti.tm_mon + 1, ti.tm_year + 1900);
        snprintf(tbuf, sizeof(tbuf), "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
        lv_label_set_text(lbl_date, dbuf);
        lv_label_set_text(lbl_time, tbuf);

        if (lbl_net && wlan) {
            if (wlan->is_connected()) {
                lv_label_set_text(lbl_net, wlan->get_active_ssid().c_str());
                lv_obj_set_style_text_color(lbl_net, lv_color_hex(DisplayTheme::COL_GREEN), 0);
            } else {
                lv_label_set_text(lbl_net, "OFFLINE / AP");
                lv_obj_set_style_text_color(lbl_net, lv_color_hex(DisplayTheme::COL_RED), 0);
            }
        }
        if (lbl_espnow) {
            char ebuf[40];
            if (active_peers > 0) {
                snprintf(ebuf, sizeof(ebuf), "ESP-NOW: AKTIV (%d)", active_peers);
                lv_obj_set_style_text_color(lbl_espnow, lv_color_hex(DisplayTheme::COL_GREEN), 0);
                if (badge_espnow) lv_obj_set_style_border_color(badge_espnow, lv_color_hex(DisplayTheme::COL_GREEN), 0);
            } else {
                snprintf(ebuf, sizeof(ebuf), "ESP-NOW: KEINE VERB.");
                lv_obj_set_style_text_color(lbl_espnow, lv_color_hex(DisplayTheme::COL_RED), 0);
                if (badge_espnow) lv_obj_set_style_border_color(badge_espnow, lv_color_hex(DisplayTheme::COL_BORDER), 0);
            }
            lv_label_set_text(lbl_espnow, ebuf);
        }

        bool on = false;
        WoMoModulData d = EspNowMaster::get_truma_data(on);
        if (!on) {
            lv_label_set_text(lbl_soll, "--.- °C");
            lv_label_set_text(lbl_ist, "--.- °C");
            lv_label_set_text(lbl_truma_line, "Truma-Slave: OFFLINE");
            lv_obj_set_style_text_color(lbl_truma_line, lv_color_hex(DisplayTheme::COL_RED), 0);
            return;
        }
        lv_obj_set_style_text_color(lbl_truma_line, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        char b1[24], b2[24], b3[96];
        if (d.schalter[0] && d.soll_werte[0] >= 5.0f) snprintf(b1, sizeof(b1), "%.1f °C", d.soll_werte[0]);
        else snprintf(b1, sizeof(b1), "AUS");
        snprintf(b2, sizeof(b2), "%.1f °C", d.ist_werte[0]);
        lv_label_set_text(lbl_soll, b1);
        lv_label_set_text(lbl_ist, b2);

        const char* wwN[4] = {"Aus", "Eco (40°)", "Hot (60°)", "Boost"};
        const char* fnN[4] = {"Off", "Eco", "High", "Boost"};
        char hTxt[24];
        if (d.schalter[0] && d.soll_werte[0] >= 5.0f) snprintf(hTxt, sizeof(hTxt), "Ein (%.1f°)", d.soll_werte[0]);
        else snprintf(hTxt, sizeof(hTxt), "Aus");
        snprintf(b3, sizeof(b3), "Heizung: %s | WW: %s (%.0f°C) | Geblaese: %s",
                 hTxt, wwN[d.betriebs_modi[0] & 3], d.ist_werte[1], fnN[d.betriebs_modi[1] & 3]);
        lv_label_set_text(lbl_truma_line, b3);
    }
};

#endif
#endif // DISPLAY_HOME_VIEW_HPP


