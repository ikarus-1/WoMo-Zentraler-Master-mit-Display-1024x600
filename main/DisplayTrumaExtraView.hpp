// ======================================================================================
// SYSTEM: LVGL 9 TRUMA SEITEN 3-6 (NACHT, TIMER, SYSTEM 1+2) (DisplayTrumaExtraView.hpp)
// ======================================================================================
#ifndef DISPLAY_TRUMA_EXTRA_VIEW_HPP
#define DISPLAY_TRUMA_EXTRA_VIEW_HPP

#if CONFIG_IDF_TARGET_ESP32P4
#include "lvgl.h"
#include "DisplayTheme.hpp"
#include "EspNowMaster.hpp"
#include "WLANManager.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

class DisplayTrumaExtraView {
private:
    // Nachtabsenkung
    static inline bool n_aktiv = false;
    static inline int n_sh = 22, n_sm = 0, n_eh = 7, n_em = 0;
    static inline float n_temp = 16.0f;
    static inline lv_obj_t* btn_nacht = nullptr;
    static inline lv_obj_t* lbl_n_start = nullptr;
    static inline lv_obj_t* lbl_n_ende = nullptr;
    static inline lv_obj_t* lbl_n_temp = nullptr;

    // Timer
    static inline bool t_aktiv = false;
    static inline int t_sh = 6, t_sm = 30, t_eh = 8, t_em = 30, t_fm = 1, t_wm = 1;
    static inline float t_temp = 21.0f;
    static inline lv_obj_t* btn_timer = nullptr;
    static inline lv_obj_t* lbl_t_start = nullptr;
    static inline lv_obj_t* lbl_t_stop = nullptr;
    static inline lv_obj_t* lbl_t_temp = nullptr;
    static inline lv_obj_t* btn_tfm[3] = {};
    static inline lv_obj_t* btn_twm[4] = {};

    // System 1 & 2
    static inline lv_obj_t* lbl_s1_lin = nullptr;
    static inline lv_obj_t* box_s1_err = nullptr;
    static inline lv_obj_t* lbl_s1_err = nullptr;
    static inline lv_obj_t* lbl_s1_lintxt = nullptr;
    static inline lv_obj_t* lbl_s1_ssid = nullptr;
    static inline lv_obj_t* lbl_s1_ip = nullptr;
    static inline lv_obj_t* lbl_s1_clock = nullptr;

    static inline float c_abw_t = 15.0f, c_bst_t = 25.0f;
    static inline int c_bst_m = 30;
    static inline lv_obj_t* lbl_s2_abw = nullptr;
    static inline lv_obj_t* lbl_s2_bst = nullptr;
    static inline lv_obj_t* lbl_s2_min = nullptr;
    static inline lv_obj_t* btn_s2_tst = nullptr;

    static void set_txt(lv_obj_t* btn, const char* txt) {
        if (!btn) return;
        lv_obj_t* l = lv_obj_get_child(btn, 0);
        if (l) lv_label_set_text(l, txt);
    }

