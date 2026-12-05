#ifndef TRUMA_WEB_PART1_H
#define TRUMA_WEB_PART1_H

const char TRUMA_HTML_PART1[] = R"rawliteral(
<style>
    .card-top { height: 96px; display: flex; flex-direction: column; justify-content: center; flex-shrink: 0; }
    .card-title { font-size: 12px; color: #D4D4D4; font-weight: bold; border-bottom: 1px solid #444444; padding-bottom: 4px; margin-bottom: 8px; text-transform: uppercase; }
    .xl-row { display: flex; justify-content: space-around; align-items: center; padding: 6px 0; }
    .xl-box { text-align: center; }
    .xl-label { font-size: 12px; color: #D4D4D4; margin-bottom: 4px; text-transform: uppercase; }
    .xl-val { font-size: 40px; font-weight: bold; color: #FFFFFF; }
    .stepper-row { display: flex; justify-content: space-between; align-items: center; margin-top: 4px; }
    .btn-step { width: 95px; height: 58px; background-color: #222222; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 26px; font-weight: bold; cursor: pointer; }
    .btn-step:active { background-color: #FFFFFF; color: #000000; }
    .step-val { font-size: 30px; font-weight: bold; color: #FFFFFF; text-align: center; flex-grow: 1; }
    .btn-grid-2 { display: grid; grid-template-columns: repeat(2, 1fr); gap: 10px; }
    .btn-grid-3 { display: grid; grid-template-columns: repeat(3, 1fr); gap: 8px; }
    .btn-grid-4 { display: grid; grid-template-columns: repeat(4, 1fr); gap: 8px; }
    .btn-opt { height: 58px; background-color: #181818; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 15px; font-weight: bold; cursor: pointer; }
    .btn-opt:active { background-color: #FFFFFF; color: #000000; }
    .btn-opt-active { background-color: #005500 !important; border: 2px solid #00FF00 !important; color: #FFFFFF !important; }
    .btn-danger { background-color: #440000; border-color: #FF4444; }
    .btn-action { width: 100%; height: 54px; background-color: #222222; color: #FFFFFF; border: 1px solid #D4D4D4; font-size: 15px; font-weight: bold; cursor: pointer; }
    .btn-action:active { background-color: #FFFFFF; color: #000000; }
    .info-line { display: flex; justify-content: space-between; font-size: 14px; padding: 7px 0; border-bottom: 1px solid #222222; }
    .err-box { padding: 12px; border: 1px solid #D4D4D4; font-size: 15px; font-weight: bold; text-align: center; }
    .err-ok { background-color: #003300; color: #00FF00; border-color: #00FF00; }
    .err-bad { background-color: #550000; color: #FFFFFF; border-color: #FF0000; }
    @keyframes hbPulse { 0%, 100% { opacity: 1.0; } 50% { opacity: 0.15; } }
    .hb-dot { color: #00FF00; font-size: 18px; margin-right: 6px; animation: hbPulse 1.2s infinite; }
</style>

<!-- SEITE 1: TRUMA HEIZUNG -->
<div id="view-truma" class="view-panel">
    <div class="status-header">
        <span class="header-title">TRUMA - HEIZUNG</span>
        <span class="net-status" id="net-ind-1">VERBINDET...</span>
    </div>
    <div class="cols-2">
        <div class="col-box">
            <div class="card card-top">
                <div class="btn-grid-2">
                    <button class="btn-action" id="btn-abwesend" style="height:66px; font-size:14px;" onclick="toggleAbwesend()">ABWESEND: AUS</button>
                    <button class="btn-action" id="btn-boost" style="height:66px; font-size:14px;" onclick="toggleBoost()">HEIZ-BOOST: AUS</button>
                </div>
            </div>
            <div class="card card-grow">
                <div class="card-title">AKTUELLE IST-TEMPERATUREN</div>
                <div class="xl-row">
                    <div class="xl-box"><div class="xl-label">RAUM IST</div><div class="xl-val" id="h-room-ist">--.- &deg;C</div></div>
                    <div class="xl-box"><div class="xl-label">WASSER IST</div><div class="xl-val" id="h-water-ist">--.- &deg;C</div></div>
                </div>
            </div>
            <div class="card" style="height:52px; padding:10px 12px; display:flex; justify-content:space-between; align-items:center; font-size:14px; font-weight:bold;">
                <span>
                    <span id="h-ws-hb" class="hb-dot">&#9679;</span>
                    <span id="h-lin-badge" style="color:#FF0000;">ESP-NOW: GETRENNT</span>
                </span>
                <span id="h-err-badge" style="color:#00FF00;">STATUS: OK</span>
            </div>
        </div>
        <div class="col-box">
            <div class="card card-top">
                <button class="btn-action btn-danger" id="btn-main-switch" style="height:66px;" onclick="toggleMainSwitch()">TRUMA HAUPTSCHALTER: AUS</button>
            </div>
            <div class="card card-grow">
                <div class="card-title">RAUM SOLL-TEMPERATUR</div>
                <div class="stepper-row">
                    <button class="btn-step" style="height:50px;" onclick="changeRoomTemp(-1.0)">&minus;</button>
                    <div class="step-val" style="font-size:28px;" id="h-room-soll">AUS</div>
                    <button class="btn-step" style="height:50px;" onclick="changeRoomTemp(1.0)">+</button>
                </div>
                <button class="btn-action btn-danger" id="btn-heizung-toggle" style="height:46px; margin-top:10px;" onclick="toggleHeizung()">HEIZUNG IST AUS</button>
            </div>
            <div class="card" style="height:104px;">
                <div class="card-title">UMLUFT-GEBL&Auml;SE (GASBETRIEB)</div>
                <div class="btn-grid-4">
                    <button class="btn-opt" style="height:50px;" id="fm-0" onclick="sendTrumaCmd('fan',0)">AUS</button>
                    <button class="btn-opt" style="height:50px;" id="fm-1" onclick="sendTrumaCmd('fan',1)">ECO</button>
                    <button class="btn-opt" style="height:50px;" id="fm-2" onclick="sendTrumaCmd('fan',2)">HIGH</button>
                    <button class="btn-opt" style="height:50px;" id="fm-3" onclick="sendTrumaCmd('fan',3)">BOOST</button>
                </div>
            </div>
        </div>
    </div>
</div>

<!-- SEITE 2: TRUMA WARMWASSER -->
<div id="view-truma_wasser" class="view-panel">
    <div class="status-header">
        <span class="header-title">TRUMA - WARMWASSER</span>
        <span class="net-status" id="lin-badge-w">ESP-NOW: --</span>
    </div>
    <div class="cols-2">
        <div class="col-box">
            <div class="card card-grow">
                <div class="card-title">WASSERTEMPERATUR AKTUELL</div>
                <div class="xl-row">
                    <div class="xl-box"><div class="xl-val" style="font-size:48px;" id="w-water-ist">--.- &deg;C</div></div>
                </div>
            </div>
            <div class="card">
                <div class="card-title">HINWEIS BETRIEBSART</div>
                <p style="font-size:14px; color:#D4D4D4; line-height:1.45;">
                    Im Modus <b>BOOST</b> wird das Wasser vorrangig aufgeheizt (Raumheizung pausiert bis zu 40 Min.). Betrieb erfolgt im Gasmodus.
                </p>
            </div>
        </div>
        <div class="col-box">
            <div class="card card-grow">
                <div class="card-title">WARMWASSER BETRIEBSMODUS</div>
                <div class="btn-grid-2" style="gap:12px;">
                    <button class="btn-opt" style="height:125px; font-size:18px;" id="wm-0" onclick="sendTrumaCmd('water',0)">AUS</button>
                    <button class="btn-opt" style="height:125px; font-size:18px;" id="wm-1" onclick="sendTrumaCmd('water',1)">ECO<br>(40 &deg;C)</button>
                    <button class="btn-opt" style="height:125px; font-size:18px;" id="wm-2" onclick="sendTrumaCmd('water',2)">HIGH<br>(60 &deg;C)</button>
                    <button class="btn-opt" style="height:125px; font-size:18px;" id="wm-3" onclick="sendTrumaCmd('water',3)">BOOST<br>(80 &deg;C)</button>
                </div>
            </div>
        </div>
    </div>
</div>
)rawliteral";

#endif // TRUMA_WEB_PART1_H




