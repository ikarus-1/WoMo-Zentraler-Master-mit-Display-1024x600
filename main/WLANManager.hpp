// ==========================================================================================
// SYSTEM: WLAN-MANAGER & SNTP ZEIT-SERVER (WLANManager.hpp) - Rev. 01.09.00               ===
// PHILOSOPHIE: Wählt automatisch das stärkste bekannte WLAN; Notfall-AP nur bei Ausfall  ===
// by ikarus-1, alias P.Reinhardt                                                         ===
// ==========================================================================================
#ifndef WLAN_MANAGER_HPP
#define WLAN_MANAGER_HPP

#include "freertos/FreeRTOS.h"
#define INCLUDE_vTaskDelay 1
#include "freertos/task.h"
#if CONFIG_IDF_TARGET_ESP32P4
    #include "esp_wifi_remote.h"
#else
    #include "esp_wifi.h"
#endif
#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_sntp.h"
#include "config.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <string>

class WLANManager {
private:
    static inline const char* TAG = "W_MGR";

    esp_netif_t* m_sta_netif    = nullptr;
    esp_netif_t* m_ap_netif     = nullptr;
    bool m_sta_netif_started    = false;
    bool m_sntp_started         = false;

    bool m_sta_connected        = false;
    bool m_connecting           = false;
    bool m_ap_active            = false;
    bool m_emergency_mode       = false;
    uint32_t m_boot_timestamp       = 0;
    uint32_t m_disconnect_timestamp = 0;
    uint32_t m_last_scan_timestamp  = 0;
    std::string m_active_ssid       = "SUCHE WLAN...";

