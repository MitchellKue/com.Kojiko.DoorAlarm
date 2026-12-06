#pragma once

#include <Arduino.h>
#include "BaseNodeRegistry.h"
#include "IStatusSource.h"
//#include "BaseNodeRadioEspNow.h"

// forward declaration
class BaseNodeRadioEspNow;

// BaseNodeLogic
//
// High-level controller for the base node.
//
// Responsibilities:
// - own the registry
// - process incoming packets
// - refresh online/offline status
// - print dashboard information
class BaseNodeLogic : public IStatusSource {
public:
  BaseNodeLogic();

  // Initialize base logic.
  void begin();

  uint8_t sendBypassToAllOnlineNodes(BaseNodeRadioEspNow& radio, uint32_t& sequenceNumber);

  // Web portal / remote bypass action.
  uint8_t requestBypassFromWeb(BaseNodeRadioEspNow& radio, uint32_t& sequenceNumber);

  // Process one incoming packet.
  //bool processIncomingPacket(const RadioPacket& packet);
  bool processIncomingPacket(const RadioPacket& packet, const uint8_t senderMac[6]);

  bool anyNodeInAlarm() const;
  bool anyNodeInBypass() const;
  
  // Periodic maintenance work.
  void update();

  // Print registry/debug dashboard.
  void printDashboard() const;

  // Access registry if needed.
  BaseNodeRegistry& registry();
  const BaseNodeRegistry& registry() const;

  // Set offline timeout.
  void setOfflineTimeoutMillis(unsigned long timeoutMillis);

  // IStatusSource implementation.
  SensorMode currentMode() const override;
  bool isDoorOpen() const override;
  float batteryVoltage() const override;
  BatteryState currentBatteryState() const override;

private:
  BaseNodeRegistry _registry;
  unsigned long _offlineTimeoutMillis = 15000;
};