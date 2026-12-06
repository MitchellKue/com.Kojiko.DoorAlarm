#include "WebPortal.h"

WebPortal::WebPortal(BaseNodeLogic& baseLogic, BaseNodeRadioEspNow& radio, uint32_t& sequenceNumber)
  : _server(80), _baseLogic(baseLogic), _radio(radio), _sequenceNumber(sequenceNumber) {
}

void WebPortal::begin() {
  registerRoutes();
  _server.begin();
  Serial.println("Web portal started");
}

void WebPortal::update() {
  _server.handleClient();
}

void WebPortal::setApMode(bool apMode) {
  _apMode = apMode;
}

void WebPortal::setNetworkLabel(const String& label) {
  _networkLabel = label;
}

bool WebPortal::hasPendingCredentials() const {
  return _hasPendingCredentials;
}

String WebPortal::pendingSsid() const {
  return _pendingSsid;
}

String WebPortal::pendingPassword() const {
  return _pendingPassword;
}

void WebPortal::clearPendingCredentials() {
  _hasPendingCredentials = false;
  _pendingSsid = "";
  _pendingPassword = "";
}

const char* WebPortal::modeToApiString(SensorMode mode) const {
  switch (mode) {
    case SensorMode::ARMED: return "armed";
    case SensorMode::BYPASS: return "bypass";
    case SensorMode::ALARM: return "alarm";
    default: return "unknown";
  }
}

const char* WebPortal::doorToApiString(bool open) const {
  return open ? "open" : "closed";
}

String WebPortal::statusJson() const {
  String json = "{";
  json += "\"mode\":\"";
  json += modeToApiString(_baseLogic.currentMode());
  json += "\",";
  json += "\"door\":\"";
  json += doorToApiString(_baseLogic.isDoorOpen());
  json += "\",";
  json += "\"batteryVoltage\":";
  json += String(_baseLogic.batteryVoltage(), 2);
  json += ",";
  json += "\"apMode\":";
  json += (_apMode ? "true" : "false");
  json += ",";
  json += "\"networkLabel\":\"";
  json += _networkLabel;
  json += "\"";
  json += "}";
  return json;
}

