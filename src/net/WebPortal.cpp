#include "WebPortal.h"

WebPortal::WebPortal(IStatusSource& statusSource)
  : _server(80), _statusSource(statusSource) {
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

const char* WebPortal::modeToApiString(DeviceMode mode) const {
  switch (mode) {
    case DeviceMode::ARMED: return "armed";
    case DeviceMode::BYPASS: return "bypass";
    case DeviceMode::ALARM: return "alarm";
    default: return "unknown";
  }
}

const char* WebPortal::doorToApiString(bool open) const {
  return open ? "open" : "closed";
}

String WebPortal::statusJson() const {
  String json = "{";
  json += "\"mode\":\"";
  json += modeToApiString(_statusSource.currentMode());
  json += "\",";
  json += "\"door\":\"";
  json += doorToApiString(_statusSource.isDoorOpen());
  json += "\"";
  json += "}";
  return json;
}

String WebPortal::htmlPage() const {
  String html;
  html += "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1'>";
  html += "<title>Door Alarm Setup</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;background:#111827;color:#f9fafb;margin:0;padding:0;}";
  html += ".wrap{max-width:560px;margin:0 auto;padding:24px;}";
  html += ".card{background:#1f2937;border-radius:12px;padding:20px;margin-bottom:20px;}";
  html += "input{width:100%;padding:12px;margin-top:8px;margin-bottom:16px;border-radius:8px;border:1px solid #374151;background:#111827;color:#f9fafb;box-sizing:border-box;}";
  html += "button{width:100%;padding:12px;border:none;border-radius:8px;background:#2563eb;color:white;font-size:16px;cursor:pointer;}";
  html += ".muted{color:#9ca3af;font-size:14px;}";
  html += ".value{font-weight:bold;color:#60a5fa;}";
  html += "</style></head><body>";
  html += "<div class='wrap'>";
  html += "<div class='card'>";
  html += "<h1>Door Alarm</h1>";
  html += "<p class='muted'>Network mode: <span class='value'>";
  html += (_apMode ? "Access Point Setup" : "Connected");
  html += "</span></p>";
  html += "<p class='muted'>Network: <span class='value'>";
  html += _networkLabel;
  html += "</span></p>";
  html += "<p class='muted'>Mode: <span class='value'>";
  html += modeToApiString(_statusSource.currentMode());
  html += "</span></p>";
  html += "<p class='muted'>Door: <span class='value'>";
  html += doorToApiString(_statusSource.isDoorOpen());
  html += "</span></p>";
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
  html += "</div>";

  html += "</div></body></html>";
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

void WebPortal::handleNotFound() {
  _server.send(404, "text/plain", "Not found");
}

void WebPortal::registerRoutes() {
  _server.on("/", HTTP_GET, [this]() { handleRoot(); });
  _server.on("/status", HTTP_GET, [this]() { handleStatus(); });
  _server.on("/configure", HTTP_POST, [this]() { handleConfigure(); });
  _server.onNotFound([this]() { handleNotFound(); });
}