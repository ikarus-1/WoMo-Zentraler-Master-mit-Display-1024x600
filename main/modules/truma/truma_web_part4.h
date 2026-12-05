#ifndef TRUMA_WEB_PART4_H
#define TRUMA_WEB_PART4_H

const char TRUMA_HTML_PART4[] = R"rawliteral(
<script>
    const TRUMA_CAROUSEL_NAMES = ["HEIZUNG", "WASSER", "NACHT", "TIMER", "SYSTEM 1", "SYSTEM 2"];
    const TRUMA_CAROUSEL_TABS  = ["truma", "truma_wasser", "truma_nacht", "truma_timer", "truma_system1", "truma_system2"];

    let trumaState = {
        main_sw: false, test_mode: false,
        abw: false, abw_temp: 15.0, bst: false, bst_temp: 25.0, bst_min: 30,
        room_soll: 0, last_room_soll: 21.0, energy: 0, water: 0, fan: 0, last_fan: 2,
        n_aktiv: false, n_st_h: 22, n_st_m: 0, n_en_h: 7, n_en_m: 0, n_temp: 16.0,
        t_aktiv: false, t_st_h: 6, t_st_m: 30, t_sp_h: 8, t_sp_m: 30, t_temp: 21.0, t_fmode: 1, t_wmode: 1
    };

    function enterTrumaMode() {
        ACTIVE_NAMES = TRUMA_CAROUSEL_NAMES;
        ACTIVE_TABS  = TRUMA_CAROUSEL_TABS;
        karussellStartIndex = 0;
        switchTrumaSubTab("truma");
    }

    function switchTrumaSubTab(tabId) {
        currentTab = tabId;
        document.querySelectorAll(".view-panel").forEach(p => p.style.display = "none");
        let target = document.getElementById("view-" + tabId);
        if (target) target.style.display = "flex";
        renderCarousel();
    }

    function updateTrumaPages(d) {
        let onl = !!d.truma_online;
        let net1 = document.getElementById("net-ind-1");
        if (net1) {
            net1.innerText = onl ? "TRUMA-SLAVE: ONLINE" : "TRUMA-SLAVE: OFFLINE";
            net1.style.color = onl ? "#00FF00" : "#FF0000";
        }
        let linTxt = onl ? "ESP-NOW: OK" : "ESP-NOW: GETRENNT";
        let linCol = onl ? "#00FF00" : "#FF0000";
        ["h-lin-badge", "lin-badge-w", "s1-lin"].forEach(id => {
            let el = document.getElementById(id);
            if (el) { el.innerText = linTxt; el.style.color = linCol; }
        });
        let hb = document.getElementById("h-ws-hb");
        if (hb) {
            hb.style.color = onl ? "#00FF00" : "#FF0000";
            hb.style.animation = onl ? "hbPulse 1.2s infinite" : "none";
        }
        let s1Txt = document.getElementById("s1-lin-txt");
        if (s1Txt) s1Txt.innerText = onl ? "Aktiv (ESP-NOW verbunden)" : "Kein Signal vom Truma-Slave";

        if (d.truma_main !== undefined) {
            trumaState.main_sw = !!d.truma_main;
            let mBtn = document.getElementById("btn-main-switch");
            if (mBtn) {
                mBtn.innerText = trumaState.main_sw ? "TRUMA HAUPTSCHALTER IST EIN" : "TRUMA HAUPTSCHALTER IST AUS";
                mBtn.className = trumaState.main_sw ? "btn-action btn-opt-active" : "btn-action btn-danger";
            }
        }
        if (d.truma_abw !== undefined) {
            trumaState.abw = d.truma_abw;
            let aBtn = document.getElementById("btn-abwesend");
            if (aBtn) {
                aBtn.innerText = d.truma_abw ? "ABWESEND IST: EIN" : "ABWESEND: AUS";
                aBtn.className = d.truma_abw ? "btn-action btn-opt-active" : "btn-action";
            }
        }
        if (d.truma_bst !== undefined) {
            trumaState.bst = d.truma_bst;
            let bBtn = document.getElementById("btn-boost");
            if (bBtn) {
                bBtn.innerText = d.truma_bst ? "HEIZ-BOOST IST: EIN" : "HEIZ-BOOST: AUS";
                bBtn.className = d.truma_bst ? "btn-action btn-opt-active" : "btn-action";
            }
        }
        if (d.truma_tst !== undefined) {
            trumaState.test_mode = d.truma_tst;
            let tBtn = document.getElementById("btn-test-mode");
            if (tBtn) {
                tBtn.innerText = d.truma_tst ? "TESTBETRIEB (OHNE CP PLUS): EIN" : "TESTBETRIEB (OHNE CP PLUS): AUS";
                tBtn.className = d.truma_tst ? "btn-action btn-opt-active" : "btn-action";
            }
        }
        if (d.temp !== undefined) {
            let el = document.getElementById("h-room-ist");
            if (el) el.innerText = onl ? (d.temp.toFixed(1) + " °C") : "--.- °C";
        }
        if (d.water_ist !== undefined) {
            ["h-water-ist", "w-water-ist"].forEach(id => {
                let el = document.getElementById(id);
                if (el) el.innerText = onl ? (d.water_ist.toFixed(1) + " °C") : "--.- °C";
            });
        }
        if (d.temp_soll !== undefined) {
            trumaState.room_soll = d.temp_soll;
            if (d.temp_soll >= 5.0) {
                trumaState.last_room_soll = d.temp_soll;
            }
            let toggleBtn = document.getElementById("btn-heizung-toggle");
            let sollEl = document.getElementById("h-room-soll");
            if (trumaState.main_sw && d.temp_soll >= 5.0) {
                if (sollEl) sollEl.innerText = d.temp_soll.toFixed(1) + " °C";
                if (toggleBtn) {
                    toggleBtn.innerText = "HEIZUNG IST EIN";
                    toggleBtn.className = "btn-action btn-opt-active";
                }
            } else {
                if (sollEl) sollEl.innerText = "AUS";
                if (toggleBtn) {
                    toggleBtn.innerText = "HEIZUNG IST AUS (" + trumaState.last_room_soll.toFixed(1) + " °C)";
                    toggleBtn.className = "btn-action btn-danger";
                }
            }
        }
        if (d.water_mode !== undefined) {
            trumaState.water = d.water_mode;
            highlightTrumaGroup("wm-", 4, trumaState.main_sw ? d.water_mode : 0);
        }
        if (d.fan_mode !== undefined) {
            trumaState.fan = d.fan_mode;
            if (d.fan_mode > 0) trumaState.last_fan = d.fan_mode;
            highlightTrumaGroup("fm-", 4, trumaState.main_sw ? d.fan_mode : 0);
        }

        if (d.truma_comfort) {
            let p = d.truma_comfort.split(",");
            if (p.length >= 3) {
                trumaState.abw_temp = parseFloat(p.at(0));
                trumaState.bst_temp = parseFloat(p.at(1));
                trumaState.bst_min  = parseInt(p.at(2));
                let e1 = document.getElementById("s2-abw-temp");
                let e2 = document.getElementById("s2-bst-temp");
                let e3 = document.getElementById("s2-bst-min");
                if (e1) e1.innerText = trumaState.abw_temp.toFixed(1) + " °C";
                if (e2) e2.innerText = trumaState.bst_temp.toFixed(1) + " °C";
                if (e3) e3.innerText = trumaState.bst_min + " Min.";
            }
        }
        if (d.truma_nacht) {
            let p = d.truma_nacht.split(",");
            if (p.length >= 6) {
                trumaState.n_aktiv = (parseInt(p.at(0)) !== 0);
                trumaState.n_st_h = parseInt(p.at(1)); trumaState.n_st_m = parseInt(p.at(2));
                trumaState.n_en_h = parseInt(p.at(3)); trumaState.n_en_m = parseInt(p.at(4));
                trumaState.n_temp = parseFloat(p.at(5));
                renderNachtUI();
            }
        }
        if (d.truma_timer) {
            let p = d.truma_timer.split(",");
            if (p.length >= 8) {
                trumaState.t_aktiv = (parseInt(p.at(0)) !== 0);
                trumaState.t_st_h = parseInt(p.at(1)); trumaState.t_st_m = parseInt(p.at(2));
                trumaState.t_sp_h = parseInt(p.at(3)); trumaState.t_sp_m = parseInt(p.at(4));
                trumaState.t_temp = parseFloat(p.at(5));
                trumaState.t_fmode = parseInt(p.at(6)); trumaState.t_wmode = parseInt(p.at(7));
                renderTimerUI();
            }
        }
        if (d.truma_err !== undefined) {
            let eb = document.getElementById("s1-err-box");
            if (eb) {
                eb.innerText = d.truma_txt || (d.truma_err ? "Fehler aktiv" : "Kein Fehler (Code 0)");
                eb.className = !d.truma_err ? "err-box err-ok" : "err-box err-bad";
            }
            let hErr = document.getElementById("h-err-badge");
            if (hErr) {
                hErr.innerText = !d.truma_err ? "STATUS: OK" : "FEHLER AKTIV";
                hErr.style.color = !d.truma_err ? "#00FF00" : "#FF0000";
            }
        }
        if (d.ssid !== undefined) {
            let s2 = document.getElementById("s2-ssid");
            if (s2) s2.innerText = d.ssid;
        }
    }

    function highlightTrumaGroup(prefix, count, activeIdx) {
        for (let i = 0; i < count; i++) {
            let el = document.getElementById(prefix + i);
            if (el) {
                if (i === activeIdx) el.classList.add("btn-opt-active");
                else el.classList.remove("btn-opt-active");
            }
        }
    }

    function sendTrumaCmd(cmd, val) {
        if (websocket && websocket.readyState === WebSocket.OPEN) {
            websocket.send(JSON.stringify({action: "truma_cmd", cmd: cmd, val: String(val)}));
        }
    }

    function toggleMainSwitch() { sendTrumaCmd("MAIN_SW", trumaState.main_sw ? 0 : 1); }
    function toggleAbwesend()   { sendTrumaCmd("ABWESEND", trumaState.abw ? 0 : 1); }
    function toggleBoost()      { sendTrumaCmd("BOOST", trumaState.bst ? 0 : 1); }
    function toggleTestMode()   { sendTrumaCmd("TEST_MODE", trumaState.test_mode ? 0 : 1); }

    function toggleHeizung() {
        if (!trumaState.main_sw) {
            sendTrumaCmd("MAIN_SW", 1);
            sendTrumaCmd("R_SOLL", trumaState.last_room_soll.toFixed(1));
            return;
        }
        if (trumaState.room_soll >= 5.0) {
            trumaState.last_room_soll = trumaState.room_soll;
            sendTrumaCmd("R_SOLL", 0);
            setTimeout(() => sendTrumaCmd("FAN", 0), 80);
        } else {
            sendTrumaCmd("R_SOLL", trumaState.last_room_soll.toFixed(1));
        }
    }

    function changeRoomTemp(delta) {
        let wasOff = (trumaState.room_soll < 5.0);
        let base = wasOff ? trumaState.last_room_soll : trumaState.room_soll;
        let next = wasOff ? base : (base + delta);
        if (next < 5.0) next = 5.0;
        if (next > 30.0) next = 30.0;
        trumaState.last_room_soll = next;
        if (!trumaState.main_sw) sendTrumaCmd("MAIN_SW", 1);
        sendTrumaCmd("R_SOLL", next.toFixed(1));
    }

    function adjComfort(field, delta) {
        if (field === "abw_temp") { trumaState.abw_temp = Math.min(22.0, Math.max(5.0, trumaState.abw_temp + delta)); document.getElementById("s2-abw-temp").innerText = trumaState.abw_temp.toFixed(1) + " °C"; sendTrumaCmd("ABW_TEMP", trumaState.abw_temp.toFixed(1)); }
        if (field === "bst_temp") { trumaState.bst_temp = Math.min(30.0, Math.max(18.0, trumaState.bst_temp + delta)); document.getElementById("s2-bst-temp").innerText = trumaState.bst_temp.toFixed(1) + " °C"; sendTrumaCmd("BST_TEMP", trumaState.bst_temp.toFixed(1)); }
        if (field === "bst_min")  { trumaState.bst_min  = Math.min(60, Math.max(5, trumaState.bst_min + delta)); document.getElementById("s2-bst-min").innerText = trumaState.bst_min + " Min."; sendTrumaCmd("BST_MIN", trumaState.bst_min); }
    }

    function renderNachtUI() {
        let b = document.getElementById("btn-nacht-toggle");
        if (b) {
            b.innerText = trumaState.n_aktiv ? "NACHTABSENKUNG IST: AKTIV" : "NACHTABSENKUNG IST: AUS";
            b.className = trumaState.n_aktiv ? "btn-action btn-opt-active" : "btn-action";
        }
        let sEl = document.getElementById("n-start-val");
        let eEl = document.getElementById("n-ende-val");
        let tEl = document.getElementById("n-temp-val");
        if (sEl) sEl.innerText = String(trumaState.n_st_h).padStart(2,'0') + ":" + String(trumaState.n_st_m).padStart(2,'0');
        if (eEl) eEl.innerText = String(trumaState.n_en_h).padStart(2,'0') + ":" + String(trumaState.n_en_m).padStart(2,'0');
        if (tEl) tEl.innerText = trumaState.n_temp.toFixed(1) + " °C";
    }

    function syncNachtToSlave() {
        renderNachtUI();
        let payload = (trumaState.n_aktiv ? 1 : 0) + "," + trumaState.n_st_h + "," + trumaState.n_st_m + "," +
                      trumaState.n_en_h + "," + trumaState.n_en_m + "," + trumaState.n_temp.toFixed(1);
        sendTrumaCmd("NACHT_CFG", payload);
    }

    function toggleNacht() { trumaState.n_aktiv = !trumaState.n_aktiv; syncNachtToSlave(); }
    function adjNachtTime(w, d) {
        let t = (w === "start") ? (trumaState.n_st_h * 60 + trumaState.n_st_m) : (trumaState.n_en_h * 60 + trumaState.n_en_m);
        t = (t + d + 1440) % 1440;
        if (w === "start") { trumaState.n_st_h = Math.floor(t / 60); trumaState.n_st_m = t % 60; }
        else { trumaState.n_en_h = Math.floor(t / 60); trumaState.n_en_m = t % 60; }
        syncNachtToSlave();
    }
    function adjNachtTemp(d) {
        trumaState.n_temp = Math.min(25.0, Math.max(5.0, trumaState.n_temp + d));
        syncNachtToSlave();
    }

    function renderTimerUI() {
        let b = document.getElementById("btn-timer-toggle");
        if (b) {
            b.innerText = trumaState.t_aktiv ? "TIMER IST: AKTIV" : "TIMER IST: AUS";
            b.className = trumaState.t_aktiv ? "btn-action btn-opt-active" : "btn-action";
        }
        let sEl = document.getElementById("t-start-val");
        let eEl = document.getElementById("t-stop-val");
        let tEl = document.getElementById("t-temp-val");
        if (sEl) sEl.innerText = String(trumaState.t_st_h).padStart(2,'0') + ":" + String(trumaState.t_st_m).padStart(2,'0');
        if (eEl) eEl.innerText = String(trumaState.t_sp_h).padStart(2,'0') + ":" + String(trumaState.t_sp_m).padStart(2,'0');
        if (tEl) tEl.innerText = trumaState.t_temp.toFixed(1) + " °C";
        highlightTrumaGroup("tfm-", 4, trumaState.t_fmode);
        highlightTrumaGroup("twm-", 4, trumaState.t_wmode);
    }

    function syncTimerToSlave() {
        renderTimerUI();
        let payload = (trumaState.t_aktiv ? 1 : 0) + "," + trumaState.t_st_h + "," + trumaState.t_st_m + "," +
                      trumaState.t_sp_h + "," + trumaState.t_sp_m + "," + trumaState.t_temp.toFixed(1) + "," +
                      trumaState.t_fmode + "," + trumaState.t_wmode;
        sendTrumaCmd("TIMER_CFG", payload);
    }

    function toggleTimer() { trumaState.t_aktiv = !trumaState.t_aktiv; syncTimerToSlave(); }
    function adjTimerTime(w, d) {
        let t = (w === "start") ? (trumaState.t_st_h * 60 + trumaState.t_st_m) : (trumaState.t_sp_h * 60 + trumaState.t_sp_m);
        t = (t + d + 1440) % 1440;
        if (w === "start") { trumaState.t_st_h = Math.floor(t / 60); trumaState.t_st_m = t % 60; }
        else { trumaState.t_sp_h = Math.floor(t / 60); trumaState.t_sp_m = t % 60; }
        syncTimerToSlave();
    }
    function adjTimerTemp(d) {
        trumaState.t_temp = Math.min(30.0, Math.max(5.0, trumaState.t_temp + d));
        syncTimerToSlave();
    }
    function setTimerFMode(m) { trumaState.t_fmode = m; syncTimerToSlave(); }
    function setTimerWMode(m) { trumaState.t_wmode = m; syncTimerToSlave(); }

    setInterval(() => {
        let el = document.getElementById("s1-clock");
        if (el) el.innerText = new Date().toLocaleTimeString("de-DE");
    }, 1000);
</script>
)rawliteral";

#endif // TRUMA_WEB_PART4_H





