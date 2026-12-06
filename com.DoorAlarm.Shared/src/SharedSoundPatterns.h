#pragma once

#include <Arduino.h>

// durations in milliseconds
// frequencies in Hz
// frequency 0 means silence/rest

// Sound pattern for boot sequence.
static const unsigned int PATTERN_BOOT[] = {120, 70, 120};
static const unsigned int FREQ_BOOT[]    = {1200, 0, 1800};

// Sound pattern for door open.
static const unsigned int PATTERN_DOOR_OPEN[] = {120};
static const unsigned int FREQ_DOOR_OPEN[]    = {1400};

// Sound pattern for door close.
static const unsigned int PATTERN_DOOR_CLOSE[] = {80};
static const unsigned int FREQ_DOOR_CLOSE[]    = {900};

// Sound pattern for armed mode.
static const unsigned int PATTERN_MODE_ARMED[] = {60};
static const unsigned int FREQ_MODE_ARMED[]    = {2000};

// Sound pattern for bypass mode.
static const unsigned int PATTERN_MODE_BYPASS[] = {70, 60, 70};
static const unsigned int FREQ_MODE_BYPASS[]    = {1000, 0, 1500};

//  Sound pattern for bypass confirmation.
static const unsigned int PATTERN_BYPASS_CONFIRM_LONG[] = {3000};
static const unsigned int FREQ_BYPASS_CONFIRM_LONG[]    = {1200};

// Sound pattern for low battery alert.
static const unsigned int PATTERN_BATTERY_LOW[] = {70, 55, 70};
static const unsigned int FREQ_BATTERY_LOW[]    = {1350, 0, 1350};

// Sound pattern for test mode.
static const unsigned int PATTERN_TEST[] = {60, 50, 60, 50, 60};
static const unsigned int FREQ_TEST[]    = {1000, 0, 1500, 0, 2000};

// Siren-style repeating alert
static const unsigned int PATTERN_ALERT[] = {180, 80, 180, 80, 180, 120};
static const unsigned int FREQ_ALERT[]    = {1000, 0, 1400, 0, 1800, 0};