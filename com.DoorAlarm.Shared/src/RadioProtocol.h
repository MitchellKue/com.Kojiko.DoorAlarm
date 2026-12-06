#pragma once
#include <Arduino.h>
#include "CommonTypes.h"

// Maximum number of sensor nodes the base node will track.
constexpr uint8_t MAX_SENSOR_NODES = 5;

// Special node IDs.
constexpr uint8_t NODE_ID_NONE = 0;
constexpr uint8_t NODE_ID_BASE = 254;
constexpr uint8_t NODE_ID_BROADCAST = 255;

// Packet type used for radio communication between nodes.
enum class PacketType : uint8_t {
  UNKNOWN = 0,
  STATUS = 1,
  COMMAND = 2,
  HEARTBEAT = 3
};

// Command type used inside COMMAND packets.
enum class CommandType : uint8_t {
  NONE = 0,
  SET_MODE_ARMED = 1,
  SET_MODE_BYPASS = 2,
  CLEAR_ALARM = 3,
  REQUEST_STATUS = 4,
  PING = 5
};

// Main radio packet.
// Keep this simple and fixed-size for now.
struct RadioPacket {
  uint8_t fromNodeId;
  uint8_t toNodeId;
  PacketType packetType;

  SensorMode mode;
  bool doorOpen;
  float batteryVoltage;
  BatteryState batteryState;

  CommandType commandType;
  uint32_t sequenceNumber;
};