    static lv_obj_t* make_hdr(lv_obj_t* parent, const char* title, const char* right_init, lv_obj_t** r_out = nullptr) {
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
        lv_label_set_text(t, title);
        lv_obj_set_style_text_color(t, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(t, &lv_font_montserrat_18, 0);
        lv_obj_align(t, LV_ALIGN_LEFT_MID, 2, -2);

        lv_obj_t* r = lv_label_create(hdr);
        lv_label_set_text(r, right_init);
        lv_obj_set_style_text_color(r, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        lv_obj_set_style_text_font(r, &lv_font_montserrat_16, 0);
        lv_obj_align(r, LV_ALIGN_RIGHT_MID, -4, -2);
        if (r_out) *r_out = r;
        return hdr;
    }

    static void sync_nacht() {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d,%d,%d,%d,%d,%.1f", n_aktiv ? 1 : 0, n_sh, n_sm, n_eh, n_em, n_temp);
        EspNowMaster::send_truma_command("NACHT_CFG", buf);
    }

    static void sync_timer() {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d,%d,%d,%d,%d,%.1f,%d,%d", t_aktiv ? 1 : 0, t_sh, t_sm, t_eh, t_em, t_temp, t_fm, t_wm);
        EspNowMaster::send_truma_command("TIMER_CFG", buf);
    }

    static void on_nacht_tog(lv_event_t* e) { (void)e; n_aktiv = !n_aktiv; sync_nacht(); }
    static void on_nacht_time(lv_event_t* e) {
        int code = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        int delta = (code % 100);
        if (code / 100 == 1) { int m = (n_sh * 60 + n_sm + delta + 1440) % 1440; n_sh = m / 60; n_sm = m % 60; }
        else { int m = (n_eh * 60 + n_em + delta + 1440) % 1440; n_eh = m / 60; n_em = m % 60; }
        sync_nacht();
    }
    static void on_nacht_temp(lv_event_t* e) {
        int d = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        n_temp += d; if (n_temp < 5.0f) n_temp = 5.0f; if (n_temp > 25.0f) n_temp = 25.0f;
        sync_nacht();
    }

    static void on_timer_tog(lv_event_t* e) { (void)e; t_aktiv = !t_aktiv; sync_timer(); }
    static void on_timer_time(lv_event_t* e) {
        int code = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        int delta = (code % 100);
        if (code / 100 == 1) { int m = (t_sh * 60 + t_sm + delta + 1440) % 1440; t_sh = m / 60; t_sm = m % 60; }
        else { int m = (t_eh * 60 + t_em + delta + 1440) % 1440; t_eh = m / 60; t_em = m % 60; }
        sync_timer();
    }
    static void on_timer_temp(lv_event_t* e) {
        int d = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        t_temp += d; if (t_temp < 5.0f) t_temp = 5.0f; if (t_temp > 30.0f) t_temp = 30.0f;
        sync_timer();
    }
    static void on_tfm(lv_event_t* e) { t_fm = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e)); sync_timer(); }
    static void on_twm(lv_event_t* e) { t_wm = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e)); sync_timer(); }
    static void on_simple_cmd(lv_event_t* e) {
        const char* cmd = static_cast<const char*>(lv_event_get_user_data(e));
        if (cmd) EspNowMaster::send_truma_command(cmd, "1");
    }
    static void on_tst_tog(lv_event_t* e) {
        (void)e; bool on = false; WoMoModulData d = EspNowMaster::get_truma_data(on);
        EspNowMaster::send_truma_command("TEST_MODE", d.schalter[3] ? "0" : "1");
    }
    static void on_comfort_step(lv_event_t* e) {
        int code = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        char b[16];
        if (code / 100 == 1) {
            c_abw_t += (code % 100); if (c_abw_t < 5.0f) c_abw_t = 5.0f; if (c_abw_t > 22.0f) c_abw_t = 22.0f;
            snprintf(b, sizeof(b), "%.1f", c_abw_t); EspNowMaster::send_truma_command("ABW_TEMP", b);
        } else if (code / 100 == 2) {
            c_bst_t += (code % 100); if (c_bst_t < 18.0f) c_bst_t = 18.0f; if (c_bst_t > 30.0f) c_bst_t = 30.0f;
            snprintf(b, sizeof(b), "%.1f", c_bst_t); EspNowMaster::send_truma_command("BST_TEMP", b);
        } else {
            c_bst_m += (code % 100); if (c_bst_m < 5) c_bst_m = 5; if (c_bst_m > 60) c_bst_m = 60;
            snprintf(b, sizeof(b), "%d", c_bst_m); EspNowMaster::send_truma_command("BST_MIN", b);
        }
    }
