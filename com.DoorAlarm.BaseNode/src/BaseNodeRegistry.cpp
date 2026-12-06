#include "BaseNodeRegistry.h"
#include <ProtocolHelpers.h>

BaseNodeRegistry::BaseNodeRegistry() {
  clear();
}

void BaseNodeRegistry::clear() {
  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    _nodes[i] = BaseNodeState{};
  }
}

bool BaseNodeRegistry::updateFromStatusPacket(const RadioPacket& packet) {
  // Must be a STATUS packet.
  if (!isStatusPacket(packet)) {
    return false;
  }

  // Sender must be a valid sensor node.
  if (!isValidSensorNodeId(packet.fromNodeId)) {
    return false;
  }

  BaseNodeState* node = findOrCreateNode(packet.fromNodeId);
  if (node == nullptr) {
    return false;
  }

  // Mark slot active and online.
  node->inUse = true;
  node->online = true;
  node->nodeId = packet.fromNodeId;

  // Record what kind of packet was received.
  node->lastPacketType = packet.packetType;

  // STATUS packets carry full state information.
  node->mode = packet.mode;
  node->doorOpen = packet.doorOpen;
  node->batteryVoltage = packet.batteryVoltage;
  node->batteryState = packet.batteryState;

  // Save sequence tracking.
  node->lastSequenceNumber = packet.sequenceNumber;

  // Save timestamps.
  node->lastSeenMillis = millis();
  node->lastStatusMillis = node->lastSeenMillis;

  return true;
}

bool BaseNodeRegistry::updateFromHeartbeatPacket(const RadioPacket& packet) {
  // Must be a HEARTBEAT packet.
  if (!isHeartbeatPacket(packet)) {
    return false;
  }

  // Sender must be a valid sensor node.
  if (!isValidSensorNodeId(packet.fromNodeId)) {
    return false;
  }

  BaseNodeState* node = findOrCreateNode(packet.fromNodeId);
  if (node == nullptr) {
    return false;
  }

  // Heartbeat means the node is alive.
  node->inUse = true;
  node->online = true;
  node->nodeId = packet.fromNodeId;

  // Record packet metadata.
  node->lastPacketType = packet.packetType;
  node->lastSequenceNumber = packet.sequenceNumber;

  // HEARTBEAT packets may or may not carry useful state.
  // For now, we only update the generic timestamps.
  node->lastSeenMillis = millis();
  node->lastHeartbeatMillis = node->lastSeenMillis;

  return true;
}

bool BaseNodeRegistry::updateFromPacket(const RadioPacket& packet) {
  if (isStatusPacket(packet)) {
    return updateFromStatusPacket(packet);
  }

  if (isHeartbeatPacket(packet)) {
    return updateFromHeartbeatPacket(packet);
  }

  // Base registry does not directly store command packets as node-state updates.
  return false;
}

bool BaseNodeRegistry::updateFromPacket(const RadioPacket& packet, const uint8_t senderMac[6]) {
  bool updated = updateFromPacket(packet);

  if (!updated) {
    return false;
  }

  BaseNodeState* node = findByNodeId(packet.fromNodeId);
  if (node == nullptr) {
    return false;
  }

  memcpy(node->macAddress, senderMac, 6);
  return true;
}

void BaseNodeRegistry::refreshOnlineStates(unsigned long offlineTimeoutMillis) {
  unsigned long now = millis();

  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    BaseNodeState& node = _nodes[i];

    // Ignore empty slots.
    if (!node.inUse) {
      continue;
    }

    // If too much time has passed since the last packet,
    // mark the node offline.
    if (now - node.lastSeenMillis > offlineTimeoutMillis) {
      node.online = false;
    } else {
      node.online = true;
    }
  }
}

BaseNodeState* BaseNodeRegistry::findByNodeId(uint8_t nodeId) {
  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    if (_nodes[i].inUse && _nodes[i].nodeId == nodeId) {
      return &_nodes[i];
    }
  }

  return nullptr;
}

const BaseNodeState* BaseNodeRegistry::findByNodeId(uint8_t nodeId) const {
  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    if (_nodes[i].inUse && _nodes[i].nodeId == nodeId) {
      return &_nodes[i];
    }
  }

  return nullptr;
}

BaseNodeState* BaseNodeRegistry::getByIndex(uint8_t index) {
  if (index >= MAX_SENSOR_NODES) {
    return nullptr;
  }

  return &_nodes[index];
}

const BaseNodeState* BaseNodeRegistry::getByIndex(uint8_t index) const {
  if (index >= MAX_SENSOR_NODES) {
    return nullptr;
  }

  return &_nodes[index];
}

uint8_t BaseNodeRegistry::capacity() const {
  return MAX_SENSOR_NODES;
}

uint8_t BaseNodeRegistry::activeCount() const {
  uint8_t count = 0;

  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    if (_nodes[i].inUse) {
      ++count;
    }
  }

  return count;
}

uint8_t BaseNodeRegistry::onlineCount() const {
  uint8_t count = 0;

  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    if (_nodes[i].inUse && _nodes[i].online) {
      ++count;
    }
  }

  return count;
}

void BaseNodeRegistry::printToSerial() const {
  Serial.println();
  Serial.println("================================");
  Serial.println("Base Node Registry");
  Serial.println("================================");

  Serial.print("Capacity: ");
  Serial.println(capacity());

  Serial.print("Active nodes: ");
  Serial.println(activeCount());

  Serial.print("Online nodes: ");
  Serial.println(onlineCount());

  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    const BaseNodeState& node = _nodes[i];

    if (!node.inUse) {
      continue;
    }

    Serial.print("Slot: ");
    Serial.println(i);

    Serial.print("  Node ID: ");
    Serial.println(node.nodeId);

    Serial.print("  Online: ");
    Serial.println(node.online ? "YES" : "NO");

    Serial.print("  Last Packet Type: ");
    Serial.println(packetTypeToString(node.lastPacketType));

    Serial.print("  Mode: ");
    Serial.println(sensorModeToString(node.mode));

    Serial.print("  Door: ");
    Serial.println(node.doorOpen ? "OPEN" : "CLOSED");

    Serial.print("  Battery Voltage: ");
    Serial.println(node.batteryVoltage, 2);

    Serial.print("  Battery State: ");
    Serial.println(batteryStateToString(node.batteryState));

    Serial.print("  Last Sequence Number: ");
    Serial.println(node.lastSequenceNumber);

    Serial.print("  Last Seen Millis: ");
    Serial.println(node.lastSeenMillis);

    Serial.print("  Last Status Millis: ");
    Serial.println(node.lastStatusMillis);

    Serial.print("  Last Heartbeat Millis: ");
    Serial.println(node.lastHeartbeatMillis);

    Serial.println("--------------------------------");
  }

  Serial.println("End Registry");
  Serial.println("================================");
  Serial.println();
}

BaseNodeState* BaseNodeRegistry::findOrCreateNode(uint8_t nodeId) {
  BaseNodeState* existing = findByNodeId(nodeId);
  if (existing != nullptr) {
    return existing;
  }

  BaseNodeState* freeSlot = findFreeSlot();
  if (freeSlot == nullptr) {
    return nullptr;
  }

  freeSlot->inUse = true;
  freeSlot->nodeId = nodeId;
  return freeSlot;
}

BaseNodeState* BaseNodeRegistry::findFreeSlot() {
  for (uint8_t i = 0; i < MAX_SENSOR_NODES; ++i) {
    if (!_nodes[i].inUse) {
      return &_nodes[i];
    }
  }

  return nullptr;
}