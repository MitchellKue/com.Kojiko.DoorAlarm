#pragma once

#include <Arduino.h>
#include "BaseNodeState.h"

// BaseNodeRegistry
//
// Fixed-size registry used by the base node to track all known sensor nodes.
class BaseNodeRegistry {
public:
  BaseNodeRegistry();

  // Reset registry to empty state.
  void clear();

  // Update registry from a STATUS packet.
  bool updateFromStatusPacket(const RadioPacket& packet);

  // Update registry from a HEARTBEAT packet.
  bool updateFromHeartbeatPacket(const RadioPacket& packet);

  // Generic packet updater.
  // This can be used by higher-level code to pass in any packet.
  bool updateFromPacket(const RadioPacket& packet);
  bool updateFromPacket(const RadioPacket& packet, const uint8_t senderMac[6]);

  // Mark stale nodes offline if they have not been seen recently.
  void refreshOnlineStates(unsigned long offlineTimeoutMillis);

  // Find a node by node ID.
  BaseNodeState* findByNodeId(uint8_t nodeId);
  const BaseNodeState* findByNodeId(uint8_t nodeId) const;

  // Access a node by registry slot index.
  BaseNodeState* getByIndex(uint8_t index);
  const BaseNodeState* getByIndex(uint8_t index) const;

  // Registry stats.
  uint8_t capacity() const;
  uint8_t activeCount() const;
  uint8_t onlineCount() const;

  // Debug output.
  void printToSerial() const;

private:
  BaseNodeState _nodes[MAX_SENSOR_NODES];

  // Return existing node slot or allocate a new one.
  BaseNodeState* findOrCreateNode(uint8_t nodeId);

  // Return first free slot.
  BaseNodeState* findFreeSlot();
};