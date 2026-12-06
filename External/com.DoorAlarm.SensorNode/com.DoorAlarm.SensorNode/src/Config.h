#pragma once

static const unsigned long SERIAL_BAUD = 115200;

// Input polarity
// Adjust after testing with your real wiring.
static const bool DOOR_INPUT_INVERTED = false;
static const bool BUTTON_INPUT_INVERTED = true;

// Debounce
static const unsigned long DOOR_DEBOUNCE_MS = 30;
static const unsigned long BUTTON_DEBOUNCE_MS = 30;

// Bypass time added per button press
static const unsigned long BYPASS_INCREMENT_MS = 10000; // 10 seconds

// Startup test
static const unsigned long STARTUP_TEST_STEP_MS = 150;

// Beeper timings
static const unsigned long BEEP_SHORT_MS = 80;
static const unsigned long BEEP_MEDIUM_MS = 140;
static const unsigned long BEEP_LONG_MS = 250;
static const unsigned long BEEP_GAP_SHORT_MS = 70;
static const unsigned long BEEP_GAP_MEDIUM_MS = 130;
static const unsigned long BEEP_GAP_LONG_MS = 250;

// Alert repeating cadence
static const unsigned long ALERT_ON_MS = 160;
static const unsigned long ALERT_OFF_MS = 140;

// Light timings
static const unsigned long LIGHT_BLINK_BYPASS_MS = 250;
static const unsigned long LIGHT_BLINK_ALERT_MS = 100;
static const unsigned long LIGHT_BREATHE_IDLE_MS = 1200;
static const unsigned long LIGHT_BREATHE_LOW_BATTERY_MS = 1600;

// Battery sensing
static const float ADC_REFERENCE_VOLTAGE = 4.2f;
static const int ADC_MAX_READING = 4095;
static const float BATTERY_DIVIDER_RATIO = 2.0f; // 100k / 100k divider

// Battery thresholds for 1-cell Li-ion/LiPo
static const float BATTERY_CRITICAL_VOLTAGE = 3.30f;
static const float BATTERY_LOW_VOLTAGE = 3.50f;
static const float BATTERY_HEALTHY_VOLTAGE = 3.80f;

// Battery reminder cadence
static const unsigned long BATTERY_LOW_BEEP_REMINDER_MS = 120000;      // 2 min
static const unsigned long BATTERY_CRITICAL_BEEP_REMINDER_MS = 60000;  // 30 sec
