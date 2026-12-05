// ======================================================================================
// MASTER-ZENTRALE CONFIGURATION SHEET - Rev. 1.01.00 (DIE EINE QUELLE DER WAHRHEIT)  ===
// SYSTEM: ESP-IDF V5.x (NATIV) | TARGET: GUITION 7" ESP32-P4/C6 (1024x600)           ===
// by ikarus-1, alias P.Reinhardt                                                     ===
// ======================================================================================
#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>
#include "secrets.h"

#define SYSTEM_REVISION "01.01.00"

// ==============================================================================
// 1. HARDWARE-ZIELPLATTFORM & MULTI-NETZWERK SCAN-KONZEPT (2.4 GHz)
// ==============================================================================
#define TARGET_GUITION_1024_600_LANDSCAPE

#define KNOWN_WIFI_NETWORKS_COUNT 3

struct WiFiNetworkProfile {
    const char* ssid;
    const char* password;
};

inline constexpr WiFiNetworkProfile KNOWN_WIFI_PROFILES[KNOWN_WIFI_NETWORKS_COUNT] = {
    { SECRET_WIFI_NET1_24G_SSID, SECRET_WIFI_NET1_24G_PASS },
    { SECRET_WIFI_NET2_24G_SSID, SECRET_WIFI_NET2_24G_PASS },
    { SECRET_WIFI_NET3_24G_SSID, SECRET_WIFI_NET3_24G_PASS }
};

#define WIFI_AP_SSID               SECRET_DISPLAY_AP_SSID
#define WIFI_AP_PASSWORD           SECRET_DISPLAY_AP_PASS
#define WIFI_AP_IP                 "192.168.4.1"
#define WIFI_NOW_CHANNEL           1
#define WIFI_STA_SEARCH_TIMEOUT_MS 30000   // 30 Sek. Suche vor Aktivierung des Display-AP
#define WIFI_RECONNECT_RETRY_MS    30000   // 30 Sek. Reconnect-Fenster bei Verbindungsabbruch

// ==============================================================================
// 1.1 ZENTRALE ESP-NOW GERÄTE- & MAC-TABELLE (PLATZHALTER -> MIT ESPCONNECT FÜLLEN)
// ==============================================================================
struct EspNowDeviceEntry {
    const char* name;
    const char* hw_type;
    uint8_t mac[6];
    bool is_master;
};

inline constexpr int KNOWN_ESPNOW_DEVICES_COUNT = 7;

inline constexpr EspNowDeviceEntry KNOWN_ESPNOW_DEVICES[KNOWN_ESPNOW_DEVICES_COUNT] = {
    // Name           Hardware-Typ              MAC-Adresse (STA-MAC eintragen)       is_master
    { "MASTER",       "Guition 7\" P4/C6",      {0x7C, 0x0C, 0x5F, 0xD9, 0x6B, 0x34}, true  }, // Haupt-Display WoMo
    { "TEST-MASTER",  "ESP32-S3 /CYD 240x320",  {0xD4, 0x8A, 0xFC, 0xA8, 0x47, 0xD8}, true  }, // Schreibtisch Test-Master
    { "Test-TRUMA",   "ESP32-D0DW-V3",          {0xEC, 0xE3, 0x34, 0xB2, 0xCF, 0xE4}, false }, // Test-Truma iNet / CP Plus Slave
    { "TRUMA",        "ESP32-S3 16mb/8mb",      {0x24, 0x6F, 0x28, 0x00, 0x00, 0x04}, false }, // Truma iNet / CP Plus Slave
    { "C3-1",         "ESP32-C3-1 SuperMini",   {0x44, 0xb1, 0x76, 0x08, 0x2a, 0x3c}, false }, // Slave Node 1 (z.B. Wasser/Tanks)
    { "C3-2",         "ESP32-C3-2 SuperMini",   {0x44, 0xb1, 0x76, 0x07, 0xa8, 0x7c}, false }, // Slave Node 2 (z.B. Licht/Relais)
    { "C3-3",         "ESP32-C3-3 SuperMini",   {0x44, 0xb1, 0x76, 0x07, 0xce, 0xa4}, false }  // Slave Node 3 (z.B. Batterie/Klima)
};

// Kompatibilitäts-Aliase für bestehende Referenzen
inline constexpr uint8_t MAC_MASTER_PRIO_1[6] = {
    KNOWN_ESPNOW_DEVICES[0].mac[0], KNOWN_ESPNOW_DEVICES[0].mac[1], KNOWN_ESPNOW_DEVICES[0].mac[2],
    KNOWN_ESPNOW_DEVICES[0].mac[3], KNOWN_ESPNOW_DEVICES[0].mac[4], KNOWN_ESPNOW_DEVICES[0].mac[5]
};
inline constexpr uint8_t MAC_MASTER_PRIO_2[6] = {
    KNOWN_ESPNOW_DEVICES[1].mac[0], KNOWN_ESPNOW_DEVICES[1].mac[1], KNOWN_ESPNOW_DEVICES[1].mac[2],
    KNOWN_ESPNOW_DEVICES[1].mac[3], KNOWN_ESPNOW_DEVICES[1].mac[4], KNOWN_ESPNOW_DEVICES[1].mac[5]
};

