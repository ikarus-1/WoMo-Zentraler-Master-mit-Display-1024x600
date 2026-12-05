// ======================================================================================
// SYSTEM: ESP-NOW MASTER BRIDGE (EspNowMaster.hpp) - Rev. 03.00.00 (ESP32-P4 + C6 OTA)  ===
// ======================================================================================
#ifndef ESP_NOW_MASTER_HPP
#define ESP_NOW_MASTER_HPP

#include "esp_log.h"
#include "esp_mac.h"
#include "esp_crc.h"
#include "nvs.h"
#include "nvs_flash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "config.h"
#include "TelegramAlert.hpp"
#include <array>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#if CONFIG_IDF_TARGET_ESP32P4
    #include "esp_wifi_remote.h"
    extern "C" {
        #include "esp_hosted.h"
        #include "esp_hosted_misc.h"
        #include "esp_hosted_ota.h"
    }

    extern const uint8_t c6_fw_bin_start[] asm("_binary_network_adapter_bin_start");
    extern const uint8_t c6_fw_bin_end[]   asm("_binary_network_adapter_bin_end");

    #define MSG_ID_ESPNOW_TX  0x454E01
    #define MSG_ID_ESPNOW_RX  0x454E02

    struct __attribute__((packed)) HostedEspNowFrame {
        uint8_t mac[6];
        int8_t  rssi;
        uint8_t len;
        uint8_t data[250];
    };

    typedef struct {
        uint8_t src_addr[6];
        int8_t  rssi;
    } p4_espnow_recv_info_t;

    typedef struct {
        uint8_t des_addr[6];
    } p4_espnow_send_info_t;

    typedef enum {
        ESP_NOW_SEND_SUCCESS = 0,
        ESP_NOW_SEND_FAIL
    } p4_espnow_send_status_t;
#else
    #include "esp_wifi.h"
    #include "esp_now.h"
#endif

class EspNowMaster {
private:
    static inline const char* TAG = "ESPNOW_M";
    static inline SemaphoreHandle_t s_mutex = nullptr;

    struct EspNowPeer {
        bool used;
        std::array<char, 24> name;
        std::array<char, 32> hw_type;
        std::array<uint8_t, 6> mac;
        bool online;
        uint32_t last_rx_ms;
        uint32_t rx_count;
        uint32_t tx_fail_count;
        int rssi;
    };

    struct DiagLogEntry {
        bool used;
        bool is_error;
        char time_str[10];
        char text[84];
    };

    static constexpr int MAX_PEERS = 12;
    static constexpr int MAX_DIAG_LOGS = 8;
    static inline std::array<EspNowPeer, MAX_PEERS> s_peers = {};
    static inline std::array<DiagLogEntry, MAX_DIAG_LOGS> s_diag_logs = {};
    static inline uint32_t s_total_tx_ok = 0;
    static inline uint32_t s_total_tx_fail = 0;

    static inline WoMoModulData s_truma_data = {};
    static inline bool s_truma_online = false;
    static inline uint32_t s_truma_last_rx_ms = 0;
    static inline std::array<uint8_t, 6> s_truma_mac = {};
    static inline bool s_has_truma_mac = false;
    static inline std::array<char, 64> s_truma_nacht = {"0,22,0,7,0,16.0"};
    static inline std::array<char, 64> s_truma_timer = {"0,6,30,8,30,21.0,1,1"};
    static inline std::array<char, 64> s_truma_comfort = {"14.0,26.0,20"};
    static inline std::array<char, 64> s_truma_ip = {"0.0.0.0"};
    static inline int s_last_truma_err = 0;

    static void push_diag_log_locked(bool is_error, const char* fmt, ...) {
        for (int i = MAX_DIAG_LOGS - 1; i > 0; i--) {
            s_diag_logs.at(i) = s_diag_logs.at(i - 1);
        }
        s_diag_logs.at(0).used = true;
        s_diag_logs.at(0).is_error = is_error;

        time_t now;
        struct tm ti;
        time(&now);
        localtime_r(&now, &ti);
        snprintf(s_diag_logs.at(0).time_str, sizeof(s_diag_logs.at(0).time_str),
                 "%02d:%02d:%02d", ti.tm_hour, ti.tm_min, ti.tm_sec);

        va_list args;
        va_start(args, fmt);
        vsnprintf(s_diag_logs.at(0).text, sizeof(s_diag_logs.at(0).text), fmt, args);
        va_end(args);
    }

