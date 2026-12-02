#pragma once

// Adjust these if needed for your exact ESP32-S3 board.
static const int PIN_DOOR_SENSOR    = 4;
static const int PIN_BYPASS_BUTTON  = 5;
static const int PIN_BUZZER         = 6;
static const int NUM_PIXELS         = 1;

// Old discrete RGB pins, can stay for future use
static const int PIN_LED_R       = 7;
static const int PIN_LED_G       = 8;
static const int PIN_LED_B       = 9;

// NeoPixel data pin
static const int PIN_NEOPIXEL    = 48;

// Battery voltage sense ADC pin
static const int PIN_BATTERY_SENSE = 1;