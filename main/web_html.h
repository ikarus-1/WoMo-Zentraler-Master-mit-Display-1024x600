// ===================================================================================
// SYSTEM: FRONTEND ENGINE (web_html.h) - Rev. 01.02.00 (1024x600 QUERFORMAT FIX)  ===
// PHILOSOPHIE: Starres Pixel-Layout (1024x600) + ESP-NOW Live-Monitor & Diagnose  ===
// by ikarus-1, alias P.Reinhardt                                                  ===
// ===================================================================================
#ifndef WEB_HTML_H
#define WEB_HTML_H

#include <string>
#include <vector>
#include "modules/truma/truma_web_part1.h"
#include "modules/truma/truma_web_part2.h"
#include "modules/truma/truma_web_part3.h"
#include "modules/truma/truma_web_part4.h"

struct RuntimeModul {
    std::string name;
    std::string tab;
    int status;
};

inline std::string getLichtHTML() {
    return "<div id='view-licht' class='view-panel'>"
           "<div class='status-header'><span class='header-title'>WOMO LICHT - MASTER STREAM</span><span class='net-status'>AKTIV</span></div>"
           "<div class='card card-grow' style='align-items:center;'>"
           "<h2 style='margin-bottom:20px;'>KREIS 1 - EINGANG / AUSSEN</h2>"
           "<button class='btn' style='width:240px; height:70px; font-size:16px;' onclick=\"sendAction(1,true)\">UMSCHALTEN</button>"
           "</div></div>";
}

inline std::string getEspNowMonitorHTML() {
    return "<div id='view-espnow' class='view-panel'>"
           "<div class='status-header'>"
           "<span class='header-title'>ESP-NOW VERBINDUNGS- &amp; SYSTEM-MONITOR</span>"
           "<span class='net-status' id='espnow-summary' style='color:#FF0000;'>0 AKTIV</span>"
           "</div>"
           "<div style='display:flex; flex-direction:column; gap:8px; flex-grow:1; overflow:hidden;'>"
           "<div class='card' style='height:265px; justify-content:flex-start; overflow-y:auto;'>"
           "<div style='font-size:12px; color:#D4D4D4; font-weight:bold; border-bottom:1px solid #444444; padding-bottom:4px; margin-bottom:4px;'>TEILNEHMER-LISTE (SLAVES)</div>"
           "<table class='peer-table'>"
           "<thead><tr>"
           "<th>MODUL / NAME</th>"
           "<th>HARDWARE-TYP</th>"
           "<th>MAC-ADRESSE</th>"
           "<th>RSSI</th>"
           "<th>KONTAKT</th>"
           "<th>RX / TX-ERR</th>"
           "<th>STATUS</th>"
           "</tr></thead>"
           "<tbody id='espnow-peer-tbody'>"
           "<tr><td colspan='7' style='text-align:center; color:#888888;'>Warte auf Telemetrie...</td></tr>"
           "</tbody></table></div>"
           "<div class='card card-grow' style='justify-content:flex-start; overflow:hidden;'>"
           "<div style='display:flex; justify-content:space-between; align-items:center; border-bottom:1px solid #444444; padding-bottom:4px; margin-bottom:6px;'>"
           "<span style='font-size:12px; color:#D4D4D4; font-weight:bold;'>ESP-NOW SYSTEM &amp; FEHLERMELDUNGEN</span>"
           "<span id='espnow-sys-meta' style='font-size:12px; color:#00FF00; font-family:monospace;'>KANAL: -- | TX-OK: 0 | TX-FEHLER: 0</span>"
           "<button class='btn' style='height:24px; padding:0 10px; font-size:11px;' onclick='clearEspNowDiag()'>LOG L&Ouml;SCHEN</button>"
           "</div>"
           "<div id='espnow-diag-list' style='font-family:monospace; font-size:12px; overflow-y:auto; flex-grow:1; line-height:1.45;'>"
           "<div style='color:#888888;'>Keine System- oder Fehlermeldungen vorhanden.</div>"
           "</div></div></div></div>";
}

