// =======================================================================================
// SYSTEM: WEBSERVER ENGINE (womo_webserver.cpp) - Rev. 02.06.00 (Central OTA Hub)   ===
// =======================================================================================
#include "esp_http_server.h"
#include "esp_http_client.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "web_html.h"
#include "config.h"
#include "MemoryManager.hpp"
#include "EspNowMaster.hpp"
#include "TelegramAlert.hpp"
#include <array>
#include <vector>
#include <string>
#include <string.h>
#include <stdio.h>

static const char* TAG = "W_SERVER";
static httpd_handle_t web_server = nullptr;

static std::string get_current_ssid() {
    wifi_ap_record_t ap_info;
    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK && *(ap_info.ssid + 0) != 0) {
        return std::string(reinterpret_cast<char*>(ap_info.ssid));
    }
    wifi_mode_t mode;
    if (esp_wifi_get_mode(&mode) == ESP_OK && (mode == WIFI_MODE_AP || mode == WIFI_MODE_APSTA)) {
        wifi_config_t config;
        if (esp_wifi_get_config(WIFI_IF_AP, &config) == ESP_OK && *(config.ap.ssid + 0) != 0) {
            return std::string(reinterpret_cast<char*>(config.ap.ssid));
        }
    }
    return "SUCHE WLAN...";
}

static ActiveZoneB mapTabToZoneB(const std::string& tabId) {
    if (tabId == "truma")          return ActiveZoneB::TRUMA;
    if (tabId == "licht")          return ActiveZoneB::LICHT;
    if (tabId == "stromnetz")      return ActiveZoneB::STROMNETZ;
    if (tabId == "wasser")         return ActiveZoneB::WASSER;
    if (tabId == "freezer")        return ActiveZoneB::FREEZER;
    if (tabId == "batterie")       return ActiveZoneB::BATTERIE;
    if (tabId == "klima")          return ActiveZoneB::KLIMA;
    if (tabId == "solar")          return ActiveZoneB::SOLAR;
    if (tabId == "alarm")          return ActiveZoneB::ALARM;
    if (tabId == "gas")            return ActiveZoneB::GAS;
    if (tabId == "neigungsmesser") return ActiveZoneB::NEIGUNGSMESSER;
    if (tabId == "tpms")           return ActiveZoneB::TPMS;
    if (tabId == "sonstiges")      return ActiveZoneB::SONSTIGES;
    if (tabId == "test_2")         return ActiveZoneB::TEST_2;
    if (tabId == "test_3")         return ActiveZoneB::TEST_3;
    if (tabId == "settings")       return ActiveZoneB::SETTINGS;
    if (tabId == "espnow")         return ActiveZoneB::ESPNOW;
    if (tabId == "admin")          return ActiveZoneB::ADMIN;
    return ActiveZoneB::NONE;
}


