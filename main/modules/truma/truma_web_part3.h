#ifndef TRUMA_WEB_PART3_H
#define TRUMA_WEB_PART3_H

const char TRUMA_HTML_PART3[] = R"rawliteral(
<!-- SEITE 5: SYSTEM 1 (DIAGNOSE, HARDWARE, WLAN & ZEIT) -->
<div id="view-truma_system1" class="view-panel">
    <div class="status-header">
        <span class="header-title">TRUMA SYSTEM 1 - DIAGNOSE</span>
        <span class="net-status" id="s1-lin">ESP-NOW: --</span>
    </div>
    <div class="cols-2">
        <div class="col-box">
            <div class="card">
                <div class="card-title">TRUMA FEHLERSTATUS</div>
                <div class="err-box err-ok" id="s1-err-box">Kein Fehler (Code 0)</div>
                <div class="info-line" style="margin-top:6px;"><span>Operating Status:</span><span id="s1-op-stat">0</span></div>
                <div class="info-line" style="border-bottom:none;"><span>Slave / LIN Status:</span><span id="s1-lin-txt">Warte auf CP Plus...</span></div>
            </div>
            <div class="card">
                <div class="card-title">HARDWARE-KONFIGURATION</div>
                <div class="info-line"><span>Slave-MCU:</span><span>ESP32-S3 / Testbett</span></div>
                <div class="info-line" style="border-bottom:none;"><span>LIN UART2:</span><span>RX: GPIO 16 | TX: GPIO 17 (8N2)</span></div>
            </div>
            <div class="card card-grow">
                <div class="card-title">ESP-NOW &amp; MASTER-LINK</div>
                <div class="info-line"><span>Master-WLAN:</span><span id="s2-ssid">Verbunden</span></div>
                <div class="info-line" style="border-bottom:none;"><span>Slave-IP:</span><span id="s2-ip">--.--.--.--</span></div>
            </div>
        </div>
        <div class="col-box">
            <div class="card card-grow">
                <div class="card-title">SYSTEMZEIT (MASTER SYNC)</div>
                <div class="xl-val" style="font-size:44px; text-align:center; padding:16px 0;" id="s1-clock">--:--:--</div>
                <button class="btn-action" style="height:58px;" onclick="sendTrumaCmd('sync_clock',1)">UHRZEIT JETZT AN CP PLUS SENDEN</button>
            </div>
        </div>
    </div>
</div>

<!-- SEITE 6: SYSTEM 2 (KOMFORT-EINSTELLUNGEN, TESTS & WERKSEINSTELLUNGEN) -->
<div id="view-truma_system2" class="view-panel">
    <div class="status-header">
        <span class="header-title">TRUMA SYSTEM 2 - EINSTELLUNGEN</span>
        <span class="net-status">REV 01.01</span>
    </div>
    <div class="cols-2">
        <div class="col-box">
            <div class="card">
                <div class="card-title">ABWESENHEITS-TEMPERATUR</div>
                <div class="stepper-row">
                    <button class="btn-step" style="height:44px;" onclick="adjComfort('abw_temp',-1.0)">&minus;</button>
                    <div class="step-val" style="font-size:24px;" id="s2-abw-temp">--.- &deg;C</div>
                    <button class="btn-step" style="height:44px;" onclick="adjComfort('abw_temp',1.0)">+</button>
                </div>
            </div>
            <div class="card">
                <div class="card-title">HEIZ-BOOST TEMPERATUR</div>
                <div class="stepper-row">
                    <button class="btn-step" style="height:44px;" onclick="adjComfort('bst_temp',-1.0)">&minus;</button>
                    <div class="step-val" style="font-size:24px;" id="s2-bst-temp">--.- &deg;C</div>
                    <button class="btn-step" style="height:44px;" onclick="adjComfort('bst_temp',1.0)">+</button>
                </div>
            </div>
            <div class="card">
                <div class="card-title">HEIZ-BOOST DAUER (MINUTEN)</div>
                <div class="stepper-row">
                    <button class="btn-step" style="height:44px;" onclick="adjComfort('bst_min',-5)">&minus;</button>
                    <div class="step-val" style="font-size:24px;" id="s2-bst-min">-- Min.</div>
                    <button class="btn-step" style="height:44px;" onclick="adjComfort('bst_min',5)">+</button>
                </div>
            </div>
            <div class="card card-grow"></div>
        </div>
        <div class="col-box">
            <div class="card">
                <div class="card-title">TELEGRAM ALARM-BOT</div>
                <button class="btn-action" style="height:44px;" onclick="sendTrumaCmd('tg_test',1)">TELEGRAM SAMMELTEST SENDEN</button>
            </div>
            <div class="card">
                <div class="card-title">ENTWICKLUNG / TROCKENTEST</div>
                <button class="btn-action" id="btn-test-mode" style="height:44px;" onclick="toggleTestMode()">TESTBETRIEB (OHNE CP PLUS): AUS</button>
            </div>
            <div class="card">
                <div class="card-title">WERKSEINSTELLUNGEN (CONFIG)</div>
                <button class="btn-action" style="height:44px;" onclick="if(confirm('Alle Werte auf Standardwerte der Config zuruecksetzen?')) sendTrumaCmd('reset_defaults',1)">DEFAULTS AUS CONFIG LADEN</button>
            </div>
            <div class="card card-grow">
                <div class="card-title">SYSTEMSTEUERUNG</div>
                <button class="btn-action btn-danger" style="height:44px;" onclick="if(confirm('Truma-Slave wirklich neu starten?')) sendTrumaCmd('reboot',1)">TRUMA-SLAVE NEUSTART AUSL&Ouml;SEN</button>
            </div>
        </div>
    </div>
</div>
)rawliteral";

#endif // TRUMA_WEB_PART3_H


