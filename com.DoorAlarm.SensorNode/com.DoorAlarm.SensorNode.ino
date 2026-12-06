#include <Arduino.h>

#include <Beeper.h>
#include <LightEngine.h>
#include <ProtocolHelpers.h>
#include <RadioProtocol.h>
#include <Button.h>
#include <BatterySensor.h>

#include "src/SensorAlarmLogic.h"
#include "SensorConfig.h"

#include "SensorRadioEspNow.h"

// -----------------------------------------------------------------------------
// Hardware pin setup
// Replace these with your real config values if they already exist elsewhere.
// -----------------------------------------------------------------------------


static const uint8_t BATTERY_PIN = A0;
static const uint8_t DOOR_PIN = 4;
static const uint8_t BYPASS_BUTTON_PIN = 5;
static const uint8_t BUZZER_PIN = 6;
static const uint8_t LED_PIN = 48;

// -----------------------------------------------------------------------------
// Hardware objects
// -----------------------------------------------------------------------------

Button doorInput(DOOR_PIN, true);
Button bypassButton(BYPASS_BUTTON_PIN, true);
Beeper beeper(BUZZER_PIN);
LightEngine light(LED_PIN, 1);

// Example battery config:
// - ADC reference voltage: 3.3V
// - ESP32 ADC max: 4095
// - Divider scale: 2.0 for a 1:1 resistor divider
// - Low threshold: 3.5V
// - Critical threshold: 3.3V
// - Samples: 8
BatterySensor battery(BATTERY_PIN, 3.3f, 2.0f, 4095, 3.5f, 3.3f, 8);

// -----------------------------------------------------------------------------
// App objects
// -----------------------------------------------------------------------------

SensorAlarmLogic logic(doorInput, bypassButton, beeper, light, battery);
SensorRadioEspNow radio;

static uint32_t gSequenceNumber = 0;
static unsigned long gLastStatusMs = 0;

// -----------------------------------------------------------------------------
// Helpers
// -----------------------------------------------------------------------------

RadioPacket buildStatusPacket() {
  RadioPacket packet{};

  packet.fromNodeId = SENSOR_NODE_ID;
  packet.toNodeId = NODE_ID_BASE;
  packet.packetType = PacketType::STATUS;

  packet.mode = logic.currentMode();
  packet.doorOpen = logic.isDoorOpen();
  packet.batteryVoltage = logic.batteryVoltage();
  packet.batteryState = logic.currentBatteryState();

  packet.commandType = CommandType::NONE;
  packet.sequenceNumber = gSequenceNumber++;

  return packet;
}

void sendStatusPacket(const char* reason) {
  RadioPacket packet = buildStatusPacket();

  Serial.print("Sending STATUS (reason=");
  Serial.print(reason);
  Serial.println(")");

  Serial.print("  fromNodeId: ");
  Serial.println(packet.fromNodeId);

  Serial.print("  toNodeId: ");
  Serial.println(packet.toNodeId);

  Serial.print("  mode: ");
  Serial.println(sensorModeToString(packet.mode));

  Serial.print("  doorOpen: ");
  Serial.println(packet.doorOpen ? "true" : "false");

  Serial.print("  batteryVoltage: ");
  Serial.println(packet.batteryVoltage, 2);

  Serial.print("  batteryState: ");
  Serial.println(batteryStateToString(packet.batteryState));

  Serial.print("  sequenceNumber: ");
  Serial.println(packet.sequenceNumber);

  radio.sendStatusPacket(packet);
}

void handleIncomingCommands() {
  RadioPacket packet{};

  if (!radio.popPendingCommand(packet)) {
    return;
  }

  if (packet.toNodeId != SENSOR_NODE_ID &&
      packet.toNodeId != NODE_ID_BROADCAST) {
    return;
  }

  Serial.print("Received COMMAND: ");
  Serial.println(commandTypeToString(packet.commandType));

  switch (packet.commandType) {
    case CommandType::SET_MODE_ARMED:
      logic.requestSetModeArmed();
      sendStatusPacket("command:set_mode_armed");
      break;

    case CommandType::SET_MODE_BYPASS:
      logic.requestSetModeBypass();
      sendStatusPacket("command:set_mode_bypass");
      break;

    case CommandType::CLEAR_ALARM:
      logic.requestClearAlarm();
      sendStatusPacket("command:clear_alarm");
      break;

    case CommandType::REQUEST_STATUS:
      sendStatusPacket("command:request_status");
      break;

    case CommandType::PING:
      sendStatusPacket("command:ping");
      break;

    case CommandType::NONE:
    default:
      break;
  }
}

// -----------------------------------------------------------------------------
// Arduino
// -----------------------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("SensorNode booting");

  logic.begin();

  if (!radio.begin(BASE_NODE_MAC)) {
    Serial.println("Radio init failed");
  }

  sendStatusPacket("boot");

  Serial.println("Setup complete");
}

void loop() {
  logic.update();
  handleIncomingCommands();

  if (logic.consumeStateChanged()) {
    sendStatusPacket("state_changed");
  }

  unsigned long now = millis();
  if (now - gLastStatusMs >= SENSOR_STATUS_INTERVAL_MS) {
    gLastStatusMs = now;
    sendStatusPacket("periodic");
  }

  delay(10);
}