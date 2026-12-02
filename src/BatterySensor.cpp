#include "BatterySensor.h"
#include "Config.h"

BatterySensor::BatterySensor(int analogPin)
  : _analogPin(analogPin) {
}

void BatterySensor::begin() {
  pinMode(_analogPin, INPUT);
}

float BatterySensor::readVoltage() const {
  int raw = analogRead(_analogPin);
  float adcVoltage = (static_cast<float>(raw) / ADC_MAX_READING) * ADC_REFERENCE_VOLTAGE;
  float batteryVoltage = adcVoltage * BATTERY_DIVIDER_RATIO;
  return batteryVoltage;
}