// ==============================================================================
// 2. ERGONOMISCHE GEOMETRIE-MATRIX (EXAKT 1024x600 LANDSCAPE)
// ==============================================================================
inline constexpr int V_SCREEN_WIDTH   = 1024;
inline constexpr int V_SCREEN_HEIGHT  = 600;

inline constexpr int ZONE_1_APP_Y_START = 0;
inline constexpr int ZONE_1_APP_HEIGHT  = 506;
inline constexpr int ZONE_2_NAV_Y_START = 508;
inline constexpr int ZONE_2_NAV_HEIGHT  = 88;

inline constexpr int NAV_BTN_HOME_W   = 110;
inline constexpr int NAV_BTN_PFEIL_W  = 52;
inline constexpr int NAV_MODUL_TAB_W  = 127;
inline constexpr int NAV_VISIBLE_TABS = 6;
inline constexpr int NAV_GAP          = 4;

// ==============================================================================
// 3. DIE ZENTRALE MODUL-MATRIX (18 Kacheln - Einzige System-Quelle!)
// ==============================================================================
//     Modul                Name             Tab-ID     Reihenfolge   Aktiv=1
//                                                      im Karussel   Inaktiv=0
    #define ALL_MODULES_MATRIX \
      MODUL_EINTRAG(Truma,          "TRUMA",          "truma",          1,  1) \
      MODUL_EINTRAG(Licht,          "LICHT",          "licht",          2,  1) \
      MODUL_EINTRAG(Stromnetz,      "STROMNETZ",      "stromnetz",      3,  1) \
      MODUL_EINTRAG(Wasser,         "WASSER",         "wasser",         4,  1) \
      MODUL_EINTRAG(Freezer,        "FREEZER",        "freezer",        5,  1) \
      MODUL_EINTRAG(Batterie,       "BATTERIE",       "batterie",       6,  1) \
      MODUL_EINTRAG(Klima,          "KLIMA",          "klima",          7,  1) \
      MODUL_EINTRAG(Solar,          "SOLAR",          "solar",          8,  1) \
      MODUL_EINTRAG(Alarm,          "ALARM",          "alarm",          9,  1) \
      MODUL_EINTRAG(Gas,            "GAS",            "gas",            10, 1) \
      MODUL_EINTRAG(Neigungsmesser, "NEIGUNGSMESSER", "neigungsmesser", 11, 1) \
      MODUL_EINTRAG(Tpms,           "TPMS",           "tpms",           12, 1) \
      MODUL_EINTRAG(Sonstiges,      "SONSTIGES",      "sonstiges",      13, 1) \
      MODUL_EINTRAG(Test_2,         "TEST_2",         "test_2",         14, 1) \
      MODUL_EINTRAG(Test_3,         "TEST_3",         "test_3",         15, 1) \
      MODUL_EINTRAG(Settings,       "EINSTELLUNGEN",  "settings",       16, 1) \
      MODUL_EINTRAG(EspNow,         "ESP-NOW",        "espnow",         17, 1) \
      MODUL_EINTRAG(Admin,          "ADMIN",          "admin",          18, 1)

#define MODUL_EINTRAG(sw, name, tab, prio, active) inline constexpr int PRIO_##sw = prio;
ALL_MODULES_MATRIX
#undef MODUL_EINTRAG

#define MODUL_EINTRAG(sw, name, tab, prio, active) \
  inline bool IS_ACTIVE_##sw() { return (active == 1); }
ALL_MODULES_MATRIX
#undef MODUL_EINTRAG

#define MODUL_EINTRAG(sw, name, tab, prio, active) +1
inline constexpr int MAX_THEORETISCHE_MODULE = 0 ALL_MODULES_MATRIX ;
inline constexpr int ANZAHL_MODULE            = MAX_THEORETISCHE_MODULE;
#undef MODUL_EINTRAG

// ==============================================================================
// 4. THE UNIFIED DATA FRAMEWORK (Das maximale Norm-Gerüst für alle Module)
// ==============================================================================
struct WoMoModulData {
    float ist_werte[6];
    float soll_werte[4];
    float offsets[4];
    int betriebs_modi[4];
    bool schalter[6];
    int ampel_status_id;
    bool alarm_aktiv;
    char status_text[64];
};

// ==============================================================================
// 5. ZENTRALE MODUL-DEFAULTS & PROZESS-PARAMETER
// ==============================================================================

// --- 5.1 Sicherheit, Rechte & Web-Auth ---
inline const char* const ADMIN_NUMPAD_CODE         = "256702";
constexpr const char* ADMIN_OTA_PIN = SECRET_ADMIN_OTA_PIN;
inline const char* const HTTP_WEB_USER             = SECRET_DISPLAY_WEB_USER;
inline const char* const HTTP_WEB_PASS             = SECRET_DISPLAY_WEB_PASS;
inline constexpr int ALARM_DELAY_EXIT_SEC          = 60;
inline constexpr int ALARM_DELAY_ENTRY_SEC         = 60;
inline constexpr int DEBOUNCE_DELAY_MS             = 350;
inline constexpr int VAR_ASTRO_OFFSET              = 30;

// --- 5.2 Truma Combi Defaults ---
inline constexpr float DEFAULT_TRUMA_TEMP_SOLL     = 21.0f;  // °C (0.0 = AUS, 5.0 - 30.0 = EIN)
inline constexpr float DEFAULT_TRUMA_TEMP_MIN      = 5.0f;   // °C
inline constexpr float DEFAULT_TRUMA_TEMP_MAX      = 30.0f;  // °C
inline constexpr float DEFAULT_TRUMA_TEMP_OFFSET   = 0.0f;   // °C Sensor-Kalibrierung
inline constexpr int   DEFAULT_TRUMA_WATER_MODE    = 0;      // 0=AUS, 1=ECO (40°C), 2=HOT (60°C), 3=BOOST
inline constexpr int   DEFAULT_TRUMA_FAN_MODE      = 0;      // 0=OFF, 1=ECO, 2=HIGH, 3..10=VENT
inline constexpr int   DEFAULT_TRUMA_ENERGY_MODE   = 0;      // 0=GAS, 1=MIX1, 2=MIX2, 3=EL1, 4=EL2

// --- 5.3 Wasser & Tanks Defaults ---
inline constexpr float VAR_TANK_FRISCH_MAX_VOL     = 100.0f; // Liter
inline constexpr float VAR_TANK_ABWASSER_MAX_VOL   = 90.0f;  // Liter
inline constexpr float VAR_FRISCH_GELB             = 50.0f;  // % Warnung
inline constexpr float VAR_FRISCH_ROT              = 25.0f;  // % Kritisch
inline constexpr float VAR_ABWASSER_GELB           = 70.0f;  // % Warnung
inline constexpr float VAR_ABWASSER_ROT            = 90.0f;  // % Kritisch

// --- 5.4 Batterie & Energie Defaults ---
inline constexpr int   VAR_BATT_TYP                = 3;      // 1=Blei, 2=AGM, 3=LiFePO4
inline constexpr float VAR_BATT_GESAMT_KAP_AH      = 90.0f;  // Ah
inline constexpr float VAR_BATT_VOLT_GELB          = 12.4f;  // V
inline constexpr float VAR_BATT_VOLT_ROT           = 11.8f;  // V

// --- 5.5 Netzstrom & Prepaid-Monitor Defaults ---
inline constexpr float DEFAULT_STROM_PREIS_KWH     = 0.45f;  // EUR pro kWh
inline constexpr float DEFAULT_STROM_LIMIT_A       = 16.0f;  // Ampere Absicherung Campingplatz
inline constexpr float DEFAULT_STROM_PREPAID_EUR   = 20.00f; // EUR Startguthaben

// --- 5.6 Freezer / Kühlschrank Defaults ---
inline constexpr float DEFAULT_FREEZER_KUEHL_SOLL  = 5.0f;   // °C
inline constexpr float DEFAULT_FREEZER_GEFR_SOLL   = -18.0f; // °C
inline constexpr int   DEFAULT_FREEZER_LUEFTER     = 1;      // 0=AUS, 1=AUTO, 2=MAX

// --- 5.7 Logging & Telemetrie Schwellwerte ---
inline constexpr float LOG_TRIGGER_TANK_DELTA      = 1.0f;
inline constexpr float LOG_TRIGGER_BATT_DELTA      = 0.1f;
inline constexpr float LOG_IMU_VIBRATION_THRESHOLD = 0.15f;

// --- 5.8 Telegram Alarming ---
inline const char* const TELEGRAM_BOT_TOKEN        = SECRET_TELEGRAM_TOKEN;
inline const char* const TELEGRAM_CHAT_ID          = SECRET_TELEGRAM_CHAT_ID;

// ==============================================================================
// 6. UNIFIED ESP-NOW NETWORK STRUCTURES (Exakt 12 Bytes gemäß Pflichtenheft)
// ==============================================================================
struct __attribute__((packed)) TimeSyncPayload {
    uint32_t timestamp; // 4 Bytes
    uint8_t  stunde;    // 1 Byte
    uint8_t  minute;    // 1 Byte
    uint8_t  sekunde;   // 1 Byte
    uint8_t  tag;       // 1 Byte
    uint8_t  monat;     // 1 Byte
    uint16_t jahr;      // 2 Bytes
    uint8_t  wochentag; // 1 Byte  -> Summe = 12 Bytes
};
static_assert(sizeof(TimeSyncPayload) == 12, "TimeSyncPayload muss exakt 12 Bytes sein!");

#endif // CONFIG_H