static std::string build_master_telemetry_json() {
    bool truma_online = false;
    WoMoModulData truma = EspNowMaster::get_truma_data(truma_online);

    std::array<char, 64> nacht_cfg = {};
    std::array<char, 64> timer_cfg = {};
    std::array<char, 64> comfort_cfg = {};
    std::array<char, 24> truma_ip = {};
    EspNowMaster::get_truma_extra(nacht_cfg.data(), nacht_cfg.size(), timer_cfg.data(), timer_cfg.size(),
                                  comfort_cfg.data(), comfort_cfg.size(), truma_ip.data(), truma_ip.size());

    std::string peers_json(1024, '\0');
    int espnow_active = 0;
    EspNowMaster::get_peers_json(peers_json.data(), peers_json.size(), espnow_active);
    peers_json.resize(strlen(peers_json.c_str()));

    std::string diag_json(1024, '\0');
    EspNowMaster::get_diag_json(diag_json.data(), diag_json.size());
    diag_json.resize(strlen(diag_json.c_str()));

    bool m_sw    = *(truma.schalter + 0);
    bool m_abw   = *(truma.schalter + 1);
    bool m_bst   = *(truma.schalter + 2);
    bool m_tst   = *(truma.schalter + 3);
    float r_ist  = *(truma.ist_werte + 0);
    float r_soll = *(truma.soll_werte + 0);
    float w_ist  = *(truma.ist_werte + 1);
    int w_mod    = *(truma.betriebs_modi + 0);
    int f_mod    = *(truma.betriebs_modi + 1);
    int e_mod    = *(truma.betriebs_modi + 2);

    std::string out(3072, '\0');
    int n = snprintf(out.data(), out.size(),
        "{\"ssid\":\"%s\",\"espnow_cnt\":%d,\"espnow_peers\":%s,\"espnow_diag\":%s,"
        "\"truma_online\":%s,\"truma_ip\":\"%s\",\"truma_main\":%s,"
        "\"truma_abw\":%s,\"truma_bst\":%s,\"truma_tst\":%s,"
        "\"truma_nacht\":\"%s\",\"truma_timer\":\"%s\",\"truma_comfort\":\"%s\","
        "\"temp\":%.1f,\"temp_soll\":%.1f,\"water_ist\":%.1f,"
        "\"water_mode\":%d,\"fan_mode\":%d,\"energy_mode\":%d,"
        "\"truma_err\":%s,\"truma_txt\":\"%s\"}",
        get_current_ssid().c_str(),
        espnow_active,
        peers_json.c_str(),
        diag_json.c_str(),
        truma_online ? "true" : "false",
        truma_ip.data(),
        m_sw ? "true" : "false",
        m_abw ? "true" : "false",
        m_bst ? "true" : "false",
        m_tst ? "true" : "false",
        nacht_cfg.data(),
        timer_cfg.data(),
        comfort_cfg.data(),
        r_ist,
        r_soll,
        w_ist,
        w_mod,
        f_mod,
        e_mod,
        truma.alarm_aktiv ? "true" : "false",
        truma.status_text
    );
    if (n > 0) out.resize(n);
    return out;
}


static void send_chunk_str(httpd_req_t *req, const char* str, size_t len) {
    if (str && len > 0) {
        httpd_resp_send_chunk(req, str, len);
    }
}

static esp_err_t root_get_handler(httpd_req_t* req) {
    httpd_resp_set_type(req, "text/html");

    std::vector<RuntimeModul> aktiveModule;
    #define MODUL_EINTRAG(EnumName, DisplayName, TabId, Reihenfolge, Aktiv) \
        if (Aktiv == 1) { aktiveModule.push_back({DisplayName, TabId, 1}); }
    ALL_MODULES_MATRIX
    #undef MODUL_EINTRAG

    std::string namesJson = "";
    std::string tabsJson  = "";
    for (size_t i = 0; i < aktiveModule.size(); i++) {
        if (i > 0) { namesJson += ","; tabsJson += ","; }
        namesJson += "\"" + aktiveModule[i].name + "\"";
        tabsJson  += "\"" + aktiveModule[i].tab + "\"";
    }

    std::string ssid = get_current_ssid();
    std::string base(INDEX_HTML_BASE);

    size_t pos;
    if ((pos = base.find("<!-- INJECT_SSID -->")) != std::string::npos) {
        base.replace(pos, 20, ssid);
    }
    if ((pos = base.find("<!-- INJECT_NAMES -->")) != std::string::npos) {
        base.replace(pos, 21, namesJson);
    }
    if ((pos = base.find("<!-- INJECT_TABS -->")) != std::string::npos) {
        base.replace(pos, 20, tabsJson);
    }

    const char* marker = "<!-- INJECT_PANELS_MARKER -->";
    size_t mpos = base.find(marker);
    if (mpos == std::string::npos) {
        send_chunk_str(req, base.c_str(), base.length());
        httpd_resp_send_chunk(req, nullptr, 0);
        return ESP_OK;
    }

    // 1. HTML-Kopf bis Marker senden
    send_chunk_str(req, base.c_str(), mpos);

    // 2. Modul-Panels direkt aus dem Flash streamen
    #define MODUL_EINTRAG(EnumName, DisplayName, TabId, Reihenfolge, Aktiv) \
        if (Aktiv == 1) { \
            const char* tab = TabId; \
            if (strcmp(tab, "truma") == 0) { \
                send_chunk_str(req, TRUMA_HTML_PART1, strlen(TRUMA_HTML_PART1)); \
                send_chunk_str(req, SLAVE_HTML_PART2, strlen(SLAVE_HTML_PART2)); \
                send_chunk_str(req, TRUMA_HTML_PART3, strlen(TRUMA_HTML_PART3)); \
                send_chunk_str(req, TRUMA_HTML_PART4, strlen(TRUMA_HTML_PART4)); \
            } else if (strcmp(tab, "licht") == 0) { \
                std::string s = getLichtHTML(); \
                send_chunk_str(req, s.c_str(), s.length()); \
            } else if (strcmp(tab, "espnow") == 0) { \
                std::string s = getEspNowMonitorHTML(); \
                send_chunk_str(req, s.c_str(), s.length()); \
            } else if (strcmp(tab, "admin") == 0) { \
                std::string s = getAdminOtaHTML(); \
                send_chunk_str(req, s.c_str(), s.length()); \
            } else { \
                std::string s = getPlaceholderHTML(tab, DisplayName); \
                send_chunk_str(req, s.c_str(), s.length()); \
            } \
        }
    ALL_MODULES_MATRIX
    #undef MODUL_EINTRAG

    // 3. Restliches HTML nach dem Marker senden
    size_t tail_start = mpos + strlen(marker);
    send_chunk_str(req, base.c_str() + tail_start, base.length() - tail_start);

    // Chunked-Transfer beenden
    httpd_resp_send_chunk(req, nullptr, 0);
    return ESP_OK;
}

