#pragma once
#include <Arduino.h>
#include "RadioProtocol.h"

inline bool isValidSensorNodeId(uint8_t nodeId) {
  return nodeId >= 1 && nodeId <= MAX_SENSOR_NODES;
}

inline bool isValidDestinationNodeId(uint8_t nodeId) {
  return isValidSensorNodeId(nodeId) ||
         nodeId == NODE_ID_BASE ||
         nodeId == NODE_ID_BROADCAST;
}

inline bool isStatusPacket(const RadioPacket& packet) {
  return packet.packetType == PacketType::STATUS;
}

inline bool isCommandPacket(const RadioPacket& packet) {
  return packet.packetType == PacketType::COMMAND;
}

inline bool isHeartbeatPacket(const RadioPacket& packet) {
  return packet.packetType == PacketType::HEARTBEAT;
}

inline const char* sensorModeToString(SensorMode mode) {
  switch (mode) {
    case SensorMode::UNKNOWN: return "UNKNOWN";
    case SensorMode::ARMED:   return "ARMED";
    case SensorMode::BYPASS:  return "BYPASS";
    case SensorMode::ALARM:   return "ALARM";
    default:                  return "UNKNOWN";
  }
}

inline const char* batteryStateToString(BatteryState state) {
  switch (state) {
    case BatteryState::UNKNOWN:      return "UNKNOWN";
    case BatteryState::HEALTHY:      return "HEALTHY";
    case BatteryState::NORMAL:       return "NORMAL";
    case BatteryState::LOW_BATTERY:  return "LOW_BATTERY";
    case BatteryState::CRITICAL:     return "CRITICAL";
    default:                         return "UNKNOWN";
  }
}

inline const char* packetTypeToString(PacketType type) {
  switch (type) {
    case PacketType::UNKNOWN:   return "UNKNOWN";
    case PacketType::STATUS:    return "STATUS";
    case PacketType::COMMAND:   return "COMMAND";
    case PacketType::HEARTBEAT: return "HEARTBEAT";
    default:                    return "UNKNOWN";
  }
}

inline const char* commandTypeToString(CommandType command) {
  switch (command) {
    case CommandType::NONE:            return "NONE";
    case CommandType::SET_MODE_ARMED:  return "SET_MODE_ARMED";
    case CommandType::SET_MODE_BYPASS: return "SET_MODE_BYPASS";
    case CommandType::CLEAR_ALARM:     return "CLEAR_ALARM";
    case CommandType::REQUEST_STATUS:  return "REQUEST_STATUS";
    case CommandType::PING:            return "PING";
    default:                           return "NONE";
  }
}

inline BatteryState batteryStateFromVoltage(float voltage) {
  if (voltage <= 0.0f) {
    return BatteryState::UNKNOWN;
  }

  if (voltage < 3.49f) {
    return BatteryState::CRITICAL;
  }

  if (voltage < 3.69f) {
    return BatteryState::LOW_BATTERY;
  }

  if (voltage < 3.99f) {
    return BatteryState::NORMAL;
  }

  return BatteryState::HEALTHY;
}