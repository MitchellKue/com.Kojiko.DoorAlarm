#include "BaseNodeLogic.h"
#include <ProtocolHelpers.h>
#include "BaseNodeCommands.h"
#include "../BaseNodeRadioEspNow.h"

BaseNodeLogic::BaseNodeLogic() {
}

void BaseNodeLogic::begin() {
  _registry.clear();
}

uint8_t BaseNodeLogic::sendBypassToAllOnlineNodes(BaseNodeRadioEspNow& radio, uint32_t& sequenceNumber) {
  uint8_t sentCount = 0;

  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (!radio.addPeer(node->macAddress)) {
      Serial.print("Failed to add peer for node ");
      Serial.println(node->nodeId);
      continue;
    }

    RadioPacket packet =
      BaseNodeCommands::createBypassCommand(node->nodeId, sequenceNumber++);

    if (radio.sendPacket(node->macAddress, packet)) {
      Serial.print("Sent SET_MODE_BYPASS to node ");
      Serial.println(node->nodeId);
      ++sentCount;
    } else {
      Serial.print("Failed to send SET_MODE_BYPASS to node ");
      Serial.println(node->nodeId);
    }
  }

  return sentCount;
}

uint8_t BaseNodeLogic::requestBypassFromWeb(BaseNodeRadioEspNow& radio, uint32_t& sequenceNumber) {
  Serial.println("Web bypass requested");
  return sendBypassToAllOnlineNodes(radio, sequenceNumber);
}

bool BaseNodeLogic::processIncomingPacket(const RadioPacket& packet, const uint8_t senderMac[6]) {
  Serial.println("BaseNodeLogic::processIncomingPacket()");
  Serial.print("  From: ");
  Serial.println(packet.fromNodeId);

  Serial.print("  To: ");
  Serial.println(packet.toNodeId);

  Serial.print("  Type: ");
  Serial.println(packetTypeToString(packet.packetType));

  // Only accept packets addressed to base or broadcast for now.
  if (packet.toNodeId != NODE_ID_BASE && packet.toNodeId != NODE_ID_BROADCAST) {
    Serial.println("  Result: REJECTED (wrong destination)");
    Serial.println();
    return false;
  }

  bool result = _registry.updateFromPacket(packet, senderMac);

  Serial.print("  Result: ");
  Serial.println(result ? "ACCEPTED" : "IGNORED");
  Serial.println();

  return result;
}

void BaseNodeLogic::update() {
  _registry.refreshOnlineStates(_offlineTimeoutMillis);
}

void BaseNodeLogic::printDashboard() const {
  _registry.printToSerial();
}

bool BaseNodeLogic::anyNodeInAlarm() const {
  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (node->mode == SensorMode::ALARM) {
      return true;
    }
  }

  return false;
}

bool BaseNodeLogic::anyNodeInBypass() const {
  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (node->mode == SensorMode::BYPASS) {
      return true;
    }
  }

  return false;
}

BaseNodeRegistry& BaseNodeLogic::registry() {
  return _registry;
}

const BaseNodeRegistry& BaseNodeLogic::registry() const {
  return _registry;
}

void BaseNodeLogic::setOfflineTimeoutMillis(unsigned long timeoutMillis) {
  _offlineTimeoutMillis = timeoutMillis;
}

SensorMode BaseNodeLogic::currentMode() const {
  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (node->mode == SensorMode::ALARM) {
      return SensorMode::ALARM;
    }
  }

  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (node->mode == SensorMode::BYPASS) {
      return SensorMode::BYPASS;
    }
  }

  return SensorMode::ARMED;
}

bool BaseNodeLogic::isDoorOpen() const {
  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (node->doorOpen) {
      return true;
    }
  }

  return false;
}

float BaseNodeLogic::batteryVoltage() const {
  float lowestVoltage = 0.0f;
  bool foundNode = false;

  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (!foundNode || node->batteryVoltage < lowestVoltage) {
      lowestVoltage = node->batteryVoltage;
      foundNode = true;
    }
  }

  return foundNode ? lowestVoltage : 0.0f;
}

BatteryState BaseNodeLogic::currentBatteryState() const {
  BatteryState worstState = BatteryState::UNKNOWN;
  bool foundNode = false;

  for (uint8_t i = 0; i < _registry.capacity(); ++i) {
    const BaseNodeState* node = _registry.getByIndex(i);
    if (node == nullptr) {
      continue;
    }

    if (!node->inUse || !node->online) {
      continue;
    }

    if (!foundNode) {
      worstState = node->batteryState;
      foundNode = true;
      continue;
    }

    if (static_cast<int>(node->batteryState) > static_cast<int>(worstState)) {
      worstState = node->batteryState;
    }
  }

  return foundNode ? worstState : BatteryState::UNKNOWN;
}