// ======================================================================================
// SYSTEM: LVGL 9 ESP-NOW & 1:1 ADMIN-OTA-TABELLE (DisplaySystemViews.hpp) - Rev 02.00
// ======================================================================================
#ifndef DISPLAY_SYSTEM_VIEWS_HPP
#define DISPLAY_SYSTEM_VIEWS_HPP

#if CONFIG_IDF_TARGET_ESP32P4
#include "lvgl.h"
#include "esp_system.h"
#include "esp_ota_ops.h"
#include "DisplayTheme.hpp"
#include "EspNowMaster.hpp"
#include "WLANManager.hpp"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

class DisplaySystemViews {
private:
    static inline lv_obj_t* lbl_espnow_sum = nullptr;
    static inline lv_obj_t* lbl_espnow_meta = nullptr;
    static inline lv_obj_t* row_name[8] = {};
    static inline lv_obj_t* row_hw[8] = {};
    static inline lv_obj_t* row_mac[8] = {};
    static inline lv_obj_t* row_rssi[8] = {};
    static inline lv_obj_t* row_rx[8] = {};
    static inline lv_obj_t* row_stat[8] = {};
    static inline lv_obj_t* lbl_log_lines[6] = {};

    // Admin 1:1 UI Widgets
    static inline char s_pin_buf[8] = "";
    static inline lv_obj_t* btn_pin_box = nullptr;
    static inline lv_obj_t* lbl_pin_disp = nullptr;
    static inline lv_obj_t* pin_modal = nullptr;
    static inline lv_obj_t* lbl_adm_m_ip = nullptr;
    static inline lv_obj_t* lbl_adm_s_ip = nullptr;
    static inline lv_obj_t* lbl_adm_m_file = nullptr;
    static inline lv_obj_t* lbl_adm_s_file = nullptr;
    static inline lv_obj_t* lbl_adm_prog = nullptr;

    static void on_clear_log(lv_event_t* e) { (void)e; EspNowMaster::clear_diag_logs(); }
    static void on_truma_wifi_on(lv_event_t* e) { (void)e; EspNowMaster::send_truma_command("OTA_WIFI", "1"); }
    static void on_truma_wifi_off(lv_event_t* e) { (void)e; EspNowMaster::send_truma_command("OTA_WIFI", "0"); }

    static void update_pin_label() {
        if (!lbl_pin_disp) return;
        size_t len = strlen(s_pin_buf);
        if (len == 0) {
            lv_label_set_text(lbl_pin_disp, "6-stellig");
            lv_obj_set_style_text_color(lbl_pin_disp, lv_color_hex(DisplayTheme::COL_TEXT_MUTED), 0);
        } else {
            char stars[12] = {};
            for (size_t i = 0; i < len && i < 6; i++) stars[i] = '*';
            lv_label_set_text(lbl_pin_disp, stars);
            bool ok = (strcmp(s_pin_buf, ADMIN_OTA_PIN) == 0);
            lv_obj_set_style_text_color(lbl_pin_disp, lv_color_hex(ok ? DisplayTheme::COL_GREEN : DisplayTheme::COL_TEXT_WHITE), 0);
        }
    }

    static void on_open_numpad(lv_event_t* e) { (void)e; if (pin_modal) lv_obj_clear_flag(pin_modal, LV_OBJ_FLAG_HIDDEN); }
    static void on_close_numpad(lv_event_t* e) { (void)e; if (pin_modal) lv_obj_add_flag(pin_modal, LV_OBJ_FLAG_HIDDEN); }

    static void on_numpad_key(lv_event_t* e) {
        int key = (int)reinterpret_cast<intptr_t>(lv_event_get_user_data(e));
        size_t len = strlen(s_pin_buf);
        if (key == -1) {
            s_pin_buf[0] = '\0';
        } else if (key == -2) {
            if (pin_modal) lv_obj_add_flag(pin_modal, LV_OBJ_FLAG_HIDDEN);
        } else if (len < 6) {
            s_pin_buf[len] = (char)('0' + key);
            s_pin_buf[len + 1] = '\0';
            if (len + 1 == 6 && pin_modal) lv_obj_add_flag(pin_modal, LV_OBJ_FLAG_HIDDEN);
        }
        update_pin_label();
    }