    static void ensure_peer(const uint8_t* mac) {
#if !CONFIG_IDF_TARGET_ESP32P4
        if (!esp_now_is_peer_exist(mac)) {
            esp_now_peer_info_t peer = {};
            memcpy(peer.peer_addr, mac, 6);
            peer.channel = 0;
            peer.encrypt = false;
            esp_err_t err = esp_now_add_peer(&peer);
            if (err != ESP_OK) {
                push_diag_log_locked(true, "Peer-Registrierung fehlgeschlagen (%s)", esp_err_to_name(err));
            }
        }
#else
        (void)mac;
#endif
    }

    static esp_err_t send_raw_espnow(const uint8_t* target_mac, const uint8_t* data, size_t len) {
        if (!target_mac || !data || len == 0 || len > 250) {
            return ESP_ERR_INVALID_ARG;
        }
#if CONFIG_IDF_TARGET_ESP32P4
        HostedEspNowFrame frame = {};
        memcpy(frame.mac, target_mac, 6);
        frame.rssi = 0;
        frame.len = static_cast<uint8_t>(len);
        memcpy(frame.data, data, len);

        size_t send_size = offsetof(HostedEspNowFrame, data) + len;
        esp_err_t err = esp_hosted_send_custom_data(MSG_ID_ESPNOW_TX, reinterpret_cast<const uint8_t*>(&frame), send_size);
        if (s_mutex) {
            xSemaphoreTake(s_mutex, portMAX_DELAY);
            if (err == ESP_OK) {
                s_total_tx_ok++;
            } else {
                s_total_tx_fail++;
            }
            xSemaphoreGive(s_mutex);
        }
        return err;
#else
        return esp_now_send(target_mac, data, len);
#endif
    }
#if CONFIG_IDF_TARGET_ESP32P4
    static void sync_c6_firmware_if_needed() {
        size_t fw_size = static_cast<size_t>(c6_fw_bin_end - c6_fw_bin_start);
        if (fw_size < 1024) {
            ESP_LOGW(TAG, "Keine gueltige C6-Firmware eingebettet (%u Bytes)", (unsigned)fw_size);
            return;
        }

        uint32_t target_crc = esp_crc32_le(0, c6_fw_bin_start, fw_size);
        uint32_t stored_crc = 0;

        nvs_handle_t nvs;
        if (nvs_open("c6_ota", NVS_READWRITE, &nvs) == ESP_OK) {
            nvs_get_u32(nvs, "fw_crc", &stored_crc);
            nvs_close(nvs);
        }

        if (stored_crc == target_crc) {
            ESP_LOGI(TAG, "ESP32-C6 Co-Prozessor ist bereits aktuell (CRC: 0x%08lX).", (unsigned long)target_crc);
            return;
        }

        ESP_LOGW(TAG, "Starte einmaliges C6-Co-Prozessor-Update (%u Bytes, CRC: 0x%08lX)...", (unsigned)fw_size, (unsigned long)target_crc);

        esp_err_t err = esp_hosted_slave_ota_begin();
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "C6 OTA Begin fehlgeschlagen: %s", esp_err_to_name(err));
            return;
        }

        const size_t chunk_size = 4096;
        size_t offset = 0;
        while (offset < fw_size) {
            size_t to_write = (fw_size - offset > chunk_size) ? chunk_size : (fw_size - offset);
            err = esp_hosted_slave_ota_write(const_cast<uint8_t*>(c6_fw_bin_start + offset), static_cast<uint32_t>(to_write));
            if (err != ESP_OK) {
                ESP_LOGE(TAG, "C6 OTA Write Fehler bei Offset %u: %s", (unsigned)offset, esp_err_to_name(err));
                return;
            }
            offset += to_write;
            if ((offset % (chunk_size * 32)) == 0 || offset == fw_size) {
                ESP_LOGI(TAG, "C6 OTA Fortschritt: %u / %u Bytes (%u%%)",
                         (unsigned)offset, (unsigned)fw_size, (unsigned)((offset * 100) / fw_size));
            }
        }

        err = esp_hosted_slave_ota_end();
        if (err != ESP_OK) {
            ESP_LOGE(TAG, "C6 OTA End fehlgeschlagen: %s", esp_err_to_name(err));
            return;
        }

        if (nvs_open("c6_ota", NVS_READWRITE, &nvs) == ESP_OK) {
            nvs_set_u32(nvs, "fw_crc", target_crc);
            nvs_commit(nvs);
            nvs_close(nvs);
        }

        ESP_LOGW(TAG, "C6 OTA erfolgreich! Aktiviere neue C6-Firmware und starte System neu...");
        esp_hosted_slave_ota_activate();
        vTaskDelay(pdMS_TO_TICKS(1500));
        esp_restart();
    }

    static void on_hosted_espnow_rx(uint32_t msg_id, const uint8_t* data, size_t data_len) {
        if (msg_id != MSG_ID_ESPNOW_RX || !data || data_len < offsetof(HostedEspNowFrame, data)) {
            return;
        }
        const HostedEspNowFrame* frame = reinterpret_cast<const HostedEspNowFrame*>(data);
        if (frame->len == 0 || frame->len > 250) {
            return;
        }
        p4_espnow_recv_info_t info = {};
        memcpy(info.src_addr, frame->mac, 6);
        info.rssi = frame->rssi;
        on_data_recv(&info, frame->data, frame->len);
    }