static std::string extractJsonValue(const std::string& json, const std::string& key) {
    std::string pattern = "\"" + key + "\":\"";
    size_t start = json.find(pattern);
    if (start == std::string::npos) return "";
    start += pattern.length();
    size_t end = json.find("\"", start);
    if (end == std::string::npos) return "";
    return json.substr(start, end - start);
}

static esp_err_t ws_handler(httpd_req_t* req) {
    if (req->method == HTTP_GET) {
        return ESP_OK;
    }

    httpd_ws_frame_t ws_pkt;
    memset(&ws_pkt, 0, sizeof(httpd_ws_frame_t));
    ws_pkt.type = HTTPD_WS_TYPE_TEXT;

    esp_err_t ret = httpd_ws_recv_frame(req, &ws_pkt, 0);
    if (ret != ESP_OK || ws_pkt.len == 0) return ret;

    std::vector<uint8_t> buf(ws_pkt.len + 1, 0);
    ws_pkt.payload = buf.data();
    ret = httpd_ws_recv_frame(req, &ws_pkt, ws_pkt.len);
    if (ret != ESP_OK) return ret;

    std::string payloadStr(reinterpret_cast<char*>(ws_pkt.payload), ws_pkt.len);
    std::string response = "";

    if (payloadStr.find("\"action\":\"ping\"") != std::string::npos) {
        response = "{\"status\":\"pong\",\"ssid\":\"" + get_current_ssid() + "\"}";
    }
    else if (payloadStr.find("\"action\":\"load_module\"") != std::string::npos) {
        std::string tabId = extractJsonValue(payloadStr, "tab");
        ActiveZoneB targetZone = mapTabToZoneB(tabId);
        if (MemoryManager::loadZoneB(targetZone) == ESP_OK) {
            response = "{\"status\":\"ready\",\"loaded\":\"" + tabId + "\"}";
        }
    }
    else if (payloadStr.find("\"action\":\"unload_modules\"") != std::string::npos) {
        MemoryManager::loadZoneB(ActiveZoneB::NONE);
        response = "{\"status\":\"unloaded\"}";
    }
    else if (payloadStr.find("\"action\":\"truma_cmd\"") != std::string::npos) {
        std::string cmd = extractJsonValue(payloadStr, "cmd");
        std::string val = extractJsonValue(payloadStr, "val");
        if (!cmd.empty()) {
            EspNowMaster::send_truma_command(cmd.c_str(), val.c_str());
        }
    }
    else if (payloadStr.find("\"action\":\"espnow_clear_diag\"") != std::string::npos) {
        EspNowMaster::clear_diag_logs();
    }

    if (!response.empty()) {
        httpd_ws_frame_t out_pkt;
        memset(&out_pkt, 0, sizeof(httpd_ws_frame_t));
        out_pkt.payload = (uint8_t*)response.c_str();
        out_pkt.len = response.length();
        out_pkt.type = HTTPD_WS_TYPE_TEXT;
        httpd_ws_send_frame(req, &out_pkt);
    }

    return ESP_OK;
}

