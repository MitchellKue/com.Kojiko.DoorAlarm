#include <Arduino.h>
#include <WiFi.h>
#include <Beeper.h>
#include <LightEngine.h>
#include <SharedColors.h>
#include "src/BaseNodeLogic.h"
#include "src/BaseNodeIndicators.h"
#include "BaseNodeRadioEspNow.h"
#include "BaseWifiManager.h"
#include "WebPortal.h"

static const uint8_t BUTTON_PIN = 4;
static const uint8_t BUZZER_PIN = 5;
static const uint8_t SYSTEM_LED_PIN = 49;
static const uint8_t NODE1_LED_PIN = 48;
static const uint8_t NODE2_LED_PIN = 8;
static const uint8_t NODE3_LED_PIN = 9;

uint32_t gSequenceNumber = 1;

Beeper beeper(BUZZER_PIN);
LightEngine systemLight(SYSTEM_LED_PIN, 1);
LightEngine nodeLights[] = {
  LightEngine(NODE1_LED_PIN, 1),
  LightEngine(NODE2_LED_PIN, 1),
  LightEngine(NODE3_LED_PIN, 1)
};

BaseNodeLogic baseLogic;
BaseNodeRadioEspNow radio;
BaseWifiManager wifiManager;
WebPortal webPortal(baseLogic, radio, gSequenceNumber);

// ============================================================
// handleButton()
// ------------------------------------------------------------
// Local hardware bypass button.
//
// Pressing the button sends a bypass command to all currently
// online nodes using the original base logic path.
// ============================================================
void handleButton() {
  static bool lastReading = HIGH;
  static bool stableState = HIGH;
  static unsigned long lastDebounceTime = 0;
  const unsigned long debounceMs = 50;

  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime > debounceMs) {
    if (stableState != reading) {
      stableState = reading;

      if (stableState == LOW) {
        uint8_t sentCount = baseLogic.sendBypassToAllOnlineNodes(radio, gSequenceNumber);
        Serial.print("Bypass sent to nodes: ");
        Serial.println(sentCount);
      }
    }
  }

  lastReading = reading;
}

// ============================================================
// setup()
// ------------------------------------------------------------
// Boot order is important:
//
// 1. initialize local peripherals
// 2. initialize base logic
// 3. initialize Wi-Fi first so the radio channel is decided
// 4. initialize ESP-NOW after Wi-Fi/channel is established
// 5. initialize the web portal
//
// This prevents Wi-Fi from reconfiguring the radio after
// ESP-NOW is already active.
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("BaseNode booting");

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  beeper.begin();
  systemLight.begin();

  for (auto& light : nodeLights) {
    light.begin();
    light.off();
  }

  Serial.println("Inputs and Output configured.");
  baseLogic.begin();

  Serial.println("Base logic running.");
  // Start Wi-Fi first so channel policy is established before ESP-NOW
  //wifiManager.begin();

  // Then start ESP-NOW on the established channel
  if (!radio.begin()) {
    Serial.println("Radio init failed");
  }
  Serial.println("ESP32 NOW started.");

  // webPortal.setApMode(wifiManager.isApMode());
  // webPortal.setNetworkLabel(wifiManager.networkLabel());
  // webPortal.begin();

  //Serial.print("Wi-Fi mode: ");
  //Serial.println(wifiManager.isApMode() ? "AP" : "STA");

  //Serial.print("Network label: ");
  //Serial.println(wifiManager.networkLabel());

  //Serial.print("IP address: ");
  //Serial.println(wifiManager.ipAddressString());

  beeper.play(BeepPattern::BOOT);
  systemLight.setSolid(COLOR_BLUE);

  Serial.println("Setup complete");
}

// ============================================================
// loop()
// ------------------------------------------------------------
// Main runtime loop:
//
// - process inbound ESP-NOW packets
// - refresh registry online/offline state
// - handle local bypass button
// - service web portal
// - store submitted Wi-Fi credentials
// - update per-node indicators
// - update main system alarm/mode indicators
//
// Current intended output behavior:
// - alarm  -> red blink + alert beep
// - bypass -> blue breathe
// - normal -> solid green
// ============================================================
void loop() {
  RadioPacket packet{};
  uint8_t senderMac[6];

  if (radio.popPendingPacket(packet, senderMac)) {
    bool accepted = baseLogic.processIncomingPacket(packet, senderMac);
    if (accepted) {
      baseLogic.printDashboard();
    }
  }

  baseLogic.update();

  // action button handling
  handleButton();

  //webPortal.update();

  //if (webPortal.hasPendingCredentials()) {
  //  String ssid = webPortal.pendingSsid();
  //  String password = webPortal.pendingPassword();
//
  //  webPortal.clearPendingCredentials();
//
  //  if (wifiManager.saveCredentials(ssid, password)) {
  //    Serial.println("Wi-Fi credentials saved. Restarting...");
  //    delay(500);
  //    ESP.restart();
  //  } else {
  //    Serial.println("Failed to save Wi-Fi credentials.");
  //  }
  //}

  for (uint8_t i = 0; i < baseLogic.registry().capacity() && i < 3; ++i) {
    const BaseNodeState* node = baseLogic.registry().getByIndex(i);
    if (node != nullptr) {
      renderNodeIndicator(nodeLights[i], *node);
    }
  }

  // any node in alarm mode
  if (baseLogic.anyNodeInAlarm()) {
    beeper.play(BeepPattern::ALERT);
    systemLight.setBlink(COLOR_RED, 180);
  }

  // any node in bypass mode
  else if (baseLogic.anyNodeInBypass()) {
    //beeper.play(BeepPattern::MODE_BYPASS);
    beeper.stop();
    systemLight.setBreathe(COLOR_BLUE, 180);
  }

  // all good, no alarms or bypasses
  else {
    beeper.stop();
    systemLight.setSolid(COLOR_GREEN);
  }

  beeper.update();
  systemLight.update();

  for (auto& light : nodeLights) {
    light.update();
  }

  delay(10);
}