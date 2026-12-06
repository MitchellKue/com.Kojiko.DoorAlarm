#pragma once

#include <Arduino.h>
#include "SharedColors.h"

// durations in milliseconds
// true = light on
// false = light off

// Light pattern for boot sequence.
// This is a repeating pattern of blue light on/off.
static const unsigned int LIGHT_PATTERN_BOOT[] = {120, 70, 120};
static const bool LIGHT_STATE_BOOT[]           = {true, false, true};
static const RgbColor LIGHT_COLOR_BOOT         = COLOR_BLUE;

// Light pattern for door open.
// This is a single green light on.
static const unsigned int LIGHT_PATTERN_DOOR_OPEN[] = {120};
static const bool LIGHT_STATE_DOOR_OPEN[]           = {true};
static const RgbColor LIGHT_COLOR_DOOR_OPEN         = COLOR_GREEN;

// Light pattern for door close.
// This is a single green light on.
static const unsigned int LIGHT_PATTERN_DOOR_CLOSE[] = {80};
static const bool LIGHT_STATE_DOOR_CLOSE[]           = {true};
static const RgbColor LIGHT_COLOR_DOOR_CLOSE         = COLOR_GREEN;

// Light pattern for armed mode.
// This is a single red light on.
static const unsigned int LIGHT_PATTERN_MODE_ARMED[] = {60};
static const bool LIGHT_STATE_MODE_ARMED[]           = {true};
static const RgbColor LIGHT_COLOR_MODE_ARMED         = COLOR_RED;

// Light pattern for bypass mode. 
//This is a repeating pattern of blue light on/off.
static const unsigned int LIGHT_PATTERN_MODE_BYPASS[] = {70, 60, 70};
static const bool LIGHT_STATE_MODE_BYPASS[]           = {true, false, true};
static const RgbColor LIGHT_COLOR_MODE_BYPASS         = COLOR_BLUE;

// Light pattern for bypass confirmation. 
// This is a long blue light on.
static const unsigned int LIGHT_PATTERN_BYPASS_CONFIRM_LONG[] = {3000};
static const bool LIGHT_STATE_BYPASS_CONFIRM_LONG[]           = {true};
static const RgbColor LIGHT_COLOR_BYPASS_CONFIRM_LONG         = COLOR_BLUE;

// Light pattern for low battery alert. 
// This is a repeating pattern of amber light on/off.
static const unsigned int LIGHT_PATTERN_BATTERY_LOW[] = {70, 55, 70};
static const bool LIGHT_STATE_BATTERY_LOW[]           = {true, false, true};
static const RgbColor LIGHT_COLOR_BATTERY_LOW         = COLOR_AMBER;

static const unsigned int LIGHT_PATTERN_TEST[] = {60, 50, 60, 50, 60};
static const bool LIGHT_STATE_TEST[]           = {true, false, true, false, true};
static const RgbColor LIGHT_COLOR_TEST         = COLOR_PURPLE;

// Siren-style repeating alert
// This is a repeating pattern of red light on/off.
static const unsigned int LIGHT_PATTERN_ALERT[] = {180, 80, 180, 80, 180, 120};
static const bool LIGHT_STATE_ALERT[]           = {true, false, true, false, true, false};
static const RgbColor LIGHT_COLOR_ALERT         = COLOR_RED;