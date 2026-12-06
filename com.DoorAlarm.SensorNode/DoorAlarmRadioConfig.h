#pragma once

#include <Arduino.h>

// ============================================================
// DoorAlarm fixed radio configuration
// ------------------------------------------------------------
// ESP-NOW is the primary transport for this system.
// To keep communication reliable, every participating device
// must operate on the same Wi-Fi channel.
//
// This channel is the single source of truth for:
// - base ESP-NOW
// - sensor ESP-NOW
// - setup/config access point
//
// If STA Wi-Fi is used, it must also match this channel.
// ============================================================
static const uint8_t DOORALARM_RADIO_CHANNEL = 6;