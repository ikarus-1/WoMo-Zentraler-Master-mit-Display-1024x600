// ======================================================================================
// SYSTEM: LVGL 9 TRUMA-ANSICHTEN 1:1 WEB-UI (DisplayTrumaView.hpp) - Rev. 02.00.01    ===
// ======================================================================================
#ifndef DISPLAY_TRUMA_VIEW_HPP
#define DISPLAY_TRUMA_VIEW_HPP

#if CONFIG_IDF_TARGET_ESP32P4
#include "lvgl.h"
#include "DisplayTheme.hpp"
#include "EspNowMaster.hpp"
#include <stdio.h>
#include <stdlib.h>

class DisplayTrumaView {
private:
    static inline lv_obj_t* lbl_net1 = nullptr;
    static inline lv_obj_t* btn_abw = nullptr;
    static inline lv_obj_t* btn_bst = nullptr;
    static inline lv_obj_t* lbl_r_ist = nullptr;
    static inline lv_obj_t* lbl_w_ist = nullptr;
    static inline lv_obj_t* lbl_lin1 = nullptr;
    static inline lv_obj_t* lbl_err1 = nullptr;
    static inline lv_obj_t* btn_main = nullptr;
    static inline lv_obj_t* lbl_r_soll = nullptr;
    static inline lv_obj_t* btn_heiz = nullptr;
    static inline lv_obj_t* btn_fan[4] = {};

    static inline lv_obj_t* lbl_lin2 = nullptr;
    static inline lv_obj_t* lbl_w2_ist = nullptr;
    static inline lv_obj_t* btn_water[4] = {};

    static inline float s_last_soll = 21.0f;

    static void set_btn_txt(lv_obj_t* btn, const char* txt) {
        if (!btn) return;
        lv_obj_t* lbl = lv_obj_get_child(btn, 0);
        if (lbl) lv_label_set_text(lbl, txt);
    }

    static void on_abw_cb(lv_event_t* e) {
        (void)e; bool on = false; WoMoModulData d = EspNowMaster::get_truma_data(on);
        EspNowMaster::send_truma_command("ABWESEND", d.schalter[1] ? "0" : "1");
    }
    static void on_bst_cb(lv_event_t* e) {
        (void)e; bool on = false; WoMoModulData d = EspNowMaster::get_truma_data(on);
        EspNowMaster::send_truma_command("BOOST", d.schalter[2] ? "0" : "1");
    }
    static void on_main_cb(lv_event_t* e) {
        (void)e; bool on = false; WoMoModulData d = EspNowMaster::get_truma_data(on);
        EspNowMaster::send_truma_command("MAIN_SW", d.schalter[0] ? "0" : "1");
    }
    static void on_heiz_cb(lv_event_t* e) {
        (void)e; bool on = false; WoMoModulData d = EspNowMaster::get_truma_data(on);
        if (!d.schalter[0]) {
            char b[16]; snprintf(b, sizeof(b), "%.1f", s_last_soll);
            EspNowMaster::send_truma_command("MAIN_SW", "1");
            EspNowMaster::send_truma_command("R_SOLL", b);
            return;
        }
        if (d.soll_werte[0] >= 5.0f) {
            s_last_soll = d.soll_werte[0];
            EspNowMaster::send_truma_command("R_SOLL", "0");
            EspNowMaster::send_truma_command("FAN", "0");
        } else {
            char b[16]; snprintf(b, sizeof(b), "%.1f", s_last_soll);
            EspNowMaster::send_truma_command("R_SOLL", b);
        }
    }
    static void on_step_cb(lv_event_t* e) {
        intptr_t delta = reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        bool on = false; WoMoModulData d = EspNowMaster::get_truma_data(on);
        bool was_off = (d.soll_werte[0] < 5.0f);
        float base = was_off ? s_last_soll : d.soll_werte[0];
        float next = was_off ? base : (base + (float)delta);
        if (next < 5.0f) next = 5.0f;
        if (next > 30.0f) next = 30.0f;
        s_last_soll = next;
        if (!d.schalter[0]) EspNowMaster::send_truma_command("MAIN_SW", "1");
        char b[16]; snprintf(b, sizeof(b), "%.1f", next);
        EspNowMaster::send_truma_command("R_SOLL", b);
    }
    static void on_fan_cb(lv_event_t* e) {
        int m = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        char b[8]; snprintf(b, sizeof(b), "%d", m);
        EspNowMaster::send_truma_command("FAN", b);
    }
    static void on_water_cb(lv_event_t* e) {
        int m = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        char b[8]; snprintf(b, sizeof(b), "%d", m);
        EspNowMaster::send_truma_command("WATER", b);
    }

