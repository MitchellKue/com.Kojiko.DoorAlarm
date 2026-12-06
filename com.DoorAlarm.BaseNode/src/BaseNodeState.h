#pragma once

#include <Arduino.h>
#include <RadioProtocol.h>

// BaseNodeState
//
// This struct stores everything the base node currently knows
// about one sensor node.
//
// Each active sensor gets one BaseNodeState entry in the registry.
struct BaseNodeState {
  // True if this slot is currently assigned to a sensor node.
  bool inUse = false;

  // True if the sensor is considered online.
  //
  // A node becomes online when we receive a valid packet from it.
  // A node becomes offline if too much time passes without updates.
  bool online = false;

  // The sensor node ID assigned to this slot.
  uint8_t nodeId = NODE_ID_NONE;

  
  // Last known MAC address for this node.
  uint8_t macAddress[6] = {0, 0, 0, 0, 0, 0};
  
  // The last packet type we received from this node.
  // Useful for debugging.
  PacketType lastPacketType = PacketType::UNKNOWN;

  // Latest reported sensor mode.
  SensorMode mode = SensorMode::UNKNOWN;

  // Latest reported door state.
  bool doorOpen = false;

  // Latest reported battery voltage.
  float batteryVoltage = 0.0f;

  // Latest reported battery state.
  BatteryState batteryState = BatteryState::UNKNOWN;

  // Latest received sequence number.
  uint32_t lastSequenceNumber = 0;

  // Time when we most recently received ANY valid packet from this node.
  unsigned long lastSeenMillis = 0;

  // Time when we most recently received a STATUS packet from this node.
  unsigned long lastStatusMillis = 0;

  // Time when we most recently received a HEARTBEAT packet from this node.
  unsigned long lastHeartbeatMillis = 0;
};