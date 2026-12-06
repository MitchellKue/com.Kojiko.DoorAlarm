#include "BaseNodeCommands.h"
#include <ProtocolHelpers.h>

RadioPacket BaseNodeCommands::createCommandPacket(
  uint8_t toNodeId,
  CommandType commandType,
  uint32_t sequenceNumber
) {
  RadioPacket packet{};

  // Command originates from the base node.
  packet.fromNodeId = NODE_ID_BASE;

  // Destination can be a specific node or broadcast.
  packet.toNodeId = toNodeId;

  // Packet type is COMMAND.
  packet.packetType = PacketType::COMMAND;

  // These fields are not meaningful for command packets right now,
  // so we initialize them to safe defaults.
  packet.mode = SensorMode::UNKNOWN;
  packet.doorOpen = false;
  packet.batteryVoltage = 0.0f;
  packet.batteryState = BatteryState::UNKNOWN;

  // Actual command stored here.
  packet.commandType = commandType;

  // Sequence number chosen by caller.
  packet.sequenceNumber = sequenceNumber;

  return packet;
}

RadioPacket BaseNodeCommands::createArmCommand(uint8_t toNodeId, uint32_t sequenceNumber) {
  return createCommandPacket(toNodeId, CommandType::SET_MODE_ARMED, sequenceNumber);
}

RadioPacket BaseNodeCommands::createBypassCommand(uint8_t toNodeId, uint32_t sequenceNumber) {
  return createCommandPacket(toNodeId, CommandType::SET_MODE_BYPASS, sequenceNumber);
}

RadioPacket BaseNodeCommands::createClearAlarmCommand(uint8_t toNodeId, uint32_t sequenceNumber) {
  return createCommandPacket(toNodeId, CommandType::CLEAR_ALARM, sequenceNumber);
}

RadioPacket BaseNodeCommands::createRequestStatusCommand(uint8_t toNodeId, uint32_t sequenceNumber) {
  return createCommandPacket(toNodeId, CommandType::REQUEST_STATUS, sequenceNumber);
}

RadioPacket BaseNodeCommands::createPingCommand(uint8_t toNodeId, uint32_t sequenceNumber) {
  return createCommandPacket(toNodeId, CommandType::PING, sequenceNumber);
}

void BaseNodeCommands::printCommandToSerial(const RadioPacket& packet) {
  Serial.println("COMMAND PACKET");
  Serial.print("  From Node ID: ");
  Serial.println(packet.fromNodeId);

  Serial.print("  To Node ID: ");
  Serial.println(packet.toNodeId);

  Serial.print("  Packet Type: ");
  Serial.println(packetTypeToString(packet.packetType));

  Serial.print("  Command Type: ");
  Serial.println(commandTypeToString(packet.commandType));

  Serial.print("  Sequence Number: ");
  Serial.println(packet.sequenceNumber);

  Serial.println();
}