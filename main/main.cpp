// ======================================================================================
// SYSTEM: MAIN BOOTLOADER & MULTICORE ENGINE (main.cpp) - Rev. 02.02.00 (Display)     ===
// PHILOSOPHIE: 100 % Nativer ESP-IDF C++ Core | Event-Driven ESP-NOW + WebSockets    ===
// ======================================================================================
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "nvs_flash.h"
#include "mdns.h"

#include "config.h"
#include "ConfigManager.hpp"
#include "MemoryManager.hpp"
#include "WLANManager.hpp"
#include "EspNowMaster.hpp"
#include "TelegramAlert.hpp"
#include "DisplayManager.hpp"

extern "C" void start_womo_webserver(void);
extern "C" void ws_broadcast_master_status(void);

static const char* TAG = "WOMO_MAIN";
static WLANManager g_wlan_manager;
static ConfigManager g_config_manager;

static void init_mdns_service() {
    if (mdns_init() == ESP_OK) {
        mdns_hostname_set("womo");
        mdns_instance_name_set("WoMo-Zentrale Master");
        mdns_service_add(nullptr, "_http", "_tcp", 80, nullptr, 0);
        ESP_LOGI(TAG, "mDNS aktiv: http://womo.local");
    }
}

static void master_telemetry_task(void* pvParameters) {
    (void)pvParameters;
    uint32_t tick_counter = 0;

    while (true) {
        g_wlan_manager.tick();
        ws_broadcast_master_status();

        tick_counter++;
        if (tick_counter >= 30) {
            tick_counter = 0;
            EspNowMaster::broadcast_time_sync();
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

extern "C" void app_main(void) {
    ESP_LOGI(TAG, "======================================================");
    ESP_LOGI(TAG, "STARTE WOHNMOBIL-ZENTRALE MASTER (%s)", SYSTEM_REVISION);
    ESP_LOGI(TAG, "======================================================");

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    g_config_manager.init();
    MemoryManager::init();

    g_wlan_manager.init();
    init_mdns_service();
    EspNowMaster::init();
    TelegramAlert::init();

    start_womo_webserver();

    // 7-Zoll MIPI-DSI Display & GT911 Touch starten
    DisplayManager::init(&g_wlan_manager);

    xTaskCreatePinnedToCore(
        master_telemetry_task,
        "master_telem",
        4096,
        nullptr,
        5,
        nullptr,
        0
    );

    ESP_LOGI(TAG, "Master-System betriebsbereit (http://womo.local).");
}