    void start_sntp_berlin() {
        setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1);
        tzset();
        if (m_sntp_started) return;
        m_sntp_started = true;
        esp_sntp_setoperatingmode(ESP_SNTP_OPMODE_POLL);
        esp_sntp_setservername(0, "de.pool.ntp.org");
        esp_sntp_setservername(1, "pool.ntp.org");
        esp_sntp_init();
        ESP_LOGI(TAG, "SNTP Zeitserver (Europe/Berlin) gestartet.");
    }

    esp_netif_t* resolve_sta_netif() {
        if (m_sta_netif != nullptr) return m_sta_netif;
        m_sta_netif = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
        if (m_sta_netif == nullptr) {
            m_sta_netif = esp_netif_create_default_wifi_sta();
        }
        if (m_sta_netif != nullptr) {
            ESP_LOGI(TAG, "STA netif erstellt: %p (ifkey: %s)", m_sta_netif, esp_netif_get_ifkey(m_sta_netif));
        }
        return m_sta_netif;
    }

    static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) {
        WLANManager* instance = static_cast<WLANManager*>(arg);

        if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_CONNECTED) {
            instance->m_connecting = true;
            instance->m_last_scan_timestamp = xTaskGetTickCount() * portTICK_PERIOD_MS;

            esp_netif_t* netif = instance->resolve_sta_netif();
            uint8_t mac[6] = {};
            esp_wifi_get_mac(WIFI_IF_STA, mac);
            ESP_LOGI(TAG, "STA verbunden (MAC %02x:%02x:%02x:%02x:%02x:%02x) -> starte DHCP...",
                     mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
            if (netif != nullptr) {
                esp_netif_set_mac(netif, mac);
                if (!instance->m_sta_netif_started) {
                    esp_netif_action_start(netif, nullptr, 0, nullptr);
                    instance->m_sta_netif_started = true;
                }
                esp_netif_action_connected(netif, nullptr, 0, nullptr);
                esp_netif_dhcpc_start(netif);
            }
        }
        else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
            wifi_event_sta_disconnected_t* disc = static_cast<wifi_event_sta_disconnected_t*>(event_data);
            instance->m_sta_connected = false;
            instance->m_connecting = false;
            if (instance->m_disconnect_timestamp == 0) {
                instance->m_disconnect_timestamp = xTaskGetTickCount() * portTICK_PERIOD_MS;
            }
            if (!instance->m_ap_active) {
                instance->m_active_ssid = "SUCHE WLAN...";
            }
            ESP_LOGW(TAG, "STA getrennt (Grund: %d). Reconnect...", disc->reason);
            esp_wifi_connect();
        }
        else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
            ip_event_got_ip_t* event = static_cast<ip_event_got_ip_t*>(event_data);
            instance->m_sta_connected = true;
            instance->m_connecting = false;
            instance->m_disconnect_timestamp = 0;
            instance->m_emergency_mode = false;
            instance->start_sntp_berlin();

            if (instance->m_ap_active) {
                instance->m_ap_active = false;
                esp_wifi_set_mode(WIFI_MODE_STA);
                ESP_LOGI(TAG, "Router wieder erreichbar -> Notfall-AP deaktiviert.");
            }

            wifi_ap_record_t ap_info;
            if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK) {
                instance->m_active_ssid = std::string(reinterpret_cast<char*>(ap_info.ssid));
                ESP_LOGI(TAG, "Verbunden mit '%s' (RSSI: %d dBm, Kanal %d) | IP: " IPSTR,
                         instance->m_active_ssid.c_str(), ap_info.rssi, ap_info.primary, IP2STR(&event->ip_info.ip));
            } else {
                ESP_LOGI(TAG, "STA bezog IP-Adresse: " IPSTR, IP2STR(&event->ip_info.ip));
            }
        }
    }
    void start_fallback_ap() {
        if (m_ap_active) return;
        m_ap_active = true;
        m_emergency_mode = true;
        m_active_ssid = std::string(WIFI_AP_SSID);

        ESP_LOGW(TAG, "Kein WLAN erreichbar -> Aktiviere Notfall-AP '%s' (%s)", WIFI_AP_SSID, WIFI_AP_IP);

        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));

        if (m_ap_netif == nullptr) {
            m_ap_netif = esp_netif_get_handle_from_ifkey("WIFI_AP_DEF");
            if (m_ap_netif == nullptr) {
                m_ap_netif = esp_netif_create_default_wifi_ap();
            }
            if (m_ap_netif != nullptr) {
                esp_netif_ip_info_t ip_info = {};
                ip_info.ip.addr      = esp_ip4addr_aton(WIFI_AP_IP);
                ip_info.gw.addr      = esp_ip4addr_aton(WIFI_AP_IP);
                ip_info.netmask.addr = esp_ip4addr_aton("255.255.255.0");
                esp_netif_dhcps_stop(m_ap_netif);
                esp_netif_set_ip_info(m_ap_netif, &ip_info);
                esp_netif_dhcps_start(m_ap_netif);
            }
        }

        wifi_config_t ap_config = {};
        strncpy(reinterpret_cast<char*>(ap_config.ap.ssid), WIFI_AP_SSID, sizeof(ap_config.ap.ssid) - 1);
        strncpy(reinterpret_cast<char*>(ap_config.ap.password), WIFI_AP_PASSWORD, sizeof(ap_config.ap.password) - 1);
        ap_config.ap.max_connection = 4;
        ap_config.ap.authmode = WIFI_AUTH_WPA2_PSK;
        ap_config.ap.channel = WIFI_NOW_CHANNEL;

        ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &ap_config));
    }

public:
    WLANManager() = default;
    ~WLANManager() = default;

    void init() {
        setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1);
        tzset();
#if !CONFIG_IDF_TARGET_ESP32P4
        m_sta_netif = esp_netif_create_default_wifi_sta();
        m_sta_netif_started = true;