#endif

    static const EspNowDeviceEntry* lookup_known_device(const uint8_t* mac) {
        for (int i = 0; i < KNOWN_ESPNOW_DEVICES_COUNT; i++) {
            if (memcmp(KNOWN_ESPNOW_DEVICES[i].mac, mac, 6) == 0) {
                return &KNOWN_ESPNOW_DEVICES[i];
            }
        }
        return nullptr;
    }

    static void update_peer_registry(const uint8_t* mac, int rssi, const char* msg) {
        uint32_t now_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        const EspNowDeviceEntry* known = lookup_known_device(mac);

        std::array<char, 20> parsed_name = {};
        const char* colon = strchr(msg, ':');
        if (colon && (colon - msg) > 0 && (colon - msg) < (int)parsed_name.size()) {
            size_t len = colon - msg;
            memcpy(parsed_name.data(), msg, len);
            parsed_name.at(len) = '\0';
        }

        int idx = -1;
        int free_idx = -1;
        for (int i = 0; i < MAX_PEERS; i++) {
            if (s_peers.at(i).used && memcmp(s_peers.at(i).mac.data(), mac, 6) == 0) {
                idx = i;
                break;
            }
            if (!s_peers.at(i).used && free_idx == -1) {
                free_idx = i;
            }
        }

        if (idx == -1 && free_idx != -1) {
            idx = free_idx;
            s_peers.at(idx).used = true;
            memcpy(s_peers.at(idx).mac.data(), mac, 6);
            s_peers.at(idx).rx_count = 0;
            s_peers.at(idx).tx_fail_count = 0;
            if (known != nullptr) {
                snprintf(s_peers.at(idx).name.data(), s_peers.at(idx).name.size(), "%s", known->name);
                snprintf(s_peers.at(idx).hw_type.data(), s_peers.at(idx).hw_type.size(), "%s", known->hw_type);
            } else {
                snprintf(s_peers.at(idx).name.data(), s_peers.at(idx).name.size(), "UNBEKANNT");
                snprintf(s_peers.at(idx).hw_type.data(), s_peers.at(idx).hw_type.size(), "Nicht in config.h");
                push_diag_log_locked(true, "Neuer unbekannter Peer entdeckt: " MACSTR, MAC2STR(mac));
            }
        }

        if (idx != -1) {
            bool was_offline = !s_peers.at(idx).online;
            if (known != nullptr) {
                snprintf(s_peers.at(idx).name.data(), s_peers.at(idx).name.size(), "%s", known->name);
                snprintf(s_peers.at(idx).hw_type.data(), s_peers.at(idx).hw_type.size(), "%s", known->hw_type);
            } else if (parsed_name.at(0) != '\0') {
                snprintf(s_peers.at(idx).name.data(), s_peers.at(idx).name.size(), "%s*", parsed_name.data());
            }
            s_peers.at(idx).online = true;
            s_peers.at(idx).last_rx_ms = now_ms;
            s_peers.at(idx).rx_count++;
            s_peers.at(idx).rssi = rssi;

            if (was_offline) {
                push_diag_log_locked(false, "Peer %s ONLINE (RSSI %d dBm)", s_peers.at(idx).name.data(), rssi);
            }
        }
    }
    static void parse_truma_event(const char* msg) {
        if (strncmp(msg, "TRUMA:", 6) != 0) return;

        const char* p1 = strchr(msg + 6, ';');
        if (!p1) return;
        const char* p2 = strchr(p1 + 1, ';');
        if (!p2) return;
        const char* p3 = strchr(p2 + 1, ';');
        if (!p3) return;

        std::array<char, 24> key = {};
        std::array<char, 64> val = {};
        size_t klen = p2 - (p1 + 1);
        size_t vlen = p3 - (p2 + 1);
        if (klen >= key.size()) klen = key.size() - 1;
        if (vlen >= val.size()) vlen = val.size() - 1;

        memcpy(key.data(), p1 + 1, klen);
        memcpy(val.data(), p2 + 1, vlen);

        xSemaphoreTake(s_mutex, portMAX_DELAY);
        s_truma_online = true;
        s_truma_last_rx_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;

        if (strcmp(key.data(), "R_IST") == 0) {
            *(s_truma_data.ist_werte + 0) = strtof(val.data(), nullptr);
        } else if (strcmp(key.data(), "W_IST") == 0) {
            *(s_truma_data.ist_werte + 1) = strtof(val.data(), nullptr);
        } else if (strcmp(key.data(), "R_SOLL") == 0) {
            *(s_truma_data.soll_werte + 0) = strtof(val.data(), nullptr);
        } else if (strcmp(key.data(), "WATER") == 0) {
            *(s_truma_data.betriebs_modi + 0) = atoi(val.data());
        } else if (strcmp(key.data(), "FAN") == 0) {
            *(s_truma_data.betriebs_modi + 1) = atoi(val.data());
        } else if (strcmp(key.data(), "ENERGY") == 0) {
            *(s_truma_data.betriebs_modi + 2) = atoi(val.data());
        } else if (strcmp(key.data(), "MAIN_SW") == 0) {
            *(s_truma_data.schalter + 0) = (atoi(val.data()) != 0);
        } else if (strcmp(key.data(), "ABW") == 0) {
            *(s_truma_data.schalter + 1) = (atoi(val.data()) != 0);
        } else if (strcmp(key.data(), "BST") == 0) {
            *(s_truma_data.schalter + 2) = (atoi(val.data()) != 0);
        } else if (strcmp(key.data(), "TST") == 0) {
            *(s_truma_data.schalter + 3) = (atoi(val.data()) != 0);
        } else if (strcmp(key.data(), "NACHT_CFG") == 0) {
            snprintf(s_truma_nacht.data(), s_truma_nacht.size(), "%s", val.data());
        } else if (strcmp(key.data(), "TIMER_CFG") == 0) {
            snprintf(s_truma_timer.data(), s_truma_timer.size(), "%s", val.data());
        } else if (strcmp(key.data(), "COMFORT_CFG") == 0) {
            snprintf(s_truma_comfort.data(), s_truma_comfort.size(), "%s", val.data());
        } else if (strcmp(key.data(), "WIFI_IP") == 0) {
            snprintf(s_truma_ip.data(), s_truma_ip.size(), "%s", val.data());
        } else if (strcmp(key.data(), "ERR") == 0) {
            int err = atoi(val.data());
            s_truma_data.alarm_aktiv = (err != 0);
            s_truma_data.ampel_status_id = (err != 0) ? 0 : 2;
            if (err > 0 && err != s_last_truma_err) {
                std::array<char, 160> alert_msg = {};
                snprintf(alert_msg.data(), alert_msg.size(), "ALARM WoMo Truma-Stoerung! Fehlercode: E%d (%s)", err, s_truma_data.status_text);
                TelegramAlert::send_async(alert_msg.data());
            }
            s_last_truma_err = err;
        } else if (strcmp(key.data(), "STATUS_TXT") == 0) {
            snprintf(s_truma_data.status_text, sizeof(s_truma_data.status_text), "%s", val.data());
        }
        xSemaphoreGive(s_mutex);
    }