String WebPortal::htmlPage() const {
  String html;
  html.reserve(11000);

  html += "<!DOCTYPE html><html><head>";
  html += "<meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Door Alarm Setup</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;background:#111827;color:#f9fafb;margin:0;padding:0;}";
  html += ".wrap{max-width:560px;margin:0 auto;padding:24px;}";
  html += ".card{background:#1f2937;border-radius:12px;padding:20px;margin-bottom:20px;box-shadow:0 10px 30px rgba(0,0,0,0.25);}";
  html += "input{width:100%;padding:12px;margin-top:8px;margin-bottom:16px;border-radius:8px;border:1px solid #374151;background:#111827;color:#f9fafb;box-sizing:border-box;}";
  html += "button{width:100%;padding:12px;border:none;border-radius:8px;background:#2563eb;color:white;font-size:16px;cursor:pointer;}";
  html += "button:hover{background:#1d4ed8;}";
  html += "button:disabled{opacity:0.6;cursor:not-allowed;}";
  html += ".muted{color:#9ca3af;font-size:14px;}";
  html += ".value{font-weight:bold;color:#60a5fa;}";
  html += ".ok{color:#34d399;font-weight:bold;}";
  html += ".warn{color:#fbbf24;font-weight:bold;}";
  html += ".danger{color:#f87171;font-weight:bold;}";
  html += ".banner{display:none;background:#7f1d1d;border:1px solid #ef4444;color:#fee2e2;border-radius:12px;padding:16px;margin-bottom:20px;}";
  html += ".banner.show{display:block;}";
  html += ".small{font-size:12px;color:#9ca3af;}";
  html += ".dot{display:inline-block;width:10px;height:10px;border-radius:50%;margin-right:8px;vertical-align:middle;}";
  html += ".dot.green{background:#10b981;}";
  html += ".dot.yellow{background:#f59e0b;}";
  html += ".dot.red{background:#ef4444;}";
  html += ".actionBtn{background:#7c3aed;}";
  html += ".actionBtn:hover{background:#6d28d9;}";
  html += ".statusMsg{margin-top:12px;font-size:14px;color:#cbd5e1;min-height:20px;}";
  html += "</style></head><body>";

  html += "<div class='wrap'>";

  html += "<div id='alarmBanner' class='banner'>";
  html += "<h2 style='margin-top:0;'>Alarm Active</h2>";
  html += "<p style='margin-bottom:0;'>The monitored door has triggered the alarm state.</p>";
  html += "</div>";

  html += "<div class='card'>";
  html += "<h1>Door Alarm</h1>";
  html += "<p class='muted'>Network mode: <span id='networkMode' class='value'>";
  html += (_apMode ? "Access Point Setup" : "Connected");
  html += "</span></p>";
  html += "<p class='muted'>Network: <span id='networkLabel' class='value'>";
  html += _networkLabel;
  html += "</span></p>";
  html += "<p class='muted'>Mode: <span id='mode' class='value'>";
  html += modeToApiString(_baseLogic.currentMode());
  html += "</span></p>";
  html += "<p class='muted'>Door: <span id='door' class='value'>";
  html += doorToApiString(_baseLogic.isDoorOpen());
  html += "</span></p>";
  html += "<p class='muted'>Battery: <span id='batteryVoltage' class='value'>";
  html += String(_baseLogic.batteryVoltage(), 2);
  html += " V</span></p>";
  html += "<p class='small'>Status refreshes automatically every 3 seconds.</p>";
  html += "</div>";

  html += "<div class='card'>";
  html += "<h2>Alarm Actions</h2>";
  html += "<p class='muted'>If the alarm is sounding and the baby is visible, use this button to enter bypass and play the steady reassurance tone.</p>";
  html += "<button id='bypassBtn' class='actionBtn' type='button'>Baby Visible - Bypass Alarm</button>";
  html += "<div id='actionStatus' class='statusMsg'></div>";
  html += "</div>";

  if (_apMode) {
    html += "<div class='card'>";
    html += "<h2>Wi-Fi Setup</h2>";
    html += "<form method='POST' action='/configure'>";
    html += "<label>SSID</label>";
    html += "<input name='ssid' type='text' required>";
    html += "<label>Password</label>";
    html += "<input name='password' type='password'>";
    html += "<button type='submit'>Save and Connect</button>";
    html += "</form>";
    html += "</div>";
  }

  html += "<div class='card'>";
  html += "<h2>API</h2>";
  html += "<p class='muted'>GET /status returns current mode and door state as JSON.</p>";
  html += "<p class='muted'>POST /bypass triggers the web bypass action.</p>";
  html += "<p class='muted'>This page polls the status endpoint automatically.</p>";
  html += "</div>";

  html += "</div>";

  html += "<script>";
  html += "let lastMode='";
  html += modeToApiString(_baseLogic.currentMode());
  html += "';";
  html += "let lastDoor='";
  html += doorToApiString(_baseLogic.isDoorOpen());
  html += "';";

  html += "function setText(id,value){";
  html += "var el=document.getElementById(id);";
  html += "if(el){el.textContent=value;}";
  html += "}";

  html += "function updateBanner(mode){";
  html += "var banner=document.getElementById('alarmBanner');";
  html += "if(!banner){return;}";
  html += "if(mode==='alarm'){banner.classList.add('show');}";
  html += "else{banner.classList.remove('show');}";
  html += "}";

  html += "function maybeNotify(mode,door){";
  html += "if(mode==='alarm' && lastMode!=='alarm'){";
  html += "if('Notification' in window && Notification.permission==='granted'){";
  html += "try{new Notification('Door Alarm Alert',{body:'Alarm triggered. Door is '+door+'.'});}catch(e){}";
  html += "}";
  html += "}";
  html += "}";

  html += "function setActionStatus(msg){";
  html += "var el=document.getElementById('actionStatus');";
  html += "if(el){el.textContent=msg;}";
  html += "}";

  html += "async function refreshStatus(){";
  html += "try{";
  html += "const res=await fetch('/status',{cache:'no-store'});";
  html += "if(!res.ok){throw new Error('HTTP '+res.status);}";
  html += "const data=await res.json();";

  html += "setText('mode',data.mode||'unknown');";
  html += "setText('door',data.door||'unknown');";
  html += "setText('networkMode',data.apMode?'Access Point Setup':'Connected');";
  html += "setText('networkLabel',data.networkLabel||'');";
  html += "setText('batteryVoltage',(data.batteryVoltage !== undefined ? Number(data.batteryVoltage).toFixed(2) + ' V' : 'unknown'));";
  html += "updateBanner(data.mode||'unknown');";
  html += "maybeNotify(data.mode||'unknown',data.door||'unknown');";

  html += "lastMode=data.mode||'unknown';";
  html += "lastDoor=data.door||'unknown';";
  html += "}catch(e){";
  html += "console.log('status refresh failed',e);";
  html += "}";
  html += "}";

  html += "async function triggerBypass(){";
  html += "var btn=document.getElementById('bypassBtn');";
  html += "if(btn){btn.disabled=true;}";
  html += "setActionStatus('Sending bypass request...');";
  html += "try{";
  html += "const res=await fetch('/bypass',{method:'POST'});";
  html += "if(!res.ok){throw new Error('HTTP '+res.status);}";
  html += "const data=await res.json();";
  html += "setActionStatus(data && data.ok ? 'Bypass activated.' : 'Bypass request completed.');";
  html += "await refreshStatus();";
  html += "}catch(e){";
  html += "console.log('bypass request failed',e);";
  html += "setActionStatus('Bypass request failed. Try again.');";
  html += "}finally{";
  html += "if(btn){btn.disabled=false;}";
  html += "}";
  html += "}";

  html += "function initNotifications(){";
  html += "if('Notification' in window && Notification.permission==='default'){";
  html += "Notification.requestPermission().catch(function(){});";
  html += "}";
  html += "}";

  html += "function initActions(){";
  html += "var btn=document.getElementById('bypassBtn');";
  html += "if(btn){btn.addEventListener('click',triggerBypass);}";
  html += "}";

  html += "updateBanner(lastMode);";
  html += "initNotifications();";
  html += "initActions();";
  html += "refreshStatus();";
  html += "setInterval(refreshStatus,3000);";
  html += "</script>";

  html += "</body></html>";
  return html;
}

