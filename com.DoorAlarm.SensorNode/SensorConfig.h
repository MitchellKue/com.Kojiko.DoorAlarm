#pragma once

#include <Arduino.h>

static const uint8_t SENSOR_NODE_ID = 2;
static const uint8_t BASE_NODE_MAC[6] = {0x48, 0x27, 0xE2, 0x2F, 0x26, 0x24};

// Periodic refresh even if no state changed.
// static const unsigned long SENSOR_STATUS_INTERVAL_MS = 5000UL;
// 
// // How long each bypass request extends bypass mode.
// static const unsigned long BYPASS_INCREMENT_MS = 5UL * 60UL * 1000UL;
// 
// // Battery warning reminder intervals.
// static const unsigned long BATTERY_LOW_BEEP_REMINDER_MS = 15UL * 60UL * 1000UL;
// static const unsigned long BATTERY_CRITICAL_BEEP_REMINDER_MS = 5UL * 60UL * 1000UL;

// testing 
static const unsigned long SENSOR_STATUS_INTERVAL_MS = 5000UL;
static const unsigned long BYPASS_INCREMENT_MS = 30000UL;
static const unsigned long BATTERY_LOW_BEEP_REMINDER_MS = 30000UL;
static const unsigned long BATTERY_CRITICAL_BEEP_REMINDER_MS = 15000UL;