public:
    static void build_nacht(lv_obj_t* p) {
        make_hdr(p, "AUTOM. NACHTABSENKUNG", "NVS-FLASH");
        lv_obj_t* c1 = DisplayTheme::create_box(p, 490, 96, 10); lv_obj_align(c1, LV_ALIGN_TOP_LEFT, 14, 60);
        btn_nacht = DisplayTheme::create_btn(c1, "NACHTABSENKUNG: AUS", 468, 66, &lv_font_montserrat_16, on_nacht_tog);
        lv_obj_align(btn_nacht, LV_ALIGN_CENTER, 0, 0);

        lv_obj_t* c2 = DisplayTheme::create_box(p, 490, 328, 10); lv_obj_align(c2, LV_ALIGN_TOP_LEFT, 14, 166);
        lv_obj_t* t2 = lv_label_create(c2); lv_label_set_text(t2, "STARTZEIT & ENDZEIT (TAGMODUS 21 °C)");
        lv_obj_set_style_text_color(t2, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(t2, &lv_font_montserrat_14, 0);

        lv_obj_t* l_s = lv_label_create(c2); lv_label_set_text(l_s, "START (ABENDS)");
        lv_obj_set_style_text_color(l_s, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(l_s, &lv_font_montserrat_14, 0);
        lv_obj_align(l_s, LV_ALIGN_TOP_LEFT, 48, 56);
        lv_obj_align(DisplayTheme::create_btn(c2, "-", 58, 56, &lv_font_montserrat_24, on_nacht_time, reinterpret_cast<void*>(100 - 15)), LV_ALIGN_TOP_LEFT, 6, 86);
        lbl_n_start = lv_label_create(c2); lv_label_set_text(lbl_n_start, "22:00");
        lv_obj_set_style_text_color(lbl_n_start, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_n_start, &lv_font_montserrat_24, 0);
        lv_obj_align(lbl_n_start, LV_ALIGN_TOP_LEFT, 82, 100);
        lv_obj_align(DisplayTheme::create_btn(c2, "+", 58, 56, &lv_font_montserrat_24, on_nacht_time, reinterpret_cast<void*>(100 + 15)), LV_ALIGN_TOP_LEFT, 166, 86);

        lv_obj_t* l_e = lv_label_create(c2); lv_label_set_text(l_e, "ENDE (MORGENS)");
        lv_obj_set_style_text_color(l_e, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(l_e, &lv_font_montserrat_14, 0);
        lv_obj_align(l_e, LV_ALIGN_TOP_RIGHT, -38, 56);
        lv_obj_align(DisplayTheme::create_btn(c2, "-", 58, 56, &lv_font_montserrat_24, on_nacht_time, reinterpret_cast<void*>(200 - 15)), LV_ALIGN_TOP_RIGHT, -166, 86);
        lbl_n_ende = lv_label_create(c2); lv_label_set_text(lbl_n_ende, "07:00");
        lv_obj_set_style_text_color(lbl_n_ende, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_n_ende, &lv_font_montserrat_24, 0);
        lv_obj_align(lbl_n_ende, LV_ALIGN_TOP_RIGHT, -82, 100);
        lv_obj_align(DisplayTheme::create_btn(c2, "+", 58, 56, &lv_font_montserrat_24, on_nacht_time, reinterpret_cast<void*>(200 + 15)), LV_ALIGN_TOP_RIGHT, -6, 86);

        lv_obj_t* c3 = DisplayTheme::create_box(p, 490, 296, 10); lv_obj_align(c3, LV_ALIGN_TOP_RIGHT, -14, 60);
        lv_obj_t* t3 = lv_label_create(c3); lv_label_set_text(t3, "ZIEL-TEMPERATUR NACHTS (GEBLAESE ECO)");
        lv_obj_set_style_text_color(t3, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(t3, &lv_font_montserrat_14, 0);
        lv_obj_align(DisplayTheme::create_btn(c3, "-", 96, 58, &lv_font_montserrat_28, on_nacht_temp, reinterpret_cast<void*>(-1)), LV_ALIGN_LEFT_MID, 10, 12);
        lbl_n_temp = lv_label_create(c3); lv_label_set_text(lbl_n_temp, "16.0 °C");
        lv_obj_set_style_text_color(lbl_n_temp, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_n_temp, &lv_font_montserrat_36, 0);
        lv_obj_align(lbl_n_temp, LV_ALIGN_CENTER, 0, 12);
        lv_obj_align(DisplayTheme::create_btn(c3, "+", 96, 58, &lv_font_montserrat_28, on_nacht_temp, reinterpret_cast<void*>(1)), LV_ALIGN_RIGHT_MID, -10, 12);

        lv_obj_t* c4 = DisplayTheme::create_box(p, 490, 128, 10); lv_obj_align(c4, LV_ALIGN_TOP_RIGHT, -14, 366);
        lv_obj_t* wp = lv_label_create(c4);
        lv_label_set_text(wp, "Zur Startzeit wird auf die Nachttemperatur abgesenkt. Zur Endzeit erfolgt automatisch die Rueckschaltung auf 21.0 °C.");
        lv_obj_set_style_text_color(wp, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(wp, &lv_font_montserrat_14, 0);
        lv_obj_set_width(wp, 464); lv_obj_center(wp);
    }

    static void build_timer(lv_obj_t* p) {
        make_hdr(p, "TRUMA - ZEITSCHALTUHR", "NVS-FLASH");
        lv_obj_t* c1 = DisplayTheme::create_box(p, 490, 96, 10); lv_obj_align(c1, LV_ALIGN_TOP_LEFT, 14, 60);
        btn_timer = DisplayTheme::create_btn(c1, "TIMER: AUS", 468, 66, &lv_font_montserrat_16, on_timer_tog);
        lv_obj_align(btn_timer, LV_ALIGN_CENTER, 0, 0);

        lv_obj_t* c2 = DisplayTheme::create_box(p, 490, 328, 10); lv_obj_align(c2, LV_ALIGN_TOP_LEFT, 14, 166);
        lv_obj_t* t2 = lv_label_create(c2); lv_label_set_text(t2, "STARTZEIT & STOPPZEIT");
        lv_obj_set_style_text_color(t2, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(t2, &lv_font_montserrat_14, 0);
        lv_obj_align(DisplayTheme::create_btn(c2, "-", 58, 56, &lv_font_montserrat_24, on_timer_time, reinterpret_cast<void*>(100 - 15)), LV_ALIGN_TOP_LEFT, 6, 86);
        lbl_t_start = lv_label_create(c2); lv_label_set_text(lbl_t_start, "06:30");
        lv_obj_set_style_text_color(lbl_t_start, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_t_start, &lv_font_montserrat_24, 0);
        lv_obj_align(lbl_t_start, LV_ALIGN_TOP_LEFT, 82, 100);
        lv_obj_align(DisplayTheme::create_btn(c2, "+", 58, 56, &lv_font_montserrat_24, on_timer_time, reinterpret_cast<void*>(100 + 15)), LV_ALIGN_TOP_LEFT, 166, 86);

        lv_obj_align(DisplayTheme::create_btn(c2, "-", 58, 56, &lv_font_montserrat_24, on_timer_time, reinterpret_cast<void*>(200 - 15)), LV_ALIGN_TOP_RIGHT, -166, 86);
        lbl_t_stop = lv_label_create(c2); lv_label_set_text(lbl_t_stop, "08:30");
        lv_obj_set_style_text_color(lbl_t_stop, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_t_stop, &lv_font_montserrat_24, 0);
        lv_obj_align(lbl_t_stop, LV_ALIGN_TOP_RIGHT, -82, 100);
        lv_obj_align(DisplayTheme::create_btn(c2, "+", 58, 56, &lv_font_montserrat_24, on_timer_time, reinterpret_cast<void*>(200 + 15)), LV_ALIGN_TOP_RIGHT, -6, 86);

        lv_obj_t* cr1 = DisplayTheme::create_box(p, 490, 136, 10); lv_obj_align(cr1, LV_ALIGN_TOP_RIGHT, -14, 60);
        lv_obj_t* tr1 = lv_label_create(cr1); lv_label_set_text(tr1, "TIMER RAUMTEMPERATUR");
        lv_obj_set_style_text_color(tr1, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(tr1, &lv_font_montserrat_14, 0);
        lv_obj_align(DisplayTheme::create_btn(cr1, "-", 90, 50, &lv_font_montserrat_24, on_timer_temp, reinterpret_cast<void*>(-1)), LV_ALIGN_BOTTOM_LEFT, 6, -6);
        lbl_t_temp = lv_label_create(cr1); lv_label_set_text(lbl_t_temp, "21.0 °C");
        lv_obj_set_style_text_color(lbl_t_temp, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_t_temp, &lv_font_montserrat_28, 0);
        lv_obj_align(lbl_t_temp, LV_ALIGN_BOTTOM_MID, 0, -14);
        lv_obj_align(DisplayTheme::create_btn(cr1, "+", 90, 50, &lv_font_montserrat_24, on_timer_temp, reinterpret_cast<void*>(1)), LV_ALIGN_BOTTOM_RIGHT, -6, -6);

        lv_obj_t* cr2 = DisplayTheme::create_box(p, 490, 138, 10); lv_obj_align(cr2, LV_ALIGN_TOP_RIGHT, -14, 206);
        lv_obj_t* tr2 = lv_label_create(cr2); lv_label_set_text(tr2, "TIMER HEIZMODUS (GEBLAESE)");
        lv_obj_set_style_text_color(tr2, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(tr2, &lv_font_montserrat_14, 0);
        const char* fn[3] = {"ECO", "HIGH", "BOOST"};
        for (int i = 0; i < 3; i++) {
            btn_tfm[i] = DisplayTheme::create_btn(cr2, fn[i], 148, 56, &lv_font_montserrat_16, on_tfm, reinterpret_cast<void*>((intptr_t)(i + 1)), DisplayTheme::COL_BG_OPT);
            lv_obj_align(btn_tfm[i], LV_ALIGN_BOTTOM_LEFT, i * 160, -4);
        }

        lv_obj_t* cr3 = DisplayTheme::create_box(p, 490, 140, 10); lv_obj_align(cr3, LV_ALIGN_TOP_RIGHT, -14, 354);
        lv_obj_t* tr3 = lv_label_create(cr3); lv_label_set_text(tr3, "TIMER WARMWASSER-MODUS");
        lv_obj_set_style_text_color(tr3, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(tr3, &lv_font_montserrat_14, 0);
        const char* wn[4] = {"OFF", "ECO", "HIGH", "BOOST"};
        for (int i = 0; i < 4; i++) {
            btn_twm[i] = DisplayTheme::create_btn(cr3, wn[i], 110, 56, &lv_font_montserrat_16, on_twm, reinterpret_cast<void*>((intptr_t)i), DisplayTheme::COL_BG_OPT);
            lv_obj_align(btn_twm[i], LV_ALIGN_BOTTOM_LEFT, i * 119, -4);
        }
    }
    static void build_sys1(lv_obj_t* p) {
        make_hdr(p, "TRUMA SYSTEM 1 - DIAGNOSE", "ESP-NOW", &lbl_s1_lin);

        lv_obj_t* c1 = DisplayTheme::create_box(p, 490, 148, 10); lv_obj_align(c1, LV_ALIGN_TOP_LEFT, 14, 60);
        lv_obj_t* t1 = lv_label_create(c1); lv_label_set_text(t1, "TRUMA FEHLERSTATUS");
        lv_obj_set_style_text_color(t1, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(t1, &lv_font_montserrat_14, 0);

        box_s1_err = DisplayTheme::create_box(c1, 468, 44, 4);
        lv_obj_set_style_bg_color(box_s1_err, lv_color_hex(0x003300), 0);
        lv_obj_set_style_border_color(box_s1_err, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        lv_obj_align(box_s1_err, LV_ALIGN_TOP_MID, 0, 30);
        lbl_s1_err = lv_label_create(box_s1_err); lv_label_set_text(lbl_s1_err, "Kein Fehler (Code 0)");
        lv_obj_set_style_text_color(lbl_s1_err, lv_color_hex(DisplayTheme::COL_GREEN), 0); lv_obj_set_style_text_font(lbl_s1_err, &lv_font_montserrat_16, 0);
        lv_obj_center(lbl_s1_err);

        lbl_s1_lintxt = lv_label_create(c1); lv_label_set_text(lbl_s1_lintxt, "Slave / LIN: Warte auf CP Plus...");
        lv_obj_set_style_text_color(lbl_s1_lintxt, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_s1_lintxt, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_s1_lintxt, LV_ALIGN_BOTTOM_LEFT, 4, -4);

        lv_obj_t* c2 = DisplayTheme::create_box(p, 490, 126, 10); lv_obj_align(c2, LV_ALIGN_TOP_LEFT, 14, 218);
        lv_obj_t* t2 = lv_label_create(c2); lv_label_set_text(t2, "HARDWARE-KONFIGURATION");
        lv_obj_set_style_text_color(t2, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(t2, &lv_font_montserrat_14, 0);
        lv_obj_t* hw = lv_label_create(c2); lv_label_set_text(hw, "Slave-MCU: ESP32-S3 / Testbett\nLIN UART2: RX GPIO 16 | TX GPIO 17 (8N2)");
        lv_obj_set_style_text_color(hw, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(hw, &lv_font_montserrat_14, 0);
        lv_obj_align(hw, LV_ALIGN_BOTTOM_LEFT, 4, -8);

        lv_obj_t* c3 = DisplayTheme::create_box(p, 490, 140, 10); lv_obj_align(c3, LV_ALIGN_TOP_LEFT, 14, 354);
        lv_obj_t* t3 = lv_label_create(c3); lv_label_set_text(t3, "ESP-NOW & MASTER-LINK");
        lv_obj_set_style_text_color(t3, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(t3, &lv_font_montserrat_14, 0);
        lbl_s1_ssid = lv_label_create(c3); lv_label_set_text(lbl_s1_ssid, "Master-WLAN: --");
        lv_obj_set_style_text_color(lbl_s1_ssid, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_s1_ssid, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_s1_ssid, LV_ALIGN_TOP_LEFT, 4, 42);
        lbl_s1_ip = lv_label_create(c3); lv_label_set_text(lbl_s1_ip, "Slave-IP: 0.0.0.0");
        lv_obj_set_style_text_color(lbl_s1_ip, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_s1_ip, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_s1_ip, LV_ALIGN_BOTTOM_LEFT, 4, -10);

        lv_obj_t* cr = DisplayTheme::create_box(p, 490, 434, 10); lv_obj_align(cr, LV_ALIGN_TOP_RIGHT, -14, 60);
        lv_obj_t* tr = lv_label_create(cr); lv_label_set_text(tr, "SYSTEMZEIT (MASTER SYNC)");
        lv_obj_set_style_text_color(tr, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(tr, &lv_font_montserrat_14, 0);
        lbl_s1_clock = lv_label_create(cr); lv_label_set_text(lbl_s1_clock, "00:00:00");
        lv_obj_set_style_text_color(lbl_s1_clock, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(lbl_s1_clock, &lv_font_montserrat_48, 0);
        lv_obj_align(lbl_s1_clock, LV_ALIGN_CENTER, 0, -24);
        lv_obj_t* bsync = DisplayTheme::create_btn(cr, "UHRZEIT JETZT AN CP PLUS SENDEN", 468, 62, &lv_font_montserrat_16,
                                                   on_simple_cmd, const_cast<char*>("sync_clock"));
        lv_obj_align(bsync, LV_ALIGN_BOTTOM_MID, 0, -8);
    }

    static void build_sys2(lv_obj_t* p) {
        make_hdr(p, "TRUMA SYSTEM 2 - EINSTELLUNGEN", "REV 01.01");

        auto make_step_card = [&](int y, const char* title, int grp, int step, lv_obj_t** out_lbl) {
            lv_obj_t* c = DisplayTheme::create_box(p, 490, 102, 8); lv_obj_align(c, LV_ALIGN_TOP_LEFT, 14, y);
            lv_obj_t* t = lv_label_create(c); lv_label_set_text(t, title);
            lv_obj_set_style_text_color(t, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0); lv_obj_set_style_text_font(t, &lv_font_montserrat_14, 0);
            lv_obj_align(DisplayTheme::create_btn(c, "-", 90, 46, &lv_font_montserrat_24, on_comfort_step, reinterpret_cast<void*>((intptr_t)(grp * 100 - step))), LV_ALIGN_BOTTOM_LEFT, 4, -2);
            *out_lbl = lv_label_create(c); lv_label_set_text(*out_lbl, "--");
            lv_obj_set_style_text_color(*out_lbl, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0); lv_obj_set_style_text_font(*out_lbl, &lv_font_montserrat_24, 0);
            lv_obj_align(*out_lbl, LV_ALIGN_BOTTOM_MID, 0, -10);
            lv_obj_align(DisplayTheme::create_btn(c, "+", 90, 46, &lv_font_montserrat_24, on_comfort_step, reinterpret_cast<void*>((intptr_t)(grp * 100 + step))), LV_ALIGN_BOTTOM_RIGHT, -4, -2);
        };
        make_step_card(60,  "ABWESENHEITS-TEMPERATUR", 1, 1, &lbl_s2_abw);
        make_step_card(170, "HEIZ-BOOST TEMPERATUR",   2, 1, &lbl_s2_bst);
        make_step_card(280, "HEIZ-BOOST DAUER (MIN.)",  3, 5, &lbl_s2_min);

        lv_obj_t* r1 = DisplayTheme::create_box(p, 490, 102, 8); lv_obj_align(r1, LV_ALIGN_TOP_RIGHT, -14, 60);
        lv_obj_align(DisplayTheme::create_btn(r1, "TELEGRAM SAMMELTEST SENDEN", 468, 52, &lv_font_montserrat_16, on_simple_cmd, const_cast<char*>("tg_test")), LV_ALIGN_CENTER, 0, 0);

        lv_obj_t* r2 = DisplayTheme::create_box(p, 490, 102, 8); lv_obj_align(r2, LV_ALIGN_TOP_RIGHT, -14, 170);
        btn_s2_tst = DisplayTheme::create_btn(r2, "TESTBETRIEB (OHNE CP PLUS): AUS", 468, 52, &lv_font_montserrat_16, on_tst_tog);
        lv_obj_align(btn_s2_tst, LV_ALIGN_CENTER, 0, 0);

        lv_obj_t* r3 = DisplayTheme::create_box(p, 490, 102, 8); lv_obj_align(r3, LV_ALIGN_TOP_RIGHT, -14, 280);
        lv_obj_align(DisplayTheme::create_btn(r3, "DEFAULTS AUS CONFIG LADEN", 468, 52, &lv_font_montserrat_16, on_simple_cmd, const_cast<char*>("reset_defaults")), LV_ALIGN_CENTER, 0, 0);

        lv_obj_t* r4 = DisplayTheme::create_box(p, 490, 104, 8); lv_obj_align(r4, LV_ALIGN_TOP_RIGHT, -14, 390);
        lv_obj_align(DisplayTheme::create_btn(r4, "TRUMA-SLAVE NEUSTART AUSLOESEN", 468, 54, &lv_font_montserrat_16, on_simple_cmd, const_cast<char*>("reboot"), DisplayTheme::COL_RED_BG), LV_ALIGN_CENTER, 0, 0);
    }

    static void update(WLANManager* wlan) {
        bool on = false; WoMoModulData d = EspNowMaster::get_truma_data(on);
        char n_buf[64], t_buf[64], c_buf[64], ip_buf[32];
        EspNowMaster::get_truma_extra(n_buf, sizeof(n_buf), t_buf, sizeof(t_buf), c_buf, sizeof(c_buf), ip_buf, sizeof(ip_buf));

        int a1 = 0, sh = 22, sm = 0, eh = 7, em = 0; float nt = 16.0f;
        if (sscanf(n_buf, "%d,%d,%d,%d,%d,%f", &a1, &sh, &sm, &eh, &em, &nt) == 6) {
            n_aktiv = (a1 != 0); n_sh = sh; n_sm = sm; n_eh = eh; n_em = em; n_temp = nt;
        }
        int a2 = 0, tsh = 6, tsm = 30, teh = 8, tem = 30, tfm = 1, twm = 1; float tt = 21.0f;
        if (sscanf(t_buf, "%d,%d,%d,%d,%d,%f,%d,%d", &a2, &tsh, &tsm, &teh, &tem, &tt, &tfm, &twm) == 8) {
            t_aktiv = (a2 != 0); t_sh = tsh; t_sm = tsm; t_eh = teh; t_em = tem; t_temp = tt; t_fm = tfm; t_wm = twm;
        }
        float ca = 15.0f, cb = 25.0f; int cm = 30;
        if (sscanf(c_buf, "%f,%f,%d", &ca, &cb, &cm) == 3) { c_abw_t = ca; c_bst_t = cb; c_bst_m = cm; }

        char b[48];
        if (btn_nacht) { DisplayTheme::set_btn_state(btn_nacht, n_aktiv); set_txt(btn_nacht, n_aktiv ? "NACHTABSENKUNG IST: AKTIV" : "NACHTABSENKUNG IST: AUS"); }
        if (lbl_n_start) { snprintf(b, sizeof(b), "%02d:%02d", n_sh, n_sm); lv_label_set_text(lbl_n_start, b); }
        if (lbl_n_ende)  { snprintf(b, sizeof(b), "%02d:%02d", n_eh, n_em); lv_label_set_text(lbl_n_ende, b); }
        if (lbl_n_temp)  { snprintf(b, sizeof(b), "%.1f °C", n_temp); lv_label_set_text(lbl_n_temp, b); }

        if (btn_timer) { DisplayTheme::set_btn_state(btn_timer, t_aktiv); set_txt(btn_timer, t_aktiv ? "TIMER IST: AKTIV" : "TIMER IST: AUS"); }
        if (lbl_t_start) { snprintf(b, sizeof(b), "%02d:%02d", t_sh, t_sm); lv_label_set_text(lbl_t_start, b); }
        if (lbl_t_stop)  { snprintf(b, sizeof(b), "%02d:%02d", t_eh, t_em); lv_label_set_text(lbl_t_stop, b); }
        if (lbl_t_temp)  { snprintf(b, sizeof(b), "%.1f °C", t_temp); lv_label_set_text(lbl_t_temp, b); }
        for (int i = 0; i < 3; i++) DisplayTheme::set_btn_state(btn_tfm[i], t_fm == (i + 1));
        for (int i = 0; i < 4; i++) DisplayTheme::set_btn_state(btn_twm[i], t_wm == i);

        if (lbl_s1_lin) { lv_label_set_text(lbl_s1_lin, on ? "ESP-NOW: OK" : "ESP-NOW: GETRENNT"); lv_obj_set_style_text_color(lbl_s1_lin, lv_color_hex(on ? DisplayTheme::COL_GREEN : DisplayTheme::COL_RED), 0); }
        if (lbl_s1_err) { lv_label_set_text(lbl_s1_err, d.status_text[0] ? d.status_text : "Kein Fehler (Code 0)"); }
        if (lbl_s1_lintxt) lv_label_set_text(lbl_s1_lintxt, on ? "Slave / LIN: Aktiv (ESP-NOW verbunden)" : "Slave / LIN: Kein Signal vom Slave");
        if (lbl_s1_ssid && wlan) { snprintf(b, sizeof(b), "Master-WLAN: %s", wlan->is_connected() ? wlan->get_active_ssid().c_str() : "AP-MODUS"); lv_label_set_text(lbl_s1_ssid, b); }
        if (lbl_s1_ip) { snprintf(b, sizeof(b), "Slave-IP: %s", ip_buf); lv_label_set_text(lbl_s1_ip, b); }
        if (lbl_s1_clock) {
            time_t now; struct tm ti; time(&now); localtime_r(&now, &ti);
            snprintf(b, sizeof(b), "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);
            lv_label_set_text(lbl_s1_clock, b);
        }

        if (lbl_s2_abw) { snprintf(b, sizeof(b), "%.1f °C", c_abw_t); lv_label_set_text(lbl_s2_abw, b); }
        if (lbl_s2_bst) { snprintf(b, sizeof(b), "%.1f °C", c_bst_t); lv_label_set_text(lbl_s2_bst, b); }
        if (lbl_s2_min) { snprintf(b, sizeof(b), "%d Min.", c_bst_m); lv_label_set_text(lbl_s2_min, b); }
        if (btn_s2_tst) {
            DisplayTheme::set_btn_state(btn_s2_tst, d.schalter[3]);
            set_txt(btn_s2_tst, d.schalter[3] ? "TESTBETRIEB (OHNE CP PLUS): EIN" : "TESTBETRIEB (OHNE CP PLUS): AUS");
        }
    }
};

#endif
#endif // DISPLAY_TRUMA_EXTRA_VIEW_HPP




