#include "web_server.h"
#include "config.h"
#include "sensors.h"
#include "relays.h"
#include "wifi_manager.h"
#include "sound_player.h"

#include <WiFi.h>
#include <ESPAsyncWebServer.h>

static AsyncWebServer server(80);

static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Smart Home</title>
<style>
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:-apple-system,BlinkMacSystemFont,'Segoe UI',Roboto,sans-serif;background:#0f0f1a;color:#e0e0e0;min-height:100vh;padding:12px 12px 24px}
.wrap{max-width:480px;margin:0 auto}
h1{text-align:center;margin-bottom:4px;font-size:1.4rem;color:#00d4ff;letter-spacing:0.5px}
.subtitle{text-align:center;color:#4a5568;font-size:0.7rem;margin-bottom:14px}
.alerts{margin-bottom:12px}
.alert-bar{color:#fff;text-align:center;padding:10px 14px;border-radius:10px;font-weight:600;font-size:0.85rem;margin-bottom:6px;display:none;animation:slideIn 0.3s ease}
.alert-bar.show{display:block}
.alert-danger{background:linear-gradient(135deg,#e53e3e,#c53030)}
.alert-warn{background:linear-gradient(135deg,#d69e2e,#b7791f)}
.alert-info{background:linear-gradient(135deg,#3182ce,#2b6cb0)}
@keyframes slideIn{from{opacity:0;transform:translateY(-8px)}to{opacity:1;transform:translateY(0)}}
@keyframes pulse{0%,100%{opacity:1}50%{opacity:0.5}}
.card{background:#16213e;border-radius:14px;padding:16px;margin-bottom:12px;box-shadow:0 4px 20px rgba(0,0,0,0.4);border:1px solid #1e2d4a}
.card h2{font-size:0.8rem;color:#5a6a8a;margin-bottom:10px;text-transform:uppercase;letter-spacing:1.5px;display:flex;align-items:center;gap:8px}
.card h2 span{font-size:1.1rem}
.row{display:flex;justify-content:space-between;align-items:center;padding:7px 0;border-bottom:1px solid rgba(255,255,255,0.04)}
.row:last-child{border-bottom:none}
.rlbl{color:#6b7fa3;font-size:0.82rem}
.rval{font-size:1rem;font-weight:700}
.v-ok{color:#68d391}
.v-warn{color:#f6e05e;animation:pulse 2s infinite}
.v-danger{color:#fc8181;animation:pulse 0.8s infinite}
.v-open{color:#fc8181}
.v-closed{color:#68d391}
.dev-grid{display:grid;grid-template-columns:1fr 1fr;gap:10px}
.dev-btn{border:none;border-radius:12px;padding:16px 8px;cursor:pointer;transition:all 0.2s ease;text-align:center;position:relative;overflow:hidden}
.dev-btn .icon{font-size:1.6rem;display:block;margin-bottom:4px}
.dev-btn .dlbl{font-size:0.75rem;font-weight:600;display:block}
.dev-btn .dstate{font-size:0.65rem;display:block;margin-top:2px;opacity:0.8}
.dev-btn.on{background:linear-gradient(135deg,#00d4ff,#0099cc);color:#0a1628;box-shadow:0 4px 15px rgba(0,212,255,0.3)}
.dev-btn.off{background:#1e2d4a;color:#5a6a8a}
.dev-btn:active{transform:scale(0.95)}
.snd-section{display:none}
.snd-row{display:flex;align-items:center;gap:10px;margin-bottom:10px}
.snd-row label{color:#6b7fa3;font-size:0.82rem;min-width:50px}
.snd-row input[type=range]{flex:1;accent-color:#00d4ff;height:4px}
.snd-row .vnum{color:#00d4ff;font-weight:700;font-size:0.9rem;min-width:24px;text-align:right}
.mute-btn{border:none;border-radius:8px;padding:8px 16px;font-size:0.8rem;font-weight:600;cursor:pointer;transition:all 0.2s}
.mute-btn.muted{background:#e53e3e;color:#fff}
.mute-btn.unmuted{background:#1e2d4a;color:#68d391}
.test-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;margin-top:10px}
.test-btn{border:1px solid #1e2d4a;border-radius:8px;padding:8px 4px;background:#0f1729;color:#6b7fa3;font-size:0.65rem;font-weight:600;cursor:pointer;transition:all 0.15s;text-align:center}
.test-btn:hover{background:#1e2d4a;color:#00d4ff;border-color:#00d4ff}
.test-btn:active{transform:scale(0.95)}
.footer{text-align:center;color:#2d3748;font-size:0.65rem;margin-top:14px;line-height:1.6}
</style>
</head>
<body>
<div class="wrap">
<h1>&#127968; Smart Home</h1>
<p class="subtitle">ESP32-S3 Local Control &bull; No Internet Required</p>
<div class="alerts">
<div id="al-gas" class="alert-bar alert-danger"></div>
<div id="al-temp" class="alert-bar alert-warn"></div>
<div id="al-door" class="alert-bar alert-info"></div>
</div>
<div class="card">
<h2><span>&#127777;</span> Environment</h2>
<div class="row"><span class="rlbl">&#127777; Temperature</span><span class="rval" id="temp">--</span></div>
<div class="row"><span class="rlbl">&#128167; Humidity</span><span class="rval" id="hum">--</span></div>
<div class="row"><span class="rlbl">&#9729;&#65039; Gas (CO)</span><span class="rval" id="gas">--</span></div>
<div class="row"><span class="rlbl">&#128682; Door</span><span class="rval" id="door">--</span></div>
</div>
<div class="card">
<h2><span>&#9889;</span> Devices</h2>
<div class="dev-grid">
<button class="dev-btn off" id="r0" onclick="toggle(0)"><span class="icon">&#128161;</span><span class="dlbl">)rawliteral"
RELAY_1_LABEL R"rawliteral(</span><span class="dstate">OFF</span></button>
<button class="dev-btn off" id="r1" onclick="toggle(1)"><span class="icon">&#128161;</span><span class="dlbl">)rawliteral"
RELAY_2_LABEL R"rawliteral(</span><span class="dstate">OFF</span></button>
<button class="dev-btn off" id="r2" onclick="toggle(2)"><span class="icon">&#127744;</span><span class="dlbl">)rawliteral"
RELAY_3_LABEL R"rawliteral(</span><span class="dstate">OFF</span></button>
<button class="dev-btn off" id="r3" onclick="toggle(3)"><span class="icon">&#128268;</span><span class="dlbl">)rawliteral"
RELAY_4_LABEL R"rawliteral(</span><span class="dstate">OFF</span></button>
</div>
</div>
<div class="card snd-section" id="snd-card">
<h2><span>&#128266;</span> Sound Control</h2>
<div class="snd-row">
<button class="mute-btn unmuted" id="mute-btn" onclick="toggleMute()">&#128264; Unmuted</button>
</div>
<div style="color:#5a6a8a;font-size:0.7rem;margin:8px 0 4px;text-transform:uppercase;letter-spacing:1px">Test Sounds</div>
<div class="test-grid">
<button class="test-btn" onclick="testSnd(1)">&#127925; Startup</button>
<button class="test-btn" onclick="testSnd(2)">&#128682; Door Open</button>
<button class="test-btn" onclick="testSnd(3)">&#128683; Door Close</button>
<button class="test-btn" onclick="testSnd(4)">&#128161; Light1 On</button>
<button class="test-btn" onclick="testSnd(5)">&#128161; Light1 Off</button>
<button class="test-btn" onclick="testSnd(6)">&#128161; Light2 On</button>
<button class="test-btn" onclick="testSnd(7)">&#128161; Light2 Off</button>
<button class="test-btn" onclick="testSnd(8)">&#127744; Fan On</button>
<button class="test-btn" onclick="testSnd(9)">&#127744; Fan Off</button>
<button class="test-btn" onclick="testSnd(10)">&#128268; Appl On</button>
<button class="test-btn" onclick="testSnd(11)">&#128268; Appl Off</button>
<button class="test-btn" onclick="testSnd(12)">&#9888; Gas Warn</button>
<button class="test-btn" onclick="testSnd(13)">&#128680; Gas Danger</button>
<button class="test-btn" onclick="testSnd(14)">&#127777; Temp High</button>
<button class="test-btn" onclick="testSnd(15)">&#10052; Temp Low</button>
</div>
</div>
<p class="footer">Auto-updates every 2s<br>Connected to <b>)rawliteral" WIFI_SSID R"rawliteral(</b></p>
</div>
<script>
const icons=['&#128161;','&#128161;','&#127744;','&#128268;'];
const labels=[')rawliteral" RELAY_1_LABEL R"rawliteral(',')rawliteral" RELAY_2_LABEL R"rawliteral(',')rawliteral" RELAY_3_LABEL R"rawliteral(',')rawliteral" RELAY_4_LABEL R"rawliteral('];
let isMuted=false;
function testSnd(t){fetch('/api/sound?t='+t,{method:'POST'});}
function toggleMute(){fetch('/api/mute?m='+(isMuted?'0':'1'),{method:'POST'}).then(()=>update());}
function toggle(i){fetch('/api/toggle?r='+i,{method:'POST'}).then(()=>setTimeout(update,150));}
function update(){
fetch('/api/status').then(r=>r.json()).then(d=>{
let te=document.getElementById('temp');
te.textContent=d.temp.toFixed(1)+' \u00B0C';
te.className='rval'+(d.temp>=40?' v-danger':d.temp<=5?' v-warn':' v-ok');
let he=document.getElementById('hum');
he.textContent=d.hum.toFixed(1)+' %';
he.className='rval v-ok';
let ge=document.getElementById('gas');
ge.textContent=d.gas;
ge.className='rval'+(d.gas_danger?' v-danger':d.gas_warn?' v-warn':' v-ok');
let de=document.getElementById('door');
de.textContent=d.door?'OPEN':'CLOSED';
de.className='rval '+(d.door?'v-open':'v-closed');
let ag=document.getElementById('al-gas');
if(d.gas_danger){ag.textContent='&#128680; DANGER: High CO gas detected! Level: '+d.gas;ag.className='alert-bar alert-danger show';}
else if(d.gas_warn){ag.textContent='&#9888; Warning: Elevated CO level ('+d.gas+')';ag.className='alert-bar alert-warn show';}
else{ag.className='alert-bar alert-danger';}
let at=document.getElementById('al-temp');
if(d.temp>=40){at.textContent='&#127777; High temperature alert: '+d.temp.toFixed(1)+'\u00B0C';at.className='alert-bar alert-warn show';}
else if(d.temp<=5&&d.temp>0){at.textContent='&#10052; Low temperature alert: '+d.temp.toFixed(1)+'\u00B0C';at.className='alert-bar alert-info show';}
else{at.className='alert-bar alert-warn';}
let ad=document.getElementById('al-door');
if(d.door){ad.textContent='&#128682; Door is OPEN';ad.className='alert-bar alert-info show';}
else{ad.className='alert-bar alert-info';}
for(let i=0;i<4;i++){
let b=document.getElementById('r'+i);
let on=d.relays[i];
b.className='dev-btn '+(on?'on':'off');
b.innerHTML='<span class="icon">'+icons[i]+'</span><span class="dlbl">'+labels[i]+'</span><span class="dstate">'+(on?'ON':'OFF')+'</span>';
}
let sc=document.getElementById('snd-card');
if(d.sound){
sc.style.display='block';
isMuted=d.muted;
let mb=document.getElementById('mute-btn');
mb.className='mute-btn '+(isMuted?'muted':'unmuted');
mb.innerHTML=isMuted?'&#128263; Muted':'&#128264; Unmuted';
}else{sc.style.display='none';}
}).catch(e=>console.log(e));
}
setInterval(update,2000);
update();
</script>
</body>
</html>
)rawliteral";

static void handleStatus(AsyncWebServerRequest *request) {
    String json = "{";
    json += "\"temp\":" + String(sensors_getTemperature(), 1) + ",";
    json += "\"hum\":" + String(sensors_getHumidity(), 1) + ",";
    json += "\"gas\":" + String(sensors_getGasLevel()) + ",";
    json += "\"gas_warn\":" + String(sensors_isGasWarning() ? "true" : "false") + ",";
    json += "\"gas_danger\":" + String(sensors_isGasDanger() ? "true" : "false") + ",";
    json += "\"door\":" + String(sensors_isDoorOpen() ? "true" : "false") + ",";
    json += "\"relays\":[";
    for (int i = 0; i < NUM_RELAYS; i++) {
        json += relays_getState(i) ? "true" : "false";
        if (i < NUM_RELAYS - 1) json += ",";
    }
    json += "],";
    json += "\"sound\":" + String(sound_isAvailable() ? "true" : "false") + ",";
    json += "\"volume\":" + String(sound_getVolume()) + ",";
    json += "\"muted\":" + String(sound_isMuted() ? "true" : "false");
    json += "}";
    request->send(200, "application/json", json);
}

static void handleToggle(AsyncWebServerRequest *request) {
    if (request->hasParam("r")) {
        int relay = request->getParam("r")->value().toInt();
        relays_toggle(relay);
        request->send(200, "text/plain", "OK");
    } else {
        request->send(400, "text/plain", "Missing relay parameter");
    }
}

static void handleSetRelay(AsyncWebServerRequest *request) {
    if (request->hasParam("r") && request->hasParam("s")) {
        int relay = request->getParam("r")->value().toInt();
        bool state = request->getParam("s")->value().toInt() == 1;
        relays_setState(relay, state);
        request->send(200, "text/plain", "OK");
    } else {
        request->send(400, "text/plain", "Missing parameters");
    }
}

void webserver_init() {
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send_P(200, "text/html", INDEX_HTML);
    });

    server.on("/api/status", HTTP_GET, handleStatus);
    server.on("/api/toggle", HTTP_POST, handleToggle);
    server.on("/api/set", HTTP_POST, handleSetRelay);

    server.on("/api/volume", HTTP_POST, [](AsyncWebServerRequest *request) {
        if (request->hasParam("v")) {
            int vol = request->getParam("v")->value().toInt();
            sound_setVolume(vol);
            request->send(200, "text/plain", "OK");
        } else {
            request->send(400, "text/plain", "Missing volume parameter");
        }
    });

    server.on("/api/sound", HTTP_POST, [](AsyncWebServerRequest *request) {
        if (request->hasParam("t")) {
            int track = request->getParam("t")->value().toInt();
            sound_play(track);
            request->send(200, "text/plain", "OK");
        } else {
            request->send(400, "text/plain", "Missing track parameter");
        }
    });

    server.on("/api/mute", HTTP_POST, [](AsyncWebServerRequest *request) {
        if (request->hasParam("m")) {
            bool m = request->getParam("m")->value().toInt() == 1;
            sound_setMute(m);
            request->send(200, "text/plain", "OK");
        } else {
            request->send(400, "text/plain", "Missing mute parameter");
        }
    });

    server.begin();
    Serial.println("[WebServer] Started on port 80");
}