void WebPortal::handleRoot() {
  _server.send(200, "text/html", htmlPage());
}

void WebPortal::handleStatus() {
  _server.send(200, "application/json", statusJson());
}

void WebPortal::handleConfigure() {
  if (!_server.hasArg("ssid")) {
    _server.send(400, "text/plain", "Missing ssid");
    return;
  }

  _pendingSsid = _server.arg("ssid");
  _pendingPassword = _server.arg("password");
  _hasPendingCredentials = true;

  String html;
  html += "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Saved</title></head><body style='font-family:Arial,sans-serif;padding:24px;background:#111827;color:#f9fafb;'>";
  html += "<h1>Credentials Received</h1>";
  html += "<p>The device will try to connect to <strong>";
  html += _pendingSsid;
  html += "</strong>.</p>";
  html += "<p>You can refresh this page in a few seconds.</p>";
  html += "</body></html>";

  _server.send(200, "text/html", html);
}

void WebPortal::handleBypass() {
  uint8_t sentCount = _baseLogic.requestBypassFromWeb(_radio, _sequenceNumber);

  String json = "{";
  json += "\"ok\":true,";
  json += "\"sentCount\":";
  json += String(sentCount);
  json += ",";
  json += "\"mode\":\"";
  json += modeToApiString(_baseLogic.currentMode());
  json += "\"";
  json += "}";

  _server.send(200, "application/json", json);
}

void WebPortal::handleNotFound() {
  _server.send(404, "text/plain", "Not found");
}

void WebPortal::registerRoutes() {
  _server.on("/", HTTP_GET, [this]() { handleRoot(); });
  _server.on("/status", HTTP_GET, [this]() { handleStatus(); });
  _server.on("/configure", HTTP_POST, [this]() { handleConfigure(); });
  _server.on("/bypass", HTTP_POST, [this]() { handleBypass(); });
  _server.onNotFound([this]() { handleNotFound(); });
}