// ==============================================================================
// SYSTEM: CONFIG-MANAGER (ConfigManager.hpp) - Rev. 01.00.00 (Syntax Patch)  ===
// PHILOSOPHIE: LittleFS-Mounting & Absicherung der modules.json              ===
// by ikarus-1, alias P.Reinhardt                                             ===
// ==============================================================================
#ifndef CONFIG_MANAGER_HPP
#define CONFIG_MANAGER_HPP

#include "esp_littlefs.h"
#include "esp_log.h"
#include "esp_err.h"
#include "config.h"
#include <string.h>
#include <sys/unistd.h>
#include <sys/stat.h>
#include <cstdio>

class ConfigManager {
private:
    static inline const char* TAG = "CONF_MGR";
    const char* const CONFIG_PATH = "/storage/modules.json";
    bool m_fs_mounted = false;

public:
    ConfigManager() = default;
    ~ConfigManager() = default;

    esp_err_t init() {
        ESP_LOGI(TAG, "Mounte physische LittleFS Partition 'storage' (1MB)...");
        
        // C++20 Standardkonforme Null-Initialisierung zur Eliminierung aller Warnungen
        esp_vfs_littlefs_conf_t conf = {}; 
        conf.base_path = "/storage";
        conf.partition_label = "storage";
        conf.format_if_mount_failed = true;
        conf.dont_mount = false;

        esp_err_t ret = esp_vfs_littlefs_register(&conf);
        if (ret != ESP_OK) {
            if (ret == ESP_FAIL) {
                ESP_LOGE(TAG, "Kritisch: LittleFS Mount fehlgeschlagen.");
            } else if (ret == ESP_ERR_NOT_FOUND) {
                ESP_LOGE(TAG, "LittleFS Partition nicht in Partitionstabelle gefunden.");
            }
            return ret;
        }

        m_fs_mounted = true;
        size_t total = 0, used = 0;
        ret = esp_littlefs_info(conf.partition_label, &total, &used);
        if (ret == ESP_OK) {
            ESP_LOGI(TAG, "LittleFS initialisiert. Gesamt: %d Bytes, Belegt: %d Bytes", total, used);
        }

        check_and_create_default_config();
        return ESP_OK;
    }

    void check_and_create_default_config() {
        struct stat st;
        if (stat(CONFIG_PATH, &st) != 0) {
            ESP_LOGW(TAG, "modules.json fehlt im Flash. Erzeuge Defaults aus config.h...");
            FILE* f = fopen(CONFIG_PATH, "w");
            if (f == nullptr) {
                ESP_LOGE(TAG, "Datei-Schreibfehler im Dateisystem.");
                return;
            }
            
            fprintf(f, "{\"modules\":[");
            #define MODUL_EINTRAG(sw, name, tab, prio, active) \
                fprintf(f, "{\"id\":%d,\"name\":\"%s\",\"active\":%d},", prio, name, active);
            ALL_MODULES_MATRIX
            #undef MODUL_EINTRAG
            
            fseek(f, -1, SEEK_CUR);
            fprintf(f, "]}");
            fclose(f);
            ESP_LOGI(TAG, "Werkseinstellungen erfolgreich in LittleFS gesichert.");
        } else {
            ESP_LOGI(TAG, "modules.json im Flash validiert.");
        }
    }

    bool is_mounted() const { return m_fs_mounted; }
};

#endif // CONFIG_MANAGER_HPP
