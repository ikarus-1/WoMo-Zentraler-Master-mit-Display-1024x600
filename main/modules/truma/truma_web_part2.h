#ifndef TRUMA_WEB_PART2_H
#define TRUMA_WEB_PART2_H

const char SLAVE_HTML_PART2[] = R"rawliteral(
        <!-- SEITE 3: NACHTABSENKUNG (2-SPALTEN QUERFORMAT) -->
        <div id="view-truma_nacht" class="view-panel">
            <div class="status-header">
                <span class="header-title">AUTOM. NACHTABSENKUNG</span>
                <span class="net-status">NVS-FLASH</span>
            </div>
            <div class="cols-2">
                <!-- LINKE SPALTE: AKTIV-SCHALTER (84px) & ZEITFENSTER -->
                <div class="col-box">
                    <div class="card card-top">
                        <button class="btn-action" id="btn-nacht-toggle" style="height:56px;" onclick="toggleNacht()">NACHTABSENKUNG: AUS</button>
                    </div>
                    <div class="card card-grow">
                        <div class="card-title">STARTZEIT &amp; ENDZEIT (TAGMODUS 21 &deg;C)</div>
                        <div class="btn-grid-2">
                            <div>
                                <div class="xl-label">START (ABENDS)</div>
                                <div class="stepper-row">
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjNachtTime('start',-15)">&minus;</button>
                                    <div class="step-val" style="font-size:24px;" id="n-start-val">--:--</div>
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjNachtTime('start',15)">+</button>
                                </div>
                            </div>
                            <div>
                                <div class="xl-label">ENDE (MORGENS)</div>
                                <div class="stepper-row">
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjNachtTime('ende',-15)">&minus;</button>
                                    <div class="step-val" style="font-size:24px;" id="n-ende-val">--:--</div>
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjNachtTime('ende',15)">+</button>
                                </div>
                            </div>
                        </div>
                    </div>
                </div>

                <!-- RECHTE SPALTE: ZIEL-TEMPERATUR & KOMPLETTER ABLAUF-HINWEIS -->
                <div class="col-box">
                    <div class="card card-grow">
                        <div class="card-title">ZIEL-TEMPERATUR NACHTS (GEBL&Auml;SE HIGH)</div>
                        <div class="stepper-row">
                            <button class="btn-step" onclick="adjNachtTemp(-1.0)">&minus;</button>
                            <div class="step-val" id="n-temp-val">--.- &deg;C</div>
                            <button class="btn-step" onclick="adjNachtTemp(1.0)">+</button>
                        </div>
                    </div>
                    <div class="card" style="height:128px;">
                        <div class="card-title">ABLAUF &amp; HINWEIS</div>
                        <p style="font-size:13px; color:#D4D4D4; line-height:1.4;">
                            Zur Startzeit wird auf die Nachttemperatur (Gebl&auml;se ECO) abgesenkt. Zur Endzeit erfolgt automatisch die R&uuml;ckschaltung auf <b>21.0 &deg;C</b>. <b>Nach Neustart aus Sicherheitsgr&uuml;nden AUS.</b>
                        </p>
                    </div>
                </div>
            </div>
        </div>

        <!-- SEITE 4: TIMER (2-SPALTEN QUERFORMAT) -->
        <div id="view-truma_timer" class="view-panel">
            <div class="status-header">
                <span class="header-title">TRUMA - ZEITSCHALTUHR</span>
                <span class="net-status">NVS-FLASH</span>
            </div>
            <div class="cols-2">
                <!-- LINKE SPALTE: AKTIV-SCHALTER (84px) & START/STOPP -->
                <div class="col-box">
                    <div class="card card-top">
                        <button class="btn-action" id="btn-timer-toggle" style="height:56px;" onclick="toggleTimer()">TIMER: AUS</button>
                    </div>
                    <div class="card card-grow">
                        <div class="card-title">STARTZEIT &amp; STOPPZEIT</div>
                        <div class="btn-grid-2">
                            <div>
                                <div class="xl-label">START</div>
                                <div class="stepper-row">
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjTimerTime('start',-15)">&minus;</button>
                                    <div class="step-val" style="font-size:24px;" id="t-start-val">--:--</div>
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjTimerTime('start',15)">+</button>
                                </div>
                            </div>
                            <div>
                                <div class="xl-label">STOPP</div>
                                <div class="stepper-row">
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjTimerTime('stop',-15)">&minus;</button>
                                    <div class="step-val" style="font-size:24px;" id="t-stop-val">--:--</div>
                                    <button class="btn-step" style="width:62px;height:56px;" onclick="adjTimerTime('stop',15)">+</button>
                                </div>
                            </div>
                        </div>
                    </div>
                </div>

                <!-- RECHTE SPALTE: TEMPERATUR, HEIZMODUS & WASSERMODUS -->
                <div class="col-box">
                    <div class="card">
                        <div class="card-title">TIMER RAUMTEMPERATUR</div>
                        <div class="stepper-row">
                            <button class="btn-step" style="height:48px;" onclick="adjTimerTemp(-1.0)">&minus;</button>
                            <div class="step-val" style="font-size:26px;" id="t-temp-val">--.- &deg;C</div>
                            <button class="btn-step" style="height:48px;" onclick="adjTimerTemp(1.0)">+</button>
                        </div>
                    </div>
                    <div class="card">
                        <div class="card-title">TIMER HEIZMODUS (GEBL&Auml;SE)</div>
                        <div class="btn-grid-3">
                            <button class="btn-opt" style="height:48px;" id="tfm-1" onclick="setTimerFMode(1)">ECO</button>
                            <button class="btn-opt" style="height:48px;" id="tfm-2" onclick="setTimerFMode(2)">HIGH</button>
                            <button class="btn-opt" style="height:48px;" id="tfm-3" onclick="setTimerFMode(3)">BOOST</button>
                        </div>
                    </div>
                    <div class="card">
                        <div class="card-title">TIMER WARMWASSER-MODUS</div>
                        <div class="btn-grid-4">
                            <button class="btn-opt" style="height:48px;" id="twm-0" onclick="setTimerWMode(0)">OFF</button>
                            <button class="btn-opt" style="height:48px;" id="twm-1" onclick="setTimerWMode(1)">ECO</button>
                            <button class="btn-opt" style="height:48px;" id="twm-2" onclick="setTimerWMode(2)">HIGH</button>
                            <button class="btn-opt" style="height:48px;" id="twm-3" onclick="setTimerWMode(3)">BOOST</button>
                        </div>
                    </div>
                </div>
            </div>
        </div>
)rawliteral";

#endif // TRUMA_WEB_PART2_H