inline std::string getAdminOtaHTML() {
    return "<div id='view-admin' class='view-panel'>"
           "<div class='status-header'>"
           "<span class='header-title'>ADMIN: ZENTRALE OTA-FIRMWARE-UPDATES</span>"
           "<div style='display:flex; align-items:center; gap:10px;'>"
           "<span style='font-size:13px; color:#D4D4D4; font-weight:bold;'>ADMIN-OTA-PIN:</span>"
           "<input type='password' id='central-ota-pin' maxlength='6' placeholder='6-stellig' style='width:110px; height:32px; background:#111111; color:#FFFFFF; border:1px solid #D4D4D4; text-align:center; font-size:15px;'>"
           "</div></div>"
           "<div class='card card-grow' style='justify-content:flex-start; overflow-y:auto;'>"
           "<table class='peer-table'>"
           "<thead><tr>"
           "<th>GER&Auml;T</th>"
           "<th>WLAN-STATUS / IP</th>"
           "<th>WARTUNGS-WLAN</th>"
           "<th>FIRMWARE (.BIN)</th>"
           "<th>AKTION / FORTSCHRITT</th>"
           "</tr></thead>"
           "<tbody>"
           "<tr>"
           "<td style='color:#00FF00;'>MASTER-DISPLAY</td>"
           "<td id='ota-master-ip' style='color:#00FF00;'>AKTIV (LOKAL)</td>"
           "<td style='color:#888888;'>Immer aktiv</td>"
           "<td><input type='file' id='ota-file-master' accept='.bin' style='color:#D4D4D4; font-size:12px;'></td>"
           "<td><button class='btn' style='height:36px; padding:0 14px;' id='ota-btn-master' onclick=\"runCentralOta('master')\">MASTER FLASHEN</button></td>"
           "</tr>"
           "<tr>"
           "<td id='ota-truma-name'>TRUMA-SLAVE</td>"
           "<td id='ota-truma-ip' style='color:#888888;'>ESP-NOW (WLAN AUS)</td>"
           "<td>"
           "<button class='btn' style='height:36px; padding:0 10px; display:inline-block; margin-right:6px;' onclick=\"setSlaveOtaWifi('truma',1)\">WLAN EIN</button>"
           "<button class='btn' style='height:36px; padding:0 10px; display:inline-block;' onclick=\"setSlaveOtaWifi('truma',0)\">AUS</button>"
           "</td>"
           "<td><input type='file' id='ota-file-truma' accept='.bin' style='color:#D4D4D4; font-size:12px;'></td>"
           "<td><button class='btn' style='height:36px; padding:0 14px;' id='ota-btn-truma' onclick=\"runCentralOta('truma')\">SLAVE FLASHEN</button></td>"
           "</tr>"
           "</tbody></table>"
           "<div style='margin-top:auto; padding-top:10px; font-size:13px; color:#D4D4D4;'>"
           "Ablauf f&uuml;r Slaves: 1. <b>WLAN EIN</b> klicken &rarr; warten bis IP angezeigt wird &rarr; 2. <b>.bin</b> w&auml;hlen &amp; <b>SLAVE FLASHEN</b> &rarr; nach Neustart <b>AUS</b> klicken."
           "</div></div></div>";
}

inline std::string getPlaceholderHTML(const std::string& tab, const std::string& name) {
    return "<div id='view-" + tab + "' class='view-panel'>"
           "<div class='status-header'><span class='header-title'>[" + name + " MODUL]</span><span class='net-status'>BEREIT</span></div>"
           "<div class='card card-grow' style='align-items:center;'>"
           "<p style='font-size:18px; color:#FFFFFF;'>Datengetriebenes Modul-Panel (1020x506px).</p>"
           "</div></div>";
}