#if CONFIG_IDF_TARGET_ESP32P4
    static void on_data_recv(const p4_espnow_recv_info_t* recv_info, const uint8_t* data, int len) {
        if (!recv_info || !data || len <= 0) return;
        int rssi = recv_info->rssi;
#else
    static void on_data_sent(const esp_now_send_info_t* tx_info, esp_now_send_status_t status) {
        if (!s_mutex || !tx_info) return;
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        if (status == ESP_NOW_SEND_SUCCESS) {
            s_total_tx_ok++;
        } else {
            s_total_tx_fail++;
            const char* peer_name = "Unbekannt";
            for (int i = 0; i < MAX_PEERS; i++) {
                if (s_peers.at(i).used && memcmp(s_peers.at(i).mac.data(), tx_info->des_addr, 6) == 0) {
                    s_peers.at(i).tx_fail_count++;
                    peer_name = s_peers.at(i).name.data();
                    break;
                }
            }
            push_diag_log_locked(true, "TX-FEHLER (Kein ACK) an %s (" MACSTR ")", peer_name, MAC2STR(tx_info->des_addr));
        }
        xSemaphoreGive(s_mutex);
    }

    static void on_data_recv(const esp_now_recv_info_t* recv_info, const uint8_t* data, int len) {
        if (!recv_info || !data || len <= 0) return;
        int rssi = (recv_info->rx_ctrl != nullptr) ? recv_info->rx_ctrl->rssi : 0;
#endif
        std::array<char, 250> buf = {};
        size_t copy_len = (len < (int)buf.size() - 1) ? len : (buf.size() - 1);
        memcpy(buf.data(), data, copy_len);

        xSemaphoreTake(s_mutex, portMAX_DELAY);
        ensure_peer(recv_info->src_addr);
        update_peer_registry(recv_info->src_addr, rssi, buf.data());

        if (strncmp(buf.data(), "TRUMA:", 6) == 0) {
            if (!s_has_truma_mac || memcmp(s_truma_mac.data(), recv_info->src_addr, 6) != 0) {
                memcpy(s_truma_mac.data(), recv_info->src_addr, 6);
                s_has_truma_mac = true;
                ESP_LOGI(TAG, "Truma-Slave MAC aktiv: " MACSTR, MAC2STR(s_truma_mac.data()));
            }
        }
        xSemaphoreGive(s_mutex);

        parse_truma_event(buf.data());
    }

public:
    static void init() {
        if (!s_mutex) {
            s_mutex = xSemaphoreCreateMutex();
            memset(&s_truma_data, 0, sizeof(s_truma_data));
            snprintf(s_truma_data.status_text, sizeof(s_truma_data.status_text), "Warte auf Slave...");

            int slot = 0;
            for (int i = 0; i < KNOWN_ESPNOW_DEVICES_COUNT && slot < MAX_PEERS; i++) {
                if (KNOWN_ESPNOW_DEVICES[i].is_master) continue;
                s_peers.at(slot).used = true;
                snprintf(s_peers.at(slot).name.data(), s_peers.at(slot).name.size(), "%s", KNOWN_ESPNOW_DEVICES[i].name);
                snprintf(s_peers.at(slot).hw_type.data(), s_peers.at(slot).hw_type.size(), "%s", KNOWN_ESPNOW_DEVICES[i].hw_type);
                memcpy(s_peers.at(slot).mac.data(), KNOWN_ESPNOW_DEVICES[i].mac, 6);
                s_peers.at(slot).online = false;
                s_peers.at(slot).last_rx_ms = 0;
                s_peers.at(slot).rx_count = 0;
                s_peers.at(slot).tx_fail_count = 0;
                s_peers.at(slot).rssi = 0;
                slot++;
            }
        }

#if CONFIG_IDF_TARGET_ESP32P4
        sync_c6_firmware_if_needed();
        esp_err_t init_err = esp_hosted_register_custom_callback(MSG_ID_ESPNOW_RX, on_hosted_espnow_rx);
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        if (init_err == ESP_OK) {
            push_diag_log_locked(false, "ESP-NOW C6-Bridge aktiv (OK)");
        } else {
            push_diag_log_locked(true, "C6-Bridge Fehler: %s", esp_err_to_name(init_err));
        }
        xSemaphoreGive(s_mutex);
#else
        esp_err_t init_err = esp_now_init();
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        if (init_err == ESP_OK) {
            push_diag_log_locked(false, "ESP-NOW Stack gestartet (OK)");
        } else {
            push_diag_log_locked(true, "ESP-NOW Init-Fehler: %s", esp_err_to_name(init_err));
        }
        xSemaphoreGive(s_mutex);
        ESP_ERROR_CHECK(init_err);

        ESP_ERROR_CHECK(esp_now_register_recv_cb(on_data_recv));
        ESP_ERROR_CHECK(esp_now_register_send_cb(on_data_sent));
#endif

        std::array<uint8_t, 6> bcast = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        ensure_peer(bcast.data());

        for (int i = 0; i < KNOWN_ESPNOW_DEVICES_COUNT; i++) {
            if (strcmp(KNOWN_ESPNOW_DEVICES[i].name, "TRUMA") == 0) {
                memcpy(s_truma_mac.data(), KNOWN_ESPNOW_DEVICES[i].mac, 6);
                ensure_peer(s_truma_mac.data());
            }
        }

        ESP_LOGI(TAG, "ESP-NOW Master aktiv (MAC-Registry + Diagnose-Log).");
        broadcast_time_sync();
    }
    static void clear_diag_logs() {
        if (!s_mutex) return;
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        for (int i = 0; i < MAX_DIAG_LOGS; i++) {
            s_diag_logs.at(i).used = false;
        }
        s_total_tx_fail = 0;
        for (int i = 0; i < MAX_PEERS; i++) {
            s_peers.at(i).tx_fail_count = 0;
        }
        push_diag_log_locked(false, "Fehlerzaehler & Log manuell zurueckgesetzt");
        xSemaphoreGive(s_mutex);
    }

    static void broadcast_time_sync() {
        time_t now;
        struct tm ti;
        time(&now);
        localtime_r(&now, &ti);

        TimeSyncPayload payload = {};
        payload.timestamp = static_cast<uint32_t>(now);
        payload.stunde    = static_cast<uint8_t>(ti.tm_hour);
        payload.minute    = static_cast<uint8_t>(ti.tm_min);
        payload.sekunde   = static_cast<uint8_t>(ti.tm_sec);
        payload.tag       = static_cast<uint8_t>(ti.tm_mday);
        payload.monat     = static_cast<uint8_t>(ti.tm_mon + 1);
        payload.jahr      = static_cast<uint16_t>(ti.tm_year + 1900);
        payload.wochentag = static_cast<uint8_t>(ti.tm_wday);

        std::array<uint8_t, 6> bcast = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        esp_err_t err = send_raw_espnow(bcast.data(), reinterpret_cast<const uint8_t*>(&payload), sizeof(payload));
        if (err != ESP_OK && s_mutex) {
            xSemaphoreTake(s_mutex, portMAX_DELAY);
            push_diag_log_locked(true, "TimeSync Broadcast Fehler: %s", esp_err_to_name(err));
            xSemaphoreGive(s_mutex);
        }
    }

    static void send_truma_command(const char* key, const char* val) {
        std::array<char, 112> msg = {};
        int len = snprintf(msg.data(), msg.size(), "TRUMA:CMD;%s;%s;;\n", key, val);
        if (len <= 0) return;

        std::array<uint8_t, 6> target = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        if (s_has_truma_mac) {
            target = s_truma_mac;
        }
        xSemaphoreGive(s_mutex);

        esp_err_t err = send_raw_espnow(target.data(), reinterpret_cast<const uint8_t*>(msg.data()), len);
        if (err != ESP_OK && s_mutex) {
            xSemaphoreTake(s_mutex, portMAX_DELAY);
            push_diag_log_locked(true, "CMD-Sendefehler (%s): %s", key, esp_err_to_name(err));
            xSemaphoreGive(s_mutex);
        }
    }

    static WoMoModulData get_truma_data(bool& is_online) {
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        uint32_t now_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        if (s_truma_online && (now_ms - s_truma_last_rx_ms) > 20000) {
            s_truma_online = false;
            snprintf(s_truma_data.status_text, sizeof(s_truma_data.status_text), "Offline (Timeout)");
            push_diag_log_locked(true, "Timeout: Truma-Slave seit >20s nicht erreichbar");
        }
        is_online = s_truma_online;
        WoMoModulData copy = s_truma_data;
        xSemaphoreGive(s_mutex);
        return copy;
    }

    static void get_truma_extra(char* nacht_out, size_t n_len, char* timer_out, size_t t_len, char* comfort_out, size_t c_len, char* ip_out = nullptr, size_t ip_len = 0) {
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        snprintf(nacht_out, n_len, "%s", s_truma_nacht.data());
        snprintf(timer_out, t_len, "%s", s_truma_timer.data());
        snprintf(comfort_out, c_len, "%s", s_truma_comfort.data());
        if (ip_out && ip_len > 0) snprintf(ip_out, ip_len, "%s", s_truma_ip.data());
        xSemaphoreGive(s_mutex);
    }

    static int get_peers_json(char* out_buf, size_t max_len, int& active_count) {
        xSemaphoreTake(s_mutex, portMAX_DELAY);
        uint32_t now_ms = xTaskGetTickCount() * portTICK_PERIOD_MS;
        active_count = 0;

        size_t offset = snprintf(out_buf, max_len, "[");
        bool first = true;

        for (int i = 0; i < MAX_PEERS; i++) {
            if (!s_peers.at(i).used) continue;
            if (s_peers.at(i).online && (now_ms - s_peers.at(i).last_rx_ms) > 20000) {
                s_peers.at(i).online = false;
                push_diag_log_locked(true, "Peer %s Timeout (>20s ohne Paket)", s_peers.at(i).name.data());
            }
            if (s_peers.at(i).online) active_count++;

            int age_sec = (s_peers.at(i).last_rx_ms > 0) ? (int)((now_ms - s_peers.at(i).last_rx_ms) / 1000) : -1;
            int written = snprintf(out_buf + offset, max_len - offset,
                "%s{\"name\":\"%s\",\"hw\":\"%s\",\"mac\":\"" MACSTR "\",\"online\":%s,\"age\":%d,\"rx\":%lu,\"tx_err\":%lu,\"rssi\":%d}",
                first ? "" : ",",
                s_peers.at(i).name.data(),
                s_peers.at(i).hw_type.data(),
                MAC2STR(s_peers.at(i).mac.data()),
                s_peers.at(i).online ? "true" : "false",
                age_sec,
                (unsigned long)s_peers.at(i).rx_count,
                (unsigned long)s_peers.at(i).tx_fail_count,
                s_peers.at(i).rssi
            );
            if (written < 0 || offset + (size_t)written >= max_len - 10) break;
            offset += written;
            first = false;
        }
        snprintf(out_buf + offset, max_len - offset, "]");
        xSemaphoreGive(s_mutex);
        return active_count;
    }

    static void get_diag_json(char* out_buf, size_t max_len) {
        uint8_t primary_chan = 0;
        wifi_second_chan_t second_chan = WIFI_SECOND_CHAN_NONE;
        esp_wifi_get_channel(&primary_chan, &second_chan);

        uint8_t my_mac[6] = {};
        esp_wifi_get_mac(WIFI_IF_STA, my_mac);

        xSemaphoreTake(s_mutex, portMAX_DELAY);
        size_t offset = snprintf(out_buf, max_len,
            "{\"ch\":%u,\"mac\":\"" MACSTR "\",\"tx_ok\":%lu,\"tx_fail\":%lu,\"logs\":[",
            primary_chan,
            MAC2STR(my_mac),
            (unsigned long)s_total_tx_ok,
            (unsigned long)s_total_tx_fail
        );
        bool first = true;
        for (int i = 0; i < MAX_DIAG_LOGS; i++) {
            if (!s_diag_logs.at(i).used) continue;
            int written = snprintf(out_buf + offset, max_len - offset,
                "%s{\"t\":\"%s\",\"err\":%s,\"msg\":\"%s\"}",
                first ? "" : ",",
                s_diag_logs.at(i).time_str,
                s_diag_logs.at(i).is_error ? "true" : "false",
                s_diag_logs.at(i).text
            );
            if (written < 0 || offset + (size_t)written >= max_len - 10) break;
            offset += written;
            first = false;
        }
        snprintf(out_buf + offset, max_len - offset, "]}");
        xSemaphoreGive(s_mutex);
    }
};

#endif // ESP_NOW_MASTER_HPP