    static lv_obj_t* make_header(lv_obj_t* parent, const char* title_txt, lv_obj_t** right_lbl) {
        lv_obj_t* hdr = lv_obj_create(parent);
        lv_obj_set_size(hdr, 992, 42);
        lv_obj_align(hdr, LV_ALIGN_TOP_MID, 0, 8);
        lv_obj_set_style_bg_opa(hdr, LV_OPA_TRANSP, 0);
        lv_obj_set_style_border_width(hdr, 1, 0);
        lv_obj_set_style_border_side(hdr, LV_BORDER_SIDE_BOTTOM, 0);
        lv_obj_set_style_border_color(hdr, lv_color_hex(DisplayTheme::COL_BORDER), 0);
        lv_obj_set_style_pad_all(hdr, 0, 0);
        lv_obj_clear_flag(hdr, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t* t = lv_label_create(hdr);
        lv_label_set_text(t, title_txt);
        lv_obj_set_style_text_color(t, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(t, &lv_font_montserrat_18, 0);
        lv_obj_align(t, LV_ALIGN_LEFT_MID, 2, -2);

        *right_lbl = lv_label_create(hdr);
        lv_label_set_text(*right_lbl, "VERBINDET...");
        lv_obj_set_style_text_color(*right_lbl, lv_color_hex(DisplayTheme::COL_RED), 0);
        lv_obj_set_style_text_font(*right_lbl, &lv_font_montserrat_16, 0);
        lv_obj_align(*right_lbl, LV_ALIGN_RIGHT_MID, -4, -2);
        return hdr;
    }

public:
    static void build_heizung(lv_obj_t* parent) {
        make_header(parent, "TRUMA - HEIZUNG", &lbl_net1);

        lv_obj_t* c_top_l = DisplayTheme::create_box(parent, 490, 96, 10);
        lv_obj_align(c_top_l, LV_ALIGN_TOP_LEFT, 14, 60);
        btn_abw = DisplayTheme::create_btn(c_top_l, "ABWESEND: AUS", 228, 70, &lv_font_montserrat_14, on_abw_cb);
        lv_obj_align(btn_abw, LV_ALIGN_LEFT_MID, 0, 0);
        btn_bst = DisplayTheme::create_btn(c_top_l, "HEIZ-BOOST: AUS", 228, 70, &lv_font_montserrat_14, on_bst_cb);
        lv_obj_align(btn_bst, LV_ALIGN_RIGHT_MID, 0, 0);
        lv_obj_t* c_mid_l = DisplayTheme::create_box(parent, 490, 266, 10);
        lv_obj_align(c_mid_l, LV_ALIGN_TOP_LEFT, 14, 166);
        lv_obj_t* ct1 = lv_label_create(c_mid_l);
        lv_label_set_text(ct1, "AKTUELLE IST-TEMPERATUREN");
        lv_obj_set_style_text_color(ct1, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(ct1, &lv_font_montserrat_14, 0);

        lv_obj_t* l1 = lv_label_create(c_mid_l);
        lv_label_set_text(l1, "RAUM IST");
        lv_obj_set_style_text_color(l1, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(l1, &lv_font_montserrat_14, 0);
        lv_obj_align(l1, LV_ALIGN_TOP_LEFT, 68, 58);

        lbl_r_ist = lv_label_create(c_mid_l);
        lv_label_set_text(lbl_r_ist, "--.- °C");
        lv_obj_set_style_text_color(lbl_r_ist, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_r_ist, &lv_font_montserrat_36, 0);
        lv_obj_align(lbl_r_ist, LV_ALIGN_TOP_LEFT, 36, 92);

        lv_obj_t* l2 = lv_label_create(c_mid_l);
        lv_label_set_text(l2, "WASSER IST");
        lv_obj_set_style_text_color(l2, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(l2, &lv_font_montserrat_14, 0);
        lv_obj_align(l2, LV_ALIGN_TOP_RIGHT, -62, 58);

        lbl_w_ist = lv_label_create(c_mid_l);
        lv_label_set_text(lbl_w_ist, "--.- °C");
        lv_obj_set_style_text_color(lbl_w_ist, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_w_ist, &lv_font_montserrat_36, 0);
        lv_obj_align(lbl_w_ist, LV_ALIGN_TOP_RIGHT, -36, 92);

        lv_obj_t* c_bot_l = DisplayTheme::create_box(parent, 490, 52, 8);
        lv_obj_align(c_bot_l, LV_ALIGN_TOP_LEFT, 14, 442);
        lbl_lin1 = lv_label_create(c_bot_l);
        lv_label_set_text(lbl_lin1, "ESP-NOW: GETRENNT");
        lv_obj_set_style_text_color(lbl_lin1, lv_color_hex(DisplayTheme::COL_RED), 0);
        lv_obj_set_style_text_font(lbl_lin1, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_lin1, LV_ALIGN_LEFT_MID, 4, 0);

        lbl_err1 = lv_label_create(c_bot_l);
        lv_label_set_text(lbl_err1, "STATUS: OK");
        lv_obj_set_style_text_color(lbl_err1, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        lv_obj_set_style_text_font(lbl_err1, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_err1, LV_ALIGN_RIGHT_MID, -4, 0);

        lv_obj_t* c_top_r = DisplayTheme::create_box(parent, 490, 96, 10);
        lv_obj_align(c_top_r, LV_ALIGN_TOP_RIGHT, -14, 60);
        btn_main = DisplayTheme::create_btn(c_top_r, "TRUMA HAUPTSCHALTER: AUS", 468, 70, &lv_font_montserrat_16,
                                            on_main_cb, nullptr, DisplayTheme::COL_RED_BG);
        lv_obj_align(btn_main, LV_ALIGN_CENTER, 0, 0);

        lv_obj_t* c_mid_r = DisplayTheme::create_box(parent, 490, 214, 10);
        lv_obj_align(c_mid_r, LV_ALIGN_TOP_RIGHT, -14, 166);
        lv_obj_t* ct2 = lv_label_create(c_mid_r);
        lv_label_set_text(ct2, "RAUM SOLL-TEMPERATUR");
        lv_obj_set_style_text_color(ct2, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(ct2, &lv_font_montserrat_14, 0);

        lv_obj_t* bm = DisplayTheme::create_btn(c_mid_r, "-", 96, 56, &lv_font_montserrat_28,
                                                on_step_cb, reinterpret_cast<void*>(-1));
        lv_obj_align(bm, LV_ALIGN_TOP_LEFT, 4, 38);

        lbl_r_soll = lv_label_create(c_mid_r);
        lv_label_set_text(lbl_r_soll, "AUS");
        lv_obj_set_style_text_color(lbl_r_soll, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_r_soll, &lv_font_montserrat_28, 0);
        lv_obj_align(lbl_r_soll, LV_ALIGN_TOP_MID, 0, 50);

        lv_obj_t* bp = DisplayTheme::create_btn(c_mid_r, "+", 96, 56, &lv_font_montserrat_28,
                                                on_step_cb, reinterpret_cast<void*>(1));
        lv_obj_align(bp, LV_ALIGN_TOP_RIGHT, -4, 38);

        btn_heiz = DisplayTheme::create_btn(c_mid_r, "HEIZUNG IST AUS", 468, 52, &lv_font_montserrat_16,
                                            on_heiz_cb, nullptr, DisplayTheme::COL_RED_BG);
        lv_obj_align(btn_heiz, LV_ALIGN_BOTTOM_MID, 0, -4);

        lv_obj_t* c_bot_r = DisplayTheme::create_box(parent, 490, 104, 10);
        lv_obj_align(c_bot_r, LV_ALIGN_TOP_RIGHT, -14, 390);
        lv_obj_t* ct3 = lv_label_create(c_bot_r);
        lv_label_set_text(ct3, "UMLUFT-GEBLAESE (GASBETRIEB)");
        lv_obj_set_style_text_color(ct3, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(ct3, &lv_font_montserrat_14, 0);

        const char* fn[4] = {"AUS", "ECO", "HIGH", "BOOST"};
        for (int i = 0; i < 4; i++) {
            btn_fan[i] = DisplayTheme::create_btn(c_bot_r, fn[i], 110, 52, &lv_font_montserrat_16,
                                                  on_fan_cb, reinterpret_cast<void*>((intptr_t)i), DisplayTheme::COL_BG_OPT);
            lv_obj_align(btn_fan[i], LV_ALIGN_BOTTOM_LEFT, i * 119, 0);
        }
    }

    static void build_wasser(lv_obj_t* parent) {
        make_header(parent, "TRUMA - WARMWASSER", &lbl_lin2);

        lv_obj_t* c_w1 = DisplayTheme::create_box(parent, 490, 260, 10);
        lv_obj_align(c_w1, LV_ALIGN_TOP_LEFT, 14, 60);
        lv_obj_t* wt1 = lv_label_create(c_w1);
        lv_label_set_text(wt1, "WASSERTEMPERATUR AKTUELL");
        lv_obj_set_style_text_color(wt1, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(wt1, &lv_font_montserrat_14, 0);

        lbl_w2_ist = lv_label_create(c_w1);
        lv_label_set_text(lbl_w2_ist, "--.- °C");
        lv_obj_set_style_text_color(lbl_w2_ist, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(lbl_w2_ist, &lv_font_montserrat_48, 0);
        lv_obj_center(lbl_w2_ist);

        lv_obj_t* c_w2 = DisplayTheme::create_box(parent, 490, 164, 10);
        lv_obj_align(c_w2, LV_ALIGN_TOP_LEFT, 14, 330);
        lv_obj_t* wt2 = lv_label_create(c_w2);
        lv_label_set_text(wt2, "HINWEIS BETRIEBSART");
        lv_obj_set_style_text_color(wt2, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(wt2, &lv_font_montserrat_14, 0);
        lv_obj_t* wp = lv_label_create(c_w2);
        lv_label_set_text(wp, "Im Modus BOOST wird das Wasser vorrangig aufgeheizt (Raumheizung pausiert bis zu 40 Min.).");
        lv_obj_set_style_text_color(wp, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(wp, &lv_font_montserrat_14, 0);
        lv_obj_set_width(wp, 460);
        lv_obj_align(wp, LV_ALIGN_TOP_LEFT, 0, 32);

        lv_obj_t* c_wr = DisplayTheme::create_box(parent, 490, 434, 10);
        lv_obj_align(c_wr, LV_ALIGN_TOP_RIGHT, -14, 60);
        lv_obj_t* wrt = lv_label_create(c_wr);
        lv_label_set_text(wrt, "WARMWASSER BETRIEBSMODUS");
        lv_obj_set_style_text_color(wrt, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(wrt, &lv_font_montserrat_14, 0);

        const char* wn[4] = {"AUS", "ECO\n(40 °C)", "HIGH\n(60 °C)", "BOOST\n(80 °C)"};
        for (int i = 0; i < 4; i++) {
            btn_water[i] = DisplayTheme::create_btn(c_wr, wn[i], 226, 175, &lv_font_montserrat_18,
                                                    on_water_cb, reinterpret_cast<void*>((intptr_t)i), DisplayTheme::COL_BG_OPT);
            lv_obj_align(btn_water[i], LV_ALIGN_TOP_LEFT, (i % 2) * 240, 38 + (i / 2) * 188);
        }
    }

    static void update() {
        if (!lbl_net1) return;
        bool on = false;
        WoMoModulData d = EspNowMaster::get_truma_data(on);

        lv_label_set_text(lbl_net1, on ? "TRUMA-SLAVE: ONLINE" : "TRUMA-SLAVE: OFFLINE");
        lv_obj_set_style_text_color(lbl_net1, lv_color_hex(on ? DisplayTheme::COL_GREEN : DisplayTheme::COL_RED), 0);

        const char* ltxt = on ? "ESP-NOW: OK" : "ESP-NOW: GETRENNT";
        uint32_t lcol = on ? DisplayTheme::COL_GREEN : DisplayTheme::COL_RED;
        if (lbl_lin1) { lv_label_set_text(lbl_lin1, ltxt); lv_obj_set_style_text_color(lbl_lin1, lv_color_hex(lcol), 0); }
        if (lbl_lin2) { lv_label_set_text(lbl_lin2, ltxt); lv_obj_set_style_text_color(lbl_lin2, lv_color_hex(lcol), 0); }

        DisplayTheme::set_btn_state(btn_main, d.schalter[0], true);
        set_btn_txt(btn_main, d.schalter[0] ? "TRUMA HAUPTSCHALTER IST EIN" : "TRUMA HAUPTSCHALTER IST AUS");

        DisplayTheme::set_btn_state(btn_abw, d.schalter[1], false);
        set_btn_txt(btn_abw, d.schalter[1] ? "ABWESEND IST: EIN" : "ABWESEND: AUS");

        DisplayTheme::set_btn_state(btn_bst, d.schalter[2], false);
        set_btn_txt(btn_bst, d.schalter[2] ? "HEIZ-BOOST IST: EIN" : "HEIZ-BOOST: AUS");

        char b1[24], b2[24];
        snprintf(b1, sizeof(b1), on ? "%.1f °C" : "--.- °C", d.ist_werte[0]);
        snprintf(b2, sizeof(b2), on ? "%.1f °C" : "--.- °C", d.ist_werte[1]);
        lv_label_set_text(lbl_r_ist, b1);
        lv_label_set_text(lbl_w_ist, b2);
        if (lbl_w2_ist) lv_label_set_text(lbl_w2_ist, b2);

        if (d.soll_werte[0] >= 5.0f) s_last_soll = d.soll_werte[0];
        char sb[40];
        if (d.schalter[0] && d.soll_werte[0] >= 5.0f) {
            snprintf(sb, sizeof(sb), "%.1f °C", d.soll_werte[0]);
            lv_label_set_text(lbl_r_soll, sb);
            DisplayTheme::set_btn_state(btn_heiz, true, false);
            set_btn_txt(btn_heiz, "HEIZUNG IST EIN");
        } else {
            lv_label_set_text(lbl_r_soll, "AUS");
            DisplayTheme::set_btn_state(btn_heiz, false, true);
            snprintf(sb, sizeof(sb), "HEIZUNG IST AUS (%.1f °C)", s_last_soll);
            set_btn_txt(btn_heiz, sb);
        }

        for (int i = 0; i < 4; i++) {
            DisplayTheme::set_btn_state(btn_fan[i], d.schalter[0] && (d.betriebs_modi[1] == i), false);
            DisplayTheme::set_btn_state(btn_water[i], d.schalter[0] && (d.betriebs_modi[0] == i), false);
        }
    }
};

#endif
#endif // DISPLAY_TRUMA_VIEW_HPP