    static bool check_pin_valid() {
        if (strcmp(s_pin_buf, ADMIN_OTA_PIN) != 0) {
            if (lbl_adm_prog) {
                lv_label_set_text(lbl_adm_prog, "FEHLER: Bitte zuerst gueltige 6-stellige ADMIN-OTA-PIN eingeben!");
                lv_obj_set_style_text_color(lbl_adm_prog, lv_color_hex(DisplayTheme::COL_RED), 0);
            }
            return false;
        }
        return true;
    }

    static void on_master_flash(lv_event_t* e) {
        (void)e;
        if (!check_pin_valid()) return;

        FILE* f = fopen("/sdcard/master.bin", "rb");
        if (!f) {
            if (lbl_adm_prog) {
                lv_label_set_text(lbl_adm_prog, "Keine /sdcard/master.bin gefunden (Browser-OTA: http://womo.local)");
                lv_obj_set_style_text_color(lbl_adm_prog, lv_color_hex(DisplayTheme::COL_YELLOW), 0);
            }
            return;
        }
        const esp_partition_t* upd = esp_ota_get_next_update_partition(nullptr);
        esp_ota_handle_t h = 0;
        if (!upd || esp_ota_begin(upd, OTA_SIZE_UNKNOWN, &h) != ESP_OK) {
            fclose(f);
            if (lbl_adm_prog) lv_label_set_text(lbl_adm_prog, "FEHLER: OTA-Partition konnte nicht geoeffnet werden!");
            return;
        }
        uint8_t buf[1024];
        size_t r = 0;
        while ((r = fread(buf, 1, sizeof(buf), f)) > 0) {
            esp_ota_write(h, buf, r);
        }
        fclose(f);
        if (esp_ota_end(h) == ESP_OK && esp_ota_set_boot_partition(upd) == ESP_OK) {
            if (lbl_adm_prog) {
                lv_label_set_text(lbl_adm_prog, "MASTER OTA ERFOLGREICH! Starte neu...");
                lv_obj_set_style_text_color(lbl_adm_prog, lv_color_hex(DisplayTheme::COL_GREEN), 0);
            }
            vTaskDelay(pdMS_TO_TICKS(800));
            esp_restart();
        }
    }