static void ota_reboot_task(void* pv) {
    vTaskDelay(pdMS_TO_TICKS(1500));
    esp_restart();
}

static esp_err_t master_ota_post_handler(httpd_req_t *req) {
    std::array<char, 16> pin_buf = {};
    if (httpd_req_get_hdr_value_str(req, "X-OTA-Pin", pin_buf.data(), pin_buf.size()) != ESP_OK ||
        strcmp(pin_buf.data(), ADMIN_OTA_PIN) != 0) {
        httpd_resp_send_err(req, HTTPD_401_UNAUTHORIZED, "Falsche ADMIN_OTA_PIN");
        return ESP_FAIL;
    }

    const esp_partition_t *update_partition = esp_ota_get_next_update_partition(nullptr);
    if (!update_partition) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Keine OTA-Partition gefunden");
        return ESP_FAIL;
    }

    esp_ota_handle_t ota_handle = 0;
    if (esp_ota_begin(update_partition, OTA_WITH_SEQUENTIAL_WRITES, &ota_handle) != ESP_OK) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "OTA Begin Fehler");
        return ESP_FAIL;
    }

    char *buf = (char*)malloc(4096);
    if (!buf) {
        esp_ota_abort(ota_handle);
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Kein RAM");
        return ESP_FAIL;
    }

    int remaining = req->content_len;
    while (remaining > 0) {
        int to_read = (remaining > 4096) ? 4096 : remaining;
        int received = httpd_req_recv(req, buf, to_read);
        if (received <= 0) {
            if (received == HTTPD_SOCK_ERR_TIMEOUT) continue;
            free(buf);
            esp_ota_abort(ota_handle);
            httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Empfang abgebrochen");
            return ESP_FAIL;
        }
        if (esp_ota_write(ota_handle, buf, received) != ESP_OK) {
            free(buf);
            esp_ota_abort(ota_handle);
            httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Flash Schreibfehler");
            return ESP_FAIL;
        }
        remaining -= received;
    }
    free(buf);

    if (esp_ota_end(ota_handle) != ESP_OK || esp_ota_set_boot_partition(update_partition) != ESP_OK) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "OTA Validierung fehlgeschlagen");
        return ESP_FAIL;
    }

    httpd_resp_set_type(req, "text/plain");
    httpd_resp_sendstr(req, "Master OTA OK - Neustart...");
    xTaskCreate(ota_reboot_task, "ota_reboot", 2048, nullptr, 5, nullptr);
    return ESP_OK;
}

static esp_err_t slave_ota_proxy_handler(httpd_req_t *req) {
    std::array<char, 16> pin_buf = {};
    std::array<char, 32> target_ip = {};
    if (httpd_req_get_hdr_value_str(req, "X-OTA-Pin", pin_buf.data(), pin_buf.size()) != ESP_OK ||
        strcmp(pin_buf.data(), ADMIN_OTA_PIN) != 0) {
        httpd_resp_send_err(req, HTTPD_401_UNAUTHORIZED, "Falsche ADMIN_OTA_PIN");
        return ESP_FAIL;
    }
    if (httpd_req_get_hdr_value_str(req, "X-Target-IP", target_ip.data(), target_ip.size()) != ESP_OK ||
        strcmp(target_ip.data(), "0.0.0.0") == 0 || strlen(target_ip.data()) < 7) {
        httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Slave nicht im WLAN");
        return ESP_FAIL;
    }

    std::string target_url = "http://" + std::string(target_ip.data()) + "/ota";
    esp_http_client_config_t cfg = {};
    cfg.url = target_url.c_str();
    cfg.method = HTTP_METHOD_POST;
    cfg.timeout_ms = 15000;

    esp_http_client_handle_t client = esp_http_client_init(&cfg);
    if (!client) {
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "HTTP Client Fehler");
        return ESP_FAIL;
    }

    esp_http_client_set_header(client, "X-OTA-Pin", pin_buf.data());
    esp_http_client_set_header(client, "Content-Type", "application/octet-stream");

    if (esp_http_client_open(client, req->content_len) != ESP_OK) {
        esp_http_client_cleanup(client);
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Slave nicht erreichbar");
        return ESP_FAIL;
    }

    char *buf = (char*)malloc(4096);
    if (!buf) {
        esp_http_client_close(client);
        esp_http_client_cleanup(client);
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Kein RAM");
        return ESP_FAIL;
    }

    int remaining = req->content_len;
    while (remaining > 0) {
        int to_read = (remaining > 4096) ? 4096 : remaining;
        int received = httpd_req_recv(req, buf, to_read);
        if (received <= 0) {
            if (received == HTTPD_SOCK_ERR_TIMEOUT) continue;
            free(buf);
            esp_http_client_close(client);
            esp_http_client_cleanup(client);
            httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Upload abgebrochen");
            return ESP_FAIL;
        }
        if (esp_http_client_write(client, buf, received) < 0) {
            free(buf);
            esp_http_client_close(client);
            esp_http_client_cleanup(client);
        httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Slave nicht erreichbar");
            return ESP_FAIL;
        }
        remaining -= received;
    }
    free(buf);

    esp_http_client_fetch_headers(client);
    int status = esp_http_client_get_status_code(client);
    esp_http_client_close(client);
    esp_http_client_cleanup(client);

    if (status == 200) {
        httpd_resp_set_type(req, "text/plain");
        httpd_resp_sendstr(req, "Slave OTA OK - Neustart...");
        return ESP_OK;
    }
    httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Slave nicht erreichbar");
    return ESP_FAIL;
}