#endif

        wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
        ESP_ERROR_CHECK(esp_wifi_init(&cfg));

        ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, this, nullptr));
        ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, this, nullptr));

        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
        ESP_ERROR_CHECK(esp_wifi_start());
        esp_wifi_set_ps(WIFI_PS_NONE);

        vTaskDelay(pdMS_TO_TICKS(1000));
        resolve_sta_netif();

        m_boot_timestamp = xTaskGetTickCount() * portTICK_PERIOD_MS;
        if (!m_sta_connected && !m_connecting) {
            trigger_multi_scan_connect();
        }
    }

    void trigger_multi_scan_connect() {
        m_last_scan_timestamp = xTaskGetTickCount() * portTICK_PERIOD_MS;
        ESP_LOGI(TAG, "Scanne Äther nach stärkstem bekannten WLAN (%d Profile)...", KNOWN_WIFI_NETWORKS_COUNT);

        wifi_scan_config_t scan_config = {};
        scan_config.show_hidden = true;

        if (esp_wifi_scan_start(&scan_config, true) == ESP_OK) {
            uint16_t number_of_ap = 20;
            wifi_ap_record_t* ap_records = static_cast<wifi_ap_record_t*>(calloc(number_of_ap, sizeof(wifi_ap_record_t)));
            if (ap_records == nullptr) {
                ESP_LOGE(TAG, "Kein Heap für Scan-Ergebnisse!");
                return;
            }

            esp_wifi_scan_get_ap_records(&number_of_ap, ap_records);

            int best_profile_idx = -1;
            int8_t best_rssi = -127;
            uint8_t best_channel = 1;

            for (int i = 0; i < KNOWN_WIFI_NETWORKS_COUNT; i++) {
                if (KNOWN_WIFI_PROFILES[i].ssid == nullptr || strlen(KNOWN_WIFI_PROFILES[i].ssid) == 0) continue;

                for (int j = 0; j < number_of_ap; j++) {
                    if (strcmp(KNOWN_WIFI_PROFILES[i].ssid, reinterpret_cast<char*>(ap_records[j].ssid)) == 0) {
                        ESP_LOGI(TAG, "Gefunden: '%s' | RSSI: %d dBm | Kanal %d",
                                 KNOWN_WIFI_PROFILES[i].ssid, ap_records[j].rssi, ap_records[j].primary);

                        if (ap_records[j].rssi > best_rssi) {
                            best_rssi = ap_records[j].rssi;
                            best_profile_idx = i;
                            best_channel = ap_records[j].primary;
                        }
                    }
                }
            }

            free(ap_records);

            if (best_profile_idx != -1) {
                ESP_LOGI(TAG, "Wähle stärkstes Netz: '%s' (%d dBm, Kanal %d) -> Verbinde...",
                         KNOWN_WIFI_PROFILES[best_profile_idx].ssid, best_rssi, best_channel);

                wifi_config_t sta_config = {};
                strncpy(reinterpret_cast<char*>(sta_config.sta.ssid), KNOWN_WIFI_PROFILES[best_profile_idx].ssid, sizeof(sta_config.sta.ssid) - 1);
                strncpy(reinterpret_cast<char*>(sta_config.sta.password), KNOWN_WIFI_PROFILES[best_profile_idx].password, sizeof(sta_config.sta.password) - 1);

                m_connecting = true;
                esp_wifi_set_config(WIFI_IF_STA, &sta_config);
                esp_wifi_connect();
                return;
            }

            ESP_LOGW(TAG, "Kein bekanntes WLAN in Reichweite.");
        }
    }

    void tick() {
        if (m_sta_connected) return;

        uint32_t now = xTaskGetTickCount() * portTICK_PERIOD_MS;
        uint32_t scan_interval = m_connecting ? 25000 : 10000;

        if ((now - m_last_scan_timestamp) > scan_interval) {
            m_connecting = false;
            trigger_multi_scan_connect();
        }

        uint32_t ref_time = (m_disconnect_timestamp != 0) ? m_disconnect_timestamp : m_boot_timestamp;
        if (!m_ap_active && (now - ref_time) > WIFI_STA_SEARCH_TIMEOUT_MS) {
            start_fallback_ap();
        }
    }

    bool is_connected() const { return m_sta_connected; }
    bool is_emergency() const { return m_emergency_mode; }
    std::string get_active_ssid() const { return m_active_ssid; }
};

#endif // WLAN_MANAGER_HPP


