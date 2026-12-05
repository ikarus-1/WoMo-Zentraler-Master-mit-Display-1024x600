// ===================================================================================
// TelegramAlert.HPP - Rev. 01.01.00                                               ===
// by ikarus-1, alias P.Reinhardt                                                  ===
// ===================================================================================
#ifndef TELEGRAM_ALERT_HPP
#define TELEGRAM_ALERT_HPP

#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "config.h"
#include <array>
#include <string>
#include <stdio.h>

class TelegramAlert {
private:
    static inline const char* TAG = "TG_MASTER";

    static std::string url_encode(const std::string& str) {
        std::string out;
        std::array<char, 8> hex = {};
        for (unsigned char c : str) {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' || c == '~') {
                out += static_cast<char>(c);
            } else {
                snprintf(hex.data(), hex.size(), "%%%02X", c);
                out += hex.data();
            }
        }
        return out;
    }

    static void send_task(void* pvParameters) {
        std::string* msgPtr = static_cast<std::string*>(pvParameters);
        if (msgPtr) {
            std::string url = "https://telegram.org" + std::string(TELEGRAM_BOT_TOKEN) +
                              "/sendMessage?chat_id=" + std::string(TELEGRAM_CHAT_ID) +
                              "&text=" + url_encode(*msgPtr);

            esp_http_client_config_t cfg = {};
            cfg.url = url.c_str();
            cfg.crt_bundle_attach = esp_crt_bundle_attach;
            cfg.timeout_ms = 8000;

            esp_http_client_handle_t client = esp_http_client_init(&cfg);
            if (client) {
                esp_err_t err = esp_http_client_perform(client);
                if (err == ESP_OK) {
                    ESP_LOGI(TAG, "Telegram erfolgreich gesendet (HTTP %d).", esp_http_client_get_status_code(client));
                } else {
                    ESP_LOGE(TAG, "Telegram Sendefehler: %s", esp_err_to_name(err));
                }
                esp_http_client_cleanup(client);
            }
            delete msgPtr;
        }
        vTaskDelete(nullptr);
    }

public:
    static void init() {
        ESP_LOGI(TAG, "Telegram-Alert-Service bereit (HTTPS-Master-Bridge).");
    }

    static void send_async(const std::string& text) {
        std::string* copy = new std::string(text);
        xTaskCreatePinnedToCore(send_task, "tg_send", 6144, copy, 3, nullptr, 0);
    }
};

#endif // TELEGRAM_ALERT_HPP