const char INDEX_HTML_BASE[] = R"rawliteral(
<!DOCTYPE html>
<html lang="de">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, user-scalable=no">
    <title>WoMo Zentrale V9 (1024x600)</title>
    <style>
        * { box-sizing: border-box; margin: 0; padding: 0; user-select: none; }
        body { background-color: #000000; color: #FFFFFF; font-family: sans-serif; display: flex; justify-content: center; align-items: center; min-height: 100vh; }

        /* 1024x600 QUERFORMAT VIEWPORT (IDENTISCH ZUM TRUMA-SLAVE) */
        #viewport {
            width: 1024px;
            height: 600px;
            background-color: #000000;
            position: relative;
            overflow: hidden;
            border: 2px solid #D4D4D4;
        }

        #zone1-viewport {
            position: absolute;
            top: 0px;
            left: 0px;
            width: 1020px;
            height: 506px;
            background-color: #000000;
            overflow: hidden;
        }

        .view-panel {
            display: none;
            width: 1020px;
            height: 506px;
            position: absolute;
            top: 0;
            left: 0;
            background: #000000;
            padding: 10px 14px;
            flex-direction: column;
            z-index: 100;
        }

        /* KOPFZEILE (ANALOG ZUM 480x800 DESIGN) */
        .status-header {
            height: 42px;
            display: flex;
            justify-content: space-between;
            align-items: center;
            border-bottom: 1px solid #D4D4D4;
            padding-bottom: 4px;
            margin-bottom: 10px;
            flex-shrink: 0;
        }
        .header-title { font-size: 18px; font-weight: bold; color: #FFFFFF; letter-spacing: 0.5px; }
        .header-badges { display: flex; gap: 18px; align-items: center; }
        .net-status { font-size: 15px; color: #00FF00; font-weight: bold; }
        .espnow-badge {
            font-size: 14px;
            font-weight: bold;
            padding: 3px 10px;
            border: 1px solid #D4D4D4;
            background-color: #111111;
            cursor: pointer;
        }

        /* TABELLE FÜR ESP-NOW MONITOR */
        .peer-table { width: 100%; border-collapse: collapse; font-size: 13px; }
        .peer-table th {
            text-align: left;
            color: #D4D4D4;
            border-bottom: 1px solid #D4D4D4;
            padding: 6px 5px;
            font-size: 12px;
        }
        .peer-table td {
            padding: 7px 5px;
            border-bottom: 1px solid #333333;
            font-weight: bold;
        }
        .badge-online { color: #000000; background-color: #00FF00; padding: 2px 8px; display: inline-block; }
        .badge-offline { color: #FFFFFF; background-color: #444444; padding: 2px 8px; display: inline-block; }
        /* 2-SPALTEN-HAUPTBEREICH */
        .cols-2 {
            display: grid;
            grid-template-columns: 1fr 1fr;
            gap: 12px;
            flex-grow: 1;
            height: 434px;
        }
        .col-box {
            display: flex;
            flex-direction: column;
            justify-content: space-between;
            gap: 10px;
            height: 100%;
        }

        /* LINKER BLOCK: DATUM OBEN, GROSSE UHRZEIT MIT SEKUNDEN DARUNTER */
        .clock-box {
            height: 165px;
            border: 1px solid #D4D4D4;
            background-color: #000000;
            display: flex;
            flex-direction: column;
            justify-content: center;
            align-items: center;
            padding: 10px;
        }
        .live-date {
            font-size: 20px;
            font-weight: bold;
            color: #D4D4D4;
            margin-bottom: 8px;
            letter-spacing: 0.5px;
        }
        .live-time {
            font-size: 56px;
            font-weight: bold;
            color: #FFFFFF;
            line-height: 1.05;
            letter-spacing: 1px;
        }

        /* RECHTER BLOCK: SOLL- UND IST-TEMPERATUR IN GROSSEN ZIFFERN */
        .temp-box {
            height: 165px;
            border: 1px solid #D4D4D4;
            background-color: #000000;
            display: flex;
            justify-content: space-around;
            align-items: center;
            padding: 10px;
        }
        .temp-item { text-align: center; flex: 1; }
        .temp-divider { width: 1px; height: 110px; background-color: #444444; }
        .temp-label { font-size: 14px; font-weight: bold; color: #D4D4D4; margin-bottom: 8px; text-transform: uppercase; letter-spacing: 0.5px; }
        .temp-val { font-size: 46px; font-weight: bold; color: #FFFFFF; line-height: 1.05; }

        /* AMPEL-LEISTE (4 KACHELN) */
        .ampel-container { height: 76px; display: grid; grid-template-columns: repeat(4, 1fr); gap: 6px; }
        .ampel-kachel { display: flex; justify-content: center; align-items: center; font-size: 14px; font-weight: bold; text-align: center; border: 1px solid #D4D4D4; cursor: pointer; }
        .rot { background-color: #FF0000; color: #FFFFFF; }
        .gelb { background-color: #FFFF00; color: #000000; }
        .gruen { background-color: #00FF00; color: #000000; }

        /* STATUS-CARDS */
        .card { background-color: #000000; border: 1px solid #D4D4D4; padding: 10px 12px; color: #FFFFFF; cursor: pointer; display: flex; flex-direction: column; justify-content: center; }
        .card-grow { flex-grow: 1; }
        .card h2 { font-size: 13px; color: #D4D4D4; font-weight: bold; border-bottom: 1px solid #444444; padding-bottom: 4px; margin-bottom: 8px; text-transform: uppercase; }
        .card-content { display: flex; justify-content: space-between; align-items: center; font-size: 15px; font-weight: bold; }

        /* ZONE 2: NAV-DOCK (1024x600 QUERFORMAT - 6 SICHTBARE TABS) */
        #zone2 { position: absolute; top: 508px; left: 0px; width: 1020px; height: 88px; background-color: #000000; display: flex; align-items: center; border-top: 2px solid #D4D4D4; padding: 0 4px; z-index: 200; overflow: hidden; }
        .btn { height: 74px; background-color: #222222; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 13px; font-weight: bold; display: flex; justify-content: center; align-items: center; cursor: pointer; }
        .btn:active { background-color: #FFFFFF; color: #000000; }
        .btn-home { width: 110px; background-color: #444444; margin-right: 4px; flex-shrink: 0; }
        .btn-pfeil { width: 52px; flex-shrink: 0; font-size: 16px; }
        .carousel-container { width: 786px; height: 74px; display: flex; gap: 4px; overflow: hidden; margin: 0 4px; }
        .btn-tab { width: 127px; height: 74px; flex-shrink: 0; background-color: #222222; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 13px; font-weight: bold; display: flex; justify-content: center; align-items: center; word-break: break-word; text-align: center; padding: 4px; cursor: pointer; }
        .btn-tab-active { border-bottom: 4px solid #00FF00 !important; background-color: #111111; }
        .btn-tab-empty { width: 127px; height: 74px; background: transparent; flex-shrink: 0; }
    </style>
    <script>
        let gateway = "ws://" + window.location.hostname + "/ws";
        let websocket;
        let currentTab = "home";
        let karussellStartIndex = 0;
        let istVerbunden = false;
        let heartbeatTimer;
        let watchdogTimer;
        let geladeneSSID = "<!-- INJECT_SSID -->";

        let MODULE_NAMES = [<!-- INJECT_NAMES -->];
        let MODULE_TABS  = [<!-- INJECT_TABS -->];
        let ACTIVE_NAMES = MODULE_NAMES;
        let ACTIVE_TABS  = MODULE_TABS;
        const CAROUSEL_VISIBLE_TABS = 6;

        function starteLokaleUhr() {
            const wochentage = ["Sonntag","Montag","Dienstag","Mittwoch","Donnerstag","Freitag","Samstag"];
            const updateClock = () => {
                let jetzt = new Date();
                let tag = String(jetzt.getDate()).padStart(2, '0');
                let monat = String(jetzt.getMonth() + 1).padStart(2, '0');
                let wt = wochentage[jetzt.getDay()];

                document.getElementById("live-date").innerText = `${wt}, ${tag}.${monat}.${jetzt.getFullYear()}`;
                document.getElementById("live-time").innerText = jetzt.toLocaleTimeString("de-DE");
            };
            updateClock();
            setInterval(updateClock, 1000);
        }

        function starteHeartbeat() {
            heartbeatTimer = setInterval(() => {
                if (websocket && websocket.readyState === WebSocket.OPEN) {
                    websocket.send(JSON.stringify({action: "ping"}));
                    clearTimeout(watchdogTimer);
                    watchdogTimer = setTimeout(() => { erzwingeOfflineZustand(); }, 1500);
                }
            }, 2000);
        }

        function erzwingeOfflineZustand() {
            istVerbunden = false;
            let netEl = document.getElementById("net-indicator");
            if (netEl) { netEl.innerText = "OFFLINE"; netEl.style.color = "#FF0000"; }
            document.getElementById("live-time").style.color = "#FF0000";
        }

        function initWebSocket() {
            websocket = new WebSocket(gateway);
            websocket.onopen = () => {
                istVerbunden = true;
                let netEl = document.getElementById("net-indicator");
                if (netEl) { netEl.innerText = geladeneSSID; netEl.style.color = "#00FF00"; }
                document.getElementById("live-time").style.color = "#FFFFFF";
                starteHeartbeat();
            };
            websocket.onclose = () => {
                clearInterval(heartbeatTimer); clearTimeout(watchdogTimer);
                erzwingeOfflineZustand(); setTimeout(initWebSocket, 2000);
            };
            websocket.onmessage = onMessage;
        }

        window.addEventListener("load", () => {
            initWebSocket();
            renderCarousel();
            starteLokaleUhr();
        });

        function clearEspNowDiag() {
            if (websocket && websocket.readyState === WebSocket.OPEN) {
                websocket.send(JSON.stringify({action: "espnow_clear_diag"}));
            }
        }
        function renderEspNowMonitor(peers, activeCnt, diag) {
            let badge = document.getElementById("espnow-indicator");
            if (badge) {
                if (activeCnt > 0) {
                    badge.innerText = "ESP-NOW: AKTIV (" + activeCnt + ")";
                    badge.style.color = "#00FF00";
                    badge.style.borderColor = "#00FF00";
                } else {
                    badge.innerText = "ESP-NOW: KEINE VERB.";
                    badge.style.color = "#FF0000";
                    badge.style.borderColor = "#D4D4D4";
                }
            }

            let sumEl = document.getElementById("espnow-summary");
            if (sumEl) {
                sumEl.innerText = activeCnt + " VON " + peers.length + " AKTIV";
                sumEl.style.color = (activeCnt > 0) ? "#00FF00" : "#FF0000";
            }

            let tbody = document.getElementById("espnow-peer-tbody");
            if (tbody && Array.isArray(peers)) {
                let rows = "";
                peers.forEach(p => {
                    let ageTxt = (p.age >= 0) ? ("vor " + p.age + " s") : "nie";
                    let rssiTxt = (p.online && p.rssi !== 0) ? (p.rssi + " dBm") : "--";
                    let txErrCol = (p.tx_err > 0) ? "#FF4444" : "#888888";
                    let statusHtml = p.online
                        ? "<span class='badge-online'>ONLINE</span>"
                        : "<span class='badge-offline'>OFFLINE</span>";
                    let nameColor = p.online ? "#00FF00" : "#AAAAAA";
                    rows += "<tr>" +
                            "<td style='color:" + nameColor + ";'>" + p.name + "</td>" +
                            "<td style='color:#D4D4D4;'>" + p.hw + "</td>" +
                            "<td style='font-family:monospace;'>" + p.mac + "</td>" +
                            "<td>" + rssiTxt + "</td>" +
                            "<td>" + ageTxt + "</td>" +
                            "<td>" + p.rx + " / <span style='color:" + txErrCol + ";'>" + (p.tx_err || 0) + "</span></td>" +
                            "<td>" + statusHtml + "</td>" +
                            "</tr>";
                });
                tbody.innerHTML = rows;
            }

            if (diag) {
                let metaEl = document.getElementById("espnow-sys-meta");
                if (metaEl) {
                    metaEl.innerText = "KANAL: " + diag.ch + " | MASTER-MAC: " + diag.mac +
                                       " | TX-OK: " + diag.tx_ok + " | TX-FEHLER: " + diag.tx_fail;
                    metaEl.style.color = (diag.tx_fail > 0) ? "#FFFF00" : "#00FF00";
                }
                let listEl = document.getElementById("espnow-diag-list");
                if (listEl && Array.isArray(diag.logs)) {
                    if (diag.logs.length === 0) {
                        listEl.innerHTML = "<div style='color:#888888;'>Keine System- oder Fehlermeldungen vorhanden.</div>";
                    } else {
                        let html = "";
                        diag.logs.forEach(l => {
                            let col = l.err ? "#FF4444" : "#00FF00";
                            let prefix = l.err ? "[FEHLER] " : "[INFO]   ";
                            html += "<div style='color:" + col + ";'>[" + l.t + "] " + prefix + l.msg + "</div>";
                        });
                        listEl.innerHTML = html;
                    }
                }
            }
        }

        function onMessage(event) {
            let d = JSON.parse(event.data);
            if (d.status === "pong") {
                clearTimeout(watchdogTimer);
                if (d.ssid) {
                    let netEl = document.getElementById("net-indicator");
                    if (netEl) netEl.innerText = d.ssid;
                }
                return;
            }
            if (d.status === "ready") {
                document.querySelectorAll(".view-panel").forEach(p => p.style.display = "none");
                let panel = document.getElementById("view-" + d.loaded);
                if (panel) panel.style.display = "flex";
                return;
            } else if (d.status === "unloaded") {
                document.querySelectorAll(".view-panel").forEach(p => p.style.display = "none");
                document.getElementById("view-home").style.display = "flex";
                return;
            }

            if (d.espnow_peers !== undefined) {
                renderEspNowMonitor(d.espnow_peers, d.espnow_cnt || 0, d.espnow_diag);
                updateAdminOtaStatus(d);
            }

            if (typeof updateTrumaPages === "function" && d.truma_online !== undefined) {
                updateTrumaPages(d);
            }
            if (d.truma_online !== undefined) {
                let sollEl = document.getElementById("val-temp-soll");
                let istEl  = document.getElementById("val-temp-ist");
                let cardEl = document.getElementById("truma-status");

                if (!d.truma_online) {
                    if (sollEl) sollEl.innerText = "--.- °C";
                    if (istEl)  istEl.innerText  = "--.- °C";
                    if (cardEl) cardEl.innerHTML = "<span style='color:#FF0000;'>Truma-Slave: OFFLINE</span>";
                    return;
                }

                if (sollEl && d.temp_soll !== undefined) {
                    sollEl.innerText = (d.temp_soll >= 5.0) ? (d.temp_soll.toFixed(1) + " °C") : "AUS";
                }
                if (istEl && d.temp !== undefined) {
                    istEl.innerText = d.temp.toFixed(1) + " °C";
                }
                if (cardEl) {
                    if (d.truma_err && d.truma_txt) {
                        cardEl.innerHTML = "<span style='color:#FF0000;'>" + d.truma_txt + "</span>";
                    } else {
                        const wwNames  = ["Aus", "Eco (40°)", "Hot (60°)", "Boost"];
                        const fanNames = ["Off", "Eco", "High", "Boost"];
                        let heizTxt = (d.temp_soll >= 5.0) ? ("Ein (" + d.temp_soll.toFixed(1) + "°)") : "Aus";
                        let wwTxt   = wwNames[d.water_mode || 0] || "Aus";
                        let fanTxt  = fanNames[d.fan_mode || 0]  || "Off";
                        cardEl.innerHTML =
                            "<span>Heizung: " + heizTxt + "</span>" +
                            "<span>WW: " + wwTxt + " (" + (d.water_ist || 0).toFixed(0) + "°C)</span>" +
                            "<span>Gebl&auml;se: " + fanTxt + "</span>";
                    }
                }
            }
        }
        let latestTrumaIp = "0.0.0.0";

        function updateAdminOtaStatus(d) {
            if (d.truma_ip !== undefined) {
                latestTrumaIp = d.truma_ip;
                let ipEl = document.getElementById("ota-truma-ip");
                if (ipEl) {
                    if (d.truma_ip && d.truma_ip !== "0.0.0.0") {
                        ipEl.innerText = "BEREIT (" + d.truma_ip + ")";
                        ipEl.style.color = "#00FF00";
                    } else {
                        ipEl.innerText = d.truma_online ? "ESP-NOW (WLAN AUS)" : "OFFLINE";
                        ipEl.style.color = d.truma_online ? "#FFFF00" : "#FF0000";
                    }
                }
            }
        }

        function setSlaveOtaWifi(target, enable) {
            if (target === "truma" && websocket && websocket.readyState === WebSocket.OPEN) {
                websocket.send(JSON.stringify({action: "truma_cmd", cmd: "OTA_WIFI", val: String(enable)}));
                let ipEl = document.getElementById("ota-truma-ip");
                if (ipEl && enable === 1) { ipEl.innerText = "VERBINDE WLAN..."; ipEl.style.color = "#FFFF00"; }
            }
        }

        function runCentralOta(target) {
            let pin = document.getElementById("central-ota-pin").value.trim();
            let fileInput = document.getElementById("ota-file-" + target);
            let btn = document.getElementById("ota-btn-" + target);
            if (pin.length < 4) { alert("Bitte 6-stellige ADMIN-OTA-PIN eingeben!"); return; }
            if (!fileInput || !fileInput.files || fileInput.files.length === 0) { alert("Bitte eine .bin Firmware-Datei auswaehlen!"); return; }
            if (target === "truma" && (!latestTrumaIp || latestTrumaIp === "0.0.0.0")) {
                alert("Bitte zuerst beim Truma-Slave 'WLAN EIN' klicken und warten, bis die IP erscheint!");
                return;
            }

            let xhr = new XMLHttpRequest();
            xhr.open("POST", target === "master" ? "/ota" : "/ota_proxy", true);
            xhr.setRequestHeader("X-OTA-Pin", pin);
            if (target === "truma") xhr.setRequestHeader("X-Target-IP", latestTrumaIp);

            xhr.upload.onprogress = (e) => {
                if (e.lengthComputable && btn) {
                    btn.innerText = "UPLOAD " + Math.round((e.loaded / e.total) * 100) + "%";
                    btn.style.color = "#FFFF00";
                }
            };
            xhr.onload = () => {
                if (xhr.status === 200) {
                    if (btn) { btn.innerText = "OK! NEUSTART..."; btn.style.color = "#00FF00"; }
                    if (target === "master") setTimeout(() => location.reload(), 4000);
                } else {
                    if (btn) { btn.innerText = "FEHLER (" + xhr.status + ")"; btn.style.color = "#FF0000"; }
                }
            };
            xhr.onerror = () => { if (btn) { btn.innerText = "NETZFEHLER"; btn.style.color = "#FF0000"; } };
            xhr.send(fileInput.files[0]);
        }

        function renderCarousel() {
            let wrapper = document.getElementById("carousel-wrapper");
            if (!wrapper) return;
            wrapper.innerHTML = "";
            for (let i = 0; i < CAROUSEL_VISIBLE_TABS; i++) {
                let idx = karussellStartIndex + i;
                if (idx < ACTIVE_NAMES.length) {
                    let btn = document.createElement("button");
                    btn.className = "btn-tab";
                    btn.innerText = ACTIVE_NAMES[idx];
                    btn.onclick = () => {
                        if (ACTIVE_TABS === TRUMA_CAROUSEL_TABS) switchTrumaSubTab(ACTIVE_TABS[idx]);
                        else requestModuleLoad(ACTIVE_TABS[idx]);
                    };
                    if (ACTIVE_TABS[idx] === currentTab) btn.classList.add("btn-tab-active");
                    wrapper.appendChild(btn);
                } else {
                    let empty = document.createElement("div");
                    empty.className = "btn-tab-empty";
                    wrapper.appendChild(empty);
                }
            }
        }

        function scrollCarousel(dir) {
            if (dir === -1 && karussellStartIndex > 0) {
                karussellStartIndex = Math.max(0, karussellStartIndex - CAROUSEL_VISIBLE_TABS);
            } else if (dir === 1 && (karussellStartIndex + CAROUSEL_VISIBLE_TABS) < ACTIVE_NAMES.length) {
                karussellStartIndex += CAROUSEL_VISIBLE_TABS;
            }
            renderCarousel();
        }

        function requestModuleLoad(tabId) {
            if (tabId === "home") { triggerHomeButton(); return; }
            if (tabId === "truma") { enterTrumaMode(); return; }
            currentTab = tabId;
            renderCarousel();
            if (websocket && websocket.readyState === WebSocket.OPEN) {
                websocket.send(JSON.stringify({action: "load_module", tab: tabId}));
            }
        }

        function triggerHomeButton() {
            ACTIVE_NAMES = MODULE_NAMES;
            ACTIVE_TABS  = MODULE_TABS;
            currentTab = "home";
            karussellStartIndex = 0;
            renderCarousel();
            if (websocket && websocket.readyState === WebSocket.OPEN) {
                websocket.send(JSON.stringify({action: "unload_modules"}));
            }
        }
    </script>
</head>
<body>
    <div id="viewport">
        <div id="zone1-viewport">
            <div id="view-home" class="view-panel" style="display: flex;">
                <div class="status-header">
                    <span class="header-title">WoMo-Master V01.01.00</span>
                    <div class="header-badges">
                        <span class="espnow-badge" id="espnow-indicator" style="color: #FF0000;" onclick="requestModuleLoad('espnow')">ESP-NOW: KEINE VERB.</span>
                        <span class="net-status" id="net-indicator" style="color: #FF0000;">VERBINDET...</span>
                    </div>
                </div>

                <div class="cols-2">
                    <div class="col-box">
                        <div class="clock-box">
                            <div class="live-date" id="live-date">--</div>
                            <div class="live-time" id="live-time">00:00:00</div>
                        </div>

                        <div class="ampel-container">
                            <div id="ampel-frisch" class="ampel-kachel gruen" onclick="requestModuleLoad('wasser')">FRISCH</div>
                            <div id="ampel-abwas" class="ampel-kachel gruen" onclick="requestModuleLoad('wasser')">ABWAS</div>
                            <div id="ampel-netz" class="ampel-kachel gruen" onclick="requestModuleLoad('stromnetz')">NETZ 230V</div>
                            <div id="ampel-akku" class="ampel-kachel gruen" onclick="requestModuleLoad('batterie')">BATT</div>
                        </div>

                        <div class="card card-grow" onclick="requestModuleLoad('freezer')">
                            <h2>Freezer-Card</h2>
                            <div class="card-content" id="freezer-status">
                                <span>K&uuml;hl: 5.2&deg;C</span>
                                <span>Gefrier: -18.5&deg;C</span>
                                <span>L&uuml;fter: Auto (45%)</span>
                            </div>
                        </div>
                    </div>

                    <div class="col-box">
                        <div class="temp-box">
                            <div class="temp-item">
                                <div class="temp-label">RAUM SOLL</div>
                                <div class="temp-val" id="val-temp-soll">--.- &deg;C</div>
                            </div>
                            <div class="temp-divider"></div>
                            <div class="temp-item">
                                <div class="temp-label">RAUM IST</div>
                                <div class="temp-val" id="val-temp-ist">--.- &deg;C</div>
                            </div>
                        </div>

                        <div class="card" style="height: 115px;" onclick="requestModuleLoad('truma')">
                            <h2>Truma-Card</h2>
                            <div class="card-content" id="truma-status">
                                <span>Heizung: Aus</span>
                                <span>WW: Eco</span>
                                <span>Gebl&auml;se: Off</span>
                            </div>
                        </div>

                        <div class="card card-grow" onclick="requestModuleLoad('stromnetz')">
                            <h2>Netzstrom- &amp; Prepaid-Monitor</h2>
                            <div class="card-content" id="power-monitor-content">
                                <span>Shelly: -- W</span>
                                <span>Trip: --.- kWh</span>
                                <span>Kosten: --.-- &euro;</span>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
            <!-- INJECT_PANELS_MARKER -->
        </div>
        <div id="zone2">
            <button class="btn btn-home" onclick="triggerHomeButton()">HOME</button>
            <button class="btn btn-pfeil" onclick="scrollCarousel(-1)">&#9664;</button>
            <div class="carousel-container" id="carousel-wrapper"></div>
            <button class="btn btn-pfeil" onclick="scrollCarousel(1)">&#9654;</button>
        </div>
    </div>
</body>
</html>
)rawliteral";

inline std::string getDashboardHTML(const std::vector<RuntimeModul>& aktiveModule) {
    std::string html = std::string(INDEX_HTML_BASE);
    std::string namesJson = ""; std::string tabsJson = ""; std::string panelsHtml = "";

    for (size_t i = 0; i < aktiveModule.size(); i++) {
        if (i > 0) { namesJson += ","; tabsJson += ","; }
        namesJson += "\"" + aktiveModule[i].name + "\"";
        tabsJson += "\"" + aktiveModule[i].tab + "\"";
        if (aktiveModule[i].tab == "truma") {
            panelsHtml += std::string(TRUMA_HTML_PART1)
                        + std::string(SLAVE_HTML_PART2)
                        + std::string(TRUMA_HTML_PART3)
                        + std::string(TRUMA_HTML_PART4);
        }
        else if (aktiveModule[i].tab == "licht") { panelsHtml += getLichtHTML(); }
        else if (aktiveModule[i].tab == "espnow") { panelsHtml += getEspNowMonitorHTML(); }
        else { panelsHtml += getPlaceholderHTML(aktiveModule[i].tab, aktiveModule[i].name); }
    }

    size_t pos;
    if ((pos = html.find("<!-- INJECT_NAMES -->")) != std::string::npos) html.replace(pos, 21, namesJson);
    if ((pos = html.find("<!-- INJECT_TABS -->")) != std::string::npos) html.replace(pos, 20, tabsJson);
    if ((pos = html.find("<!-- INJECT_PANELS_MARKER -->")) != std::string::npos) html.replace(pos, 29, panelsHtml);
    return html;
}

#endif // WEB_HTML_H




