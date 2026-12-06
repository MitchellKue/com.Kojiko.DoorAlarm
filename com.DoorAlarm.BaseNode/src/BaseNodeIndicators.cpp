#include "BaseNodeIndicators.h"
#include <SharedColors.h>

void renderNodeIndicator(LightEngine& light, const BaseNodeState& node) {
  if (!node.inUse || !node.online) {
    light.off();
    return;
  }

  if (node.mode == SensorMode::ALARM) {
    light.setBlink(COLOR_RED, 180);
    return;
  }

  if (node.batteryState == BatteryState::LOW_BATTERY ||
      node.batteryState == BatteryState::CRITICAL) {
    light.setBlink(COLOR_ORANGE, 300);
    return;
  }

  switch (node.mode) {
    case SensorMode::ARMED:
      light.setSolid(COLOR_GREEN);
      break;

    case SensorMode::BYPASS:
      light.setSolid(COLOR_BLUE);
      break;

    case SensorMode::UNKNOWN:
    default:
      light.off();
      break;
  }
}