# Autarke Wohnmobil-Zentrale (Master V-03)

**Autarkes, modulares Steuerungs- und Überwachungssystem für Reisemobile** auf Basis eines **ESP32-P4 / ESP32-C6** (Guition 7-Zoll Touch-Display, 1024×600 Pixel) und verteilter **ESP-NOW Slave-Knoten** (ESP32 WROOM-32, ESP32-S3, ESP32-C3).

> **Projekt-Philosophie:** *„Form follows Function – 100 % Autarkie & Ausfallsicherheit.“*  
> Alle Kernfunktionen arbeiten vollständig ohne Internetverbindung, ohne Cloud-Zwang und ohne externen Router über ein eigenes ESP-NOW Funknetz.

---

## System-Highlights

* **Dual-MCU Master-Hardware:**
  * **ESP32-P4:** Hochauflösende LVGL-Touch-Oberfläche (1024×600 Querformat, sonnenlichttauglicher High-Contrast-Mode, 3-Zonen-Layout mit Navigations-Karussell).
  * **ESP32-C6 Co-Prozessor:** Eigenständiger Funk-Coprozessor für ESP-NOW, WLAN (STA/AP) und Webserver über SDIO-Bridge.
* **Redundante Bedienung (Touch + Web-UI):**
  * Synchrones Web-Interface (`/ws` WebSocket) im identischen 1024×600 Design für Tablet, Smartphone oder Laptop – geschützt über HTTP Basic-Auth.
* **Intelligentes WLAN- & Havarie-Konzept:**
  * Automatische Suche nach bekannten 2,4-GHz-Netzwerken (Best-RSSI) mit nahtlosem Fallback auf den internen Notfall-Access-Point (`192.168.4.1`).
* **Zentrales Remote-OTA-Management:**
  * Drahtlose Firmware-Updates für den Master selbst sowie für alle angebundenen ESP-NOW-Slaves über den integrierten `/ota_proxy` (geschützt durch `ADMIN_OTA_PIN`).
* **Watchdog & Telegram-Alarme:**
  * Asynchrone Störungs- und Alarmmeldungen über Telegram (inkl. Anti-Spam-Cooldown) bei Internetverbindung.

---

## Zugehörige Repositories (Baukasten-System)

* **Master-Zentrale (dieses Repository):** `WoMo-Zentraler-Master-mit-Display-1024x600`
* **Universelle Slave-Kopiervorlage (WROOM / S3 / C3):** `WoMo-ESPNow-Slave-Template` *(in Vorbereitung / verlinkt)*
* **Truma Heizung/Klima Slave (LIN-Bus):** `WoMo-Truma-Slave` *(in Vorbereitung / verlinkt)*

*(Ausführliche System-Spezifikation und Architektur-Dokumentation befindet sich im Ordner [`docs/`](docs/).)*

---

## Schnellstart & Installation (ESP-IDF)

### 1. Zugangsdaten anlegen
Kopiere die Vorlage `main/secrets_example.h` nach `main/secrets.h` und hinterlege deine eigenen WLAN-Profile, Web-Zugangsdaten, `ADMIN_OTA_PIN` sowie optional deinen Telegram-Bot-Token:
```bash
cp main/secrets_example.h main/secrets.h
```
*(Die Datei `main/secrets.h` ist in `.gitignore` eingetragen und wird nicht mit veröffentlicht.)*

### 2. Ziel-Hardware & Partitionen
Das Projekt ist vorkonfiguriert für den **ESP32-P4** (`sdkconfig.defaults.esp32p4` und `partitions_p4.csv` mit Dual-OTA-Slots).

### 3. Kompilieren & Flashen
```bash
idf.py set-target esp32p4
idf.py build
idf.py -p COMx flash monitor
```

---
## Danksagung & Vorarbeiten (Credits)

Dieses Projekt wäre ohne die hervorragende Open-Source-Vorarbeit der Community nicht möglich gewesen. Ein besonderer Dank gilt:

* **[Havanti (`esphome-truma`)](https://github.com)** sowie allen dort beteiligten Mitwirkenden und Entwicklern (u. a. aus dem *WomoLIN / muccc*-Umfeld) für die Analyse, Dokumentation und Referenz-Implementierung des Truma iNet / LIN-Bus-Protokolls.
* Der **Espressif ESP-IDF & LVGL Community** für die stabilen Treiber- und Grafik-Bibliotheken auf dem ESP32-P4 / C6.

---

## Lizenz & Hinweis
Entwickelt von **ikarus-1 (P. Reinhardt)**. Nachbau und Anpassung für eigene Wohnmobil-Projekte ausdrücklich willkommen – der Einsatz an 12V-/230V-Bordnetzen sowie an Heizungs- und Gasanlagen erfolgt auf eigene Verantwortung.