static const httpd_uri_t root_uri = {
    .uri = "/", .method = HTTP_GET, .handler = root_get_handler,
    .user_ctx = nullptr, .is_websocket = false, .handle_ws_control_frames = false, .supported_subprotocol = nullptr
};
static const httpd_uri_t ws_uri = {
    .uri = "/ws", .method = HTTP_GET, .handler = ws_handler,
    .user_ctx = nullptr, .is_websocket = true, .handle_ws_control_frames = false, .supported_subprotocol = nullptr
};
static const httpd_uri_t ota_uri = {
    .uri = "/ota", .method = HTTP_POST, .handler = master_ota_post_handler,
    .user_ctx = nullptr, .is_websocket = false, .handle_ws_control_frames = false, .supported_subprotocol = nullptr
};
static const httpd_uri_t ota_proxy_uri = {
    .uri = "/ota_proxy", .method = HTTP_POST, .handler = slave_ota_proxy_handler,
    .user_ctx = nullptr, .is_websocket = false, .handle_ws_control_frames = false, .supported_subprotocol = nullptr
};

extern "C" {
    void ws_broadcast_master_status(void) {
        if (!web_server) return;

        size_t clients = 8;
        std::array<int, 8> client_fds = {};
        if (httpd_get_client_list(web_server, &clients, client_fds.data()) != ESP_OK || clients == 0) {
            return;
        }

        std::string json = build_master_telemetry_json();
        httpd_ws_frame_t tx_pkt = {};
        tx_pkt.payload = reinterpret_cast<uint8_t*>(const_cast<char*>(json.c_str()));
        tx_pkt.len = json.length();
        tx_pkt.type = HTTPD_WS_TYPE_TEXT;

        for (size_t i = 0; i < clients; i++) {
            int fd = client_fds.at(i);
            if (httpd_ws_get_fd_info(web_server, fd) == HTTPD_WS_CLIENT_WEBSOCKET) {
                httpd_ws_send_frame_async(web_server, fd, &tx_pkt);
            }
        }
    }

    void start_womo_webserver(void) {
        httpd_config_t config = HTTPD_DEFAULT_CONFIG();
        config.core_id = 0;
        config.stack_size = 16384;
        config.max_uri_handlers = 6;
        config.recv_wait_timeout = 15;
        config.send_wait_timeout = 15;

        ESP_LOGI(TAG, "Zünde nativen HTTP-Server...");
        if (httpd_start(&web_server, &config) == ESP_OK) {
            httpd_register_uri_handler(web_server, &root_uri);
            httpd_register_uri_handler(web_server, &ws_uri);
            httpd_register_uri_handler(web_server, &ota_uri);
            httpd_register_uri_handler(web_server, &ota_proxy_uri);
        }
    }
}



