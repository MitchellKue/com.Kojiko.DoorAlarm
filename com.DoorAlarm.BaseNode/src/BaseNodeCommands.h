#pragma once

  #include <Arduino.h>
  #include <RadioProtocol.h>

// BaseNodeCommands
//
// This class builds COMMAND packets that the base node can send to sensors.
//
// For now, this class only creates packets and prints debug output.
// Later, real radio transmit code can be added.
class BaseNodeCommands {
public:
  // Build a generic command packet.
  static RadioPacket createCommandPacket(
    uint8_t toNodeId,
    CommandType commandType,
    uint32_t sequenceNumber
  );

  // High-level helpers for common commands.
  static RadioPacket createArmCommand(uint8_t toNodeId, uint32_t sequenceNumber);
  static RadioPacket createBypassCommand(uint8_t toNodeId, uint32_t sequenceNumber);
  static RadioPacket createClearAlarmCommand(uint8_t toNodeId, uint32_t sequenceNumber);
  static RadioPacket createRequestStatusCommand(uint8_t toNodeId, uint32_t sequenceNumber);
  static RadioPacket createPingCommand(uint8_t toNodeId, uint32_t sequenceNumber);

  // Debug helper to print a command packet.
  static void printCommandToSerial(const RadioPacket& packet);
};