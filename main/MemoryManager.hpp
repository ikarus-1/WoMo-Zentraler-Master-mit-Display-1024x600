// ===========================================================================
// ===  SYSTEM: MEMORY MANAGER HEADER (MemoryManager.hpp) - Rev. 01.00.00  ===
// ===  PHILOSOPHIE: 2-Zonen-Speichermanagement (SPA) Definitionen	   ===
// ===  by ikarus-1, alias P.Reinhardt                                     ===
// ===========================================================================
#pragma once

#include <cstdint>
#include <cstring>
#include <new>
#include "esp_err.h"
#include "esp_log.h"
#include "config.h"

// Alle 18 Module aus ALL_MODULES_MATRIX (aus config.h)
enum class ActiveZoneB {
    NONE = 0,
    TRUMA,
    LICHT,
    STROMNETZ,
    WASSER,
    FREEZER,
    BATTERIE,
    KLIMA,
    SOLAR,
    ALARM,
    GAS,
    NEIGUNGSMESSER,
    TPMS,
    SONSTIGES,
    TEST_2,
    TEST_3,
    SETTINGS,
    ESPNOW,
    ADMIN
};

class MemoryManager {
private:
    static inline const char* TAG = "MEM_MGR";
    static WoMoModulData* zone_b_ptr;
    static ActiveZoneB current_zone_b;

public:
    static void init() {
        zone_b_ptr = nullptr;
        current_zone_b = ActiveZoneB::NONE;
        ESP_LOGI(TAG, "2-Zonen SPA MemoryManager initialisiert (Zero-Fragmentation).");
    }

    static esp_err_t loadZoneB(ActiveZoneB new_zone) {
        if (current_zone_b == new_zone) return ESP_OK;

        if (zone_b_ptr != nullptr) {
            delete zone_b_ptr;
            zone_b_ptr = nullptr;
        }

        if (new_zone == ActiveZoneB::NONE) {
            current_zone_b = ActiveZoneB::NONE;
            return ESP_OK;
        }

        zone_b_ptr = new (std::nothrow) WoMoModulData();
        if (zone_b_ptr == nullptr) {
            current_zone_b = ActiveZoneB::NONE;
            return ESP_ERR_NO_MEM;
        }

        std::memset(zone_b_ptr, 0, sizeof(WoMoModulData));
        current_zone_b = new_zone;
        return ESP_OK;
    }

    static WoMoModulData* getZoneBPtr() { return zone_b_ptr; }
    static ActiveZoneB getCurrentZoneB() { return current_zone_b; }
};