    static void on_slave_flash(lv_event_t* e) {
        (void)e;
        if (!check_pin_valid()) return;
        if (lbl_adm_prog) {
            lv_label_set_text(lbl_adm_prog, "PIN OK! Slave-Upload (.bin) ueber Browser http://womo.local -> ADMIN starten.");
            lv_obj_set_style_text_color(lbl_adm_prog, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        }
    }
    static lv_obj_t* make_hdr(lv_obj_t* parent, const char* title, const char* right_txt, lv_obj_t** r_out = nullptr) {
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

        if (right_txt) {
            lv_obj_t* r = lv_label_create(hdr);
            lv_label_set_text(r, right_txt);
            lv_obj_set_style_text_color(r, lv_color_hex(DisplayTheme::COL_GREEN), 0);
            lv_obj_set_style_text_font(r, &lv_font_montserrat_16, 0);
            lv_obj_align(r, LV_ALIGN_RIGHT_MID, -4, -2);
            if (r_out) *r_out = r;
        }
        return hdr;
    }

    static bool extract_str(const char* src, const char* key, char* out, size_t max_len) {
        char pat[32]; snprintf(pat, sizeof(pat), "\"%s\":\"", key);
        const char* p = strstr(src, pat); if (!p) return false;
        p += strlen(pat); const char* e = strchr(p, '"'); if (!e) return false;
        size_t len = (size_t)(e - p); if (len >= max_len) len = max_len - 1;
        memcpy(out, p, len); out[len] = '\0'; return true;
    }
    static int extract_int(const char* src, const char* key, int def_val = 0) {
        char pat[32]; snprintf(pat, sizeof(pat), "\"%s\":", key);
        const char* p = strstr(src, pat); return p ? atoi(p + strlen(pat)) : def_val;
    }
    static bool extract_bool(const char* src, const char* key) {
        char pat[32]; snprintf(pat, sizeof(pat), "\"%s\":true", key);
        return strstr(src, pat) != nullptr;
    }

public:
    static void build_espnow(lv_obj_t* parent) {
        make_hdr(parent, "ESP-NOW VERBINDUNGS- & SYSTEM-MONITOR", "0 AKTIV", &lbl_espnow_sum);
        lv_obj_t* c1 = DisplayTheme::create_box(parent, 992, 248, 8);
        lv_obj_align(c1, LV_ALIGN_TOP_MID, 0, 58);

        const char* cols[6] = {"MODUL / NAME", "HARDWARE-TYP", "MAC-ADRESSE", "RSSI", "RX / TX-ERR", "STATUS"};
        const int col_x[6] = {6, 175, 415, 610, 715, 865};
        for (int c = 0; c < 6; c++) {
            lv_obj_t* th = lv_label_create(c1); lv_label_set_text(th, cols[c]);
            lv_obj_set_style_text_color(th, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
            lv_obj_set_style_text_font(th, &lv_font_montserrat_14, 0);
            lv_obj_align(th, LV_ALIGN_TOP_LEFT, col_x[c], 2);
        }
        for (int r = 0; r < 8; r++) {
            int y = 26 + r * 25;
            auto mk = [&](int x) {
                lv_obj_t* l = lv_label_create(c1); lv_label_set_text(l, "");
                lv_obj_set_style_text_color(l, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
                lv_obj_set_style_text_font(l, &lv_font_montserrat_14, 0);
                lv_obj_align(l, LV_ALIGN_TOP_LEFT, x, y); return l;
            };
            row_name[r] = mk(col_x[0]); row_hw[r] = mk(col_x[1]); row_mac[r] = mk(col_x[2]);
            row_rssi[r] = mk(col_x[3]); row_rx[r] = mk(col_x[4]); row_stat[r] = mk(col_x[5]);
        }

        lv_obj_t* c2 = DisplayTheme::create_box(parent, 992, 180, 8);
        lv_obj_align(c2, LV_ALIGN_TOP_MID, 0, 314);
        lbl_espnow_meta = lv_label_create(c2);
        lv_label_set_text(lbl_espnow_meta, "KANAL: -- | TX-OK: 0 | TX-FEHLER: 0");
        lv_obj_set_style_text_color(lbl_espnow_meta, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        lv_obj_set_style_text_font(lbl_espnow_meta, &lv_font_montserrat_14, 0);
        lv_obj_align(lbl_espnow_meta, LV_ALIGN_TOP_LEFT, 6, 4);

        lv_obj_t* bclr = DisplayTheme::create_btn(c2, "LOG LOESCHEN", 145, 28, &lv_font_montserrat_14, on_clear_log);
        lv_obj_align(bclr, LV_ALIGN_TOP_RIGHT, -4, 0);

        for (int i = 0; i < 6; i++) {
            lbl_log_lines[i] = lv_label_create(c2); lv_label_set_text(lbl_log_lines[i], "");
            lv_obj_set_style_text_color(lbl_log_lines[i], lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
            lv_obj_set_style_text_font(lbl_log_lines[i], &lv_font_montserrat_14, 0);
            lv_obj_align(lbl_log_lines[i], LV_ALIGN_TOP_LEFT, 6, 32 + i * 22);
        }
    }

    static void build_admin(lv_obj_t* parent) {
        lv_obj_t* hdr = make_hdr(parent, "ADMIN: ZENTRALE OTA-FIRMWARE-UPDATES", nullptr);

        lv_obj_t* lpin = lv_label_create(hdr);
        lv_label_set_text(lpin, "ADMIN-OTA-PIN:");
        lv_obj_set_style_text_color(lpin, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(lpin, &lv_font_montserrat_14, 0);
        lv_obj_align(lpin, LV_ALIGN_RIGHT_MID, -158, -2);

        btn_pin_box = DisplayTheme::create_btn(hdr, "6-stellig", 146, 32, &lv_font_montserrat_16, on_open_numpad, nullptr, DisplayTheme::COL_BG_OPT);
        lv_obj_align(btn_pin_box, LV_ALIGN_RIGHT_MID, -2, -2);
        lbl_pin_disp = lv_obj_get_child(btn_pin_box, 0);
        lv_obj_set_style_text_color(lbl_pin_disp, lv_color_hex(DisplayTheme::COL_TEXT_MUTED), 0);

        lv_obj_t* box = DisplayTheme::create_box(parent, 992, 434, 12);
        lv_obj_align(box, LV_ALIGN_TOP_MID, 0, 60);

        const char* cols[5] = {"GERAET", "WLAN-STATUS / IP", "WARTUNGS-WLAN", "FIRMWARE (.BIN)", "AKTION / FORTSCHRITT"};
        const int cx[5] = {8, 175, 385, 560, 775};
        for (int c = 0; c < 5; c++) {
            lv_obj_t* th = lv_label_create(box); lv_label_set_text(th, cols[c]);
            lv_obj_set_style_text_color(th, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
            lv_obj_set_style_text_font(th, &lv_font_montserrat_14, 0);
            lv_obj_align(th, LV_ALIGN_TOP_LEFT, cx[c], 4);
        }

        auto mk_line = [&](int y) {
            lv_obj_t* ln = lv_obj_create(box); lv_obj_set_size(ln, 964, 1);
            lv_obj_set_style_bg_color(ln, lv_color_hex(DisplayTheme::COL_LINE_DIM), 0);
            lv_obj_set_style_border_width(ln, 0, 0); lv_obj_align(ln, LV_ALIGN_TOP_MID, 0, y);
        };
        mk_line(28); mk_line(98); mk_line(168);

        // Zeile 1: MASTER-DISPLAY
        lv_obj_t* m1 = lv_label_create(box); lv_label_set_text(m1, "MASTER-DISPLAY");
        lv_obj_set_style_text_color(m1, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        lv_obj_set_style_text_font(m1, &lv_font_montserrat_14, 0); lv_obj_align(m1, LV_ALIGN_TOP_LEFT, cx[0], 54);

        lbl_adm_m_ip = lv_label_create(box); lv_label_set_text(lbl_adm_m_ip, "AKTIV (LOKAL)");
        lv_obj_set_style_text_color(lbl_adm_m_ip, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        lv_obj_set_style_text_font(lbl_adm_m_ip, &lv_font_montserrat_14, 0); lv_obj_align(lbl_adm_m_ip, LV_ALIGN_TOP_LEFT, cx[1], 54);

        lv_obj_t* m3 = lv_label_create(box); lv_label_set_text(m3, "Immer aktiv");
        lv_obj_set_style_text_color(m3, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(m3, &lv_font_montserrat_14, 0); lv_obj_align(m3, LV_ALIGN_TOP_LEFT, cx[2], 54);

        lbl_adm_m_file = lv_label_create(box); lv_label_set_text(lbl_adm_m_file, "/sdcard/master.bin");
        lv_obj_set_style_text_color(lbl_adm_m_file, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(lbl_adm_m_file, &lv_font_montserrat_14, 0); lv_obj_align(lbl_adm_m_file, LV_ALIGN_TOP_LEFT, cx[3], 54);

        lv_obj_t* bm_fl = DisplayTheme::create_btn(box, "MASTER FLASHEN", 180, 42, &lv_font_montserrat_14, on_master_flash);
        lv_obj_align(bm_fl, LV_ALIGN_TOP_LEFT, cx[4], 42);

        // Zeile 2: TRUMA-SLAVE
        lv_obj_t* s1 = lv_label_create(box); lv_label_set_text(s1, "TRUMA-SLAVE");
        lv_obj_set_style_text_color(s1, lv_color_hex(DisplayTheme::COL_TEXT_WHITE), 0);
        lv_obj_set_style_text_font(s1, &lv_font_montserrat_14, 0); lv_obj_align(s1, LV_ALIGN_TOP_LEFT, cx[0], 124);

        lbl_adm_s_ip = lv_label_create(box); lv_label_set_text(lbl_adm_s_ip, "WARTUNGS-WLAN AUS");
        lv_obj_set_style_text_color(lbl_adm_s_ip, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(lbl_adm_s_ip, &lv_font_montserrat_14, 0); lv_obj_align(lbl_adm_s_ip, LV_ALIGN_TOP_LEFT, cx[1], 124);

        lv_obj_align(DisplayTheme::create_btn(box, "WLAN EIN", 96, 40, &lv_font_montserrat_14, on_truma_wifi_on), LV_ALIGN_TOP_LEFT, cx[2], 112);
        lv_obj_align(DisplayTheme::create_btn(box, "AUS", 54, 40, &lv_font_montserrat_14, on_truma_wifi_off), LV_ALIGN_TOP_LEFT, cx[2] + 102, 112);

        lbl_adm_s_file = lv_label_create(box); lv_label_set_text(lbl_adm_s_file, "Web-OTA / SD");
        lv_obj_set_style_text_color(lbl_adm_s_file, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(lbl_adm_s_file, &lv_font_montserrat_14, 0); lv_obj_align(lbl_adm_s_file, LV_ALIGN_TOP_LEFT, cx[3], 124);

        lv_obj_t* bs_fl = DisplayTheme::create_btn(box, "SLAVE FLASHEN", 180, 42, &lv_font_montserrat_14, on_slave_flash);
        lv_obj_align(bs_fl, LV_ALIGN_TOP_LEFT, cx[4], 112);

        lbl_adm_prog = lv_label_create(box);
        lv_label_set_text(lbl_adm_prog, "");
        lv_obj_set_style_text_color(lbl_adm_prog, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        lv_obj_set_style_text_font(lbl_adm_prog, &lv_font_montserrat_16, 0);
        lv_obj_align(lbl_adm_prog, LV_ALIGN_BOTTOM_LEFT, 6, -34);

        lv_obj_t* foot = lv_label_create(box);
        lv_label_set_text(foot, "Ablauf fuer Slaves: 1. WLAN EIN klicken -> warten bis IP angezeigt wird -> 2. .bin waehlen & SLAVE FLASHEN -> nach Neustart AUS klicken.");
        lv_obj_set_style_text_color(foot, lv_color_hex(DisplayTheme::COL_TEXT_SILVER), 0);
        lv_obj_set_style_text_font(foot, &lv_font_montserrat_14, 0);
        lv_obj_align(foot, LV_ALIGN_BOTTOM_LEFT, 6, -4);

        // Numpad-Overlay fuer 6-stellige ADMIN-OTA-PIN
        pin_modal = DisplayTheme::create_box(parent, 340, 360, 12);
        lv_obj_align(pin_modal, LV_ALIGN_CENTER, 0, 10);
        lv_obj_add_flag(pin_modal, LV_OBJ_FLAG_HIDDEN);
        const char* ktxt[12] = {"1","2","3","4","5","6","7","8","9","CLR","0","OK"};
        const int kvals[12]  = {1,2,3,4,5,6,7,8,9,-1,0,-2};
        for (int k = 0; k < 12; k++) {
            lv_obj_t* kb = DisplayTheme::create_btn(pin_modal, ktxt[k], 96, 72, &lv_font_montserrat_20,
                                                    on_numpad_key, reinterpret_cast<void*>((intptr_t)kvals[k]));
            lv_obj_align(kb, LV_ALIGN_TOP_LEFT, 8 + (k % 3) * 104, 10 + (k / 3) * 82);
        }
    }
    static void update_espnow(const char* peers_json, int active_cnt) {
        if (!lbl_espnow_sum) return;
        char sb[40]; snprintf(sb, sizeof(sb), "%d AKTIV", active_cnt);
        lv_label_set_text(lbl_espnow_sum, sb);
        lv_obj_set_style_text_color(lbl_espnow_sum, lv_color_hex(active_cnt > 0 ? DisplayTheme::COL_GREEN : DisplayTheme::COL_RED), 0);

        const char* p = peers_json;
        for (int r = 0; r < 8; r++) {
            const char* obj_s = p ? strchr(p, '{') : nullptr;
            const char* obj_e = obj_s ? strchr(obj_s, '}') : nullptr;
            if (!obj_s || !obj_e) {
                lv_label_set_text(row_name[r], ""); lv_label_set_text(row_hw[r], "");
                lv_label_set_text(row_mac[r], ""); lv_label_set_text(row_rssi[r], "");
                lv_label_set_text(row_rx[r], ""); lv_label_set_text(row_stat[r], "");
                continue;
            }
            char item[256] = {};
            size_t len = (size_t)(obj_e - obj_s + 1); if (len >= sizeof(item)) len = sizeof(item) - 1;
            memcpy(item, obj_s, len); p = obj_e + 1;

            char nm[32] = {}, hw[40] = {}, mac[24] = {}, b1[32], b2[32];
            extract_str(item, "name", nm, sizeof(nm)); extract_str(item, "hw", hw, sizeof(hw)); extract_str(item, "mac", mac, sizeof(mac));
            bool on = extract_bool(item, "online");
            int rssi = extract_int(item, "rssi", 0), rx = extract_int(item, "rx", 0), tx_err = extract_int(item, "tx_err", 0);

            snprintf(b1, sizeof(b1), (on && rssi != 0) ? "%d dBm" : "--", rssi);
            snprintf(b2, sizeof(b2), "%d / %d", rx, tx_err);
            lv_label_set_text(row_name[r], nm);
            lv_obj_set_style_text_color(row_name[r], lv_color_hex(on ? DisplayTheme::COL_GREEN : DisplayTheme::COL_TEXT_MUTED), 0);
            lv_label_set_text(row_hw[r], hw); lv_label_set_text(row_mac[r], mac);
            lv_label_set_text(row_rssi[r], b1); lv_label_set_text(row_rx[r], b2);
            lv_label_set_text(row_stat[r], on ? "ONLINE" : "OFFLINE");
            lv_obj_set_style_text_color(row_stat[r], lv_color_hex(on ? DisplayTheme::COL_GREEN : DisplayTheme::COL_TEXT_MUTED), 0);
        }

        static char djson[1024];
        EspNowMaster::get_diag_json(djson, sizeof(djson));
        char mmac[24] = {}; extract_str(djson, "mac", mmac, sizeof(mmac));
        char mbuf[128];
        snprintf(mbuf, sizeof(mbuf), "KANAL: %d  |  MASTER-MAC: %s  |  TX-OK: %d  |  TX-FEHLER: %d",
                 extract_int(djson, "ch", 1), mmac, extract_int(djson, "tx_ok", 0), extract_int(djson, "tx_fail", 0));
        lv_label_set_text(lbl_espnow_meta, mbuf);

        const char* lp = strstr(djson, "\"logs\":[");
        for (int i = 0; i < 6; i++) {
            const char* ls = lp ? strchr(lp, '{') : nullptr;
            const char* le = ls ? strchr(ls, '}') : nullptr;
            if (!ls || !le) { lv_label_set_text(lbl_log_lines[i], ""); continue; }
            char litem[160] = {};
            size_t llen = (size_t)(le - ls + 1); if (llen >= sizeof(litem)) llen = sizeof(litem) - 1;
            memcpy(litem, ls, llen); lp = le + 1;

            char ts[16] = {}, msg[100] = {}, line[140];
            extract_str(litem, "t", ts, sizeof(ts)); extract_str(litem, "msg", msg, sizeof(msg));
            bool err = extract_bool(litem, "err");
            snprintf(line, sizeof(line), "[%s] %s %s", ts, err ? "[FEHLER]" : "[INFO]  ", msg);
            lv_label_set_text(lbl_log_lines[i], line);
            lv_obj_set_style_text_color(lbl_log_lines[i], lv_color_hex(err ? DisplayTheme::COL_RED_BORDER : DisplayTheme::COL_GREEN), 0);
        }
    }

    static void update_admin(WLANManager* wlan) {
        if (!lbl_adm_m_ip || !lbl_adm_s_ip) return;
        (void)wlan;
        bool on = false; EspNowMaster::get_truma_data(on);
        char n[32], t[32], c[32], ip[32], b[64];
        EspNowMaster::get_truma_extra(n, sizeof(n), t, sizeof(t), c, sizeof(c), ip, sizeof(ip));
        if (strcmp(ip, "0.0.0.0") != 0 && strlen(ip) >= 7) {
            snprintf(b, sizeof(b), "BEREIT (%s)", ip);
            lv_obj_set_style_text_color(lbl_adm_s_ip, lv_color_hex(DisplayTheme::COL_GREEN), 0);
        } else {
            snprintf(b, sizeof(b), on ? "WARTUNGS-WLAN AUS" : "SLAVE OFFLINE");
            lv_obj_set_style_text_color(lbl_adm_s_ip, lv_color_hex(on ? DisplayTheme::COL_TEXT_SILVER : DisplayTheme::COL_RED), 0);
        }
        lv_label_set_text(lbl_adm_s_ip, b);
    }
};

#endif
#endif // DISPLAY_SYSTEM_VIEWS_HPP


