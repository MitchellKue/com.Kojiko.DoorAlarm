#include <Arduino.h>
#include "src/Config.h"
#include "src/Pins.h"
#include "src/Types.h"
#include "src/DoorSensor.h"
#include "src/Button.h"
#include "src/Beeper.h"
#include "src/LightEngineNeo.h"
#include "src/AlarmController.h"
#include "src/net/NetworkService.h"

DoorSensor doorSensor(PIN_DOOR_SENSOR, DOOR_INPUT_INVERTED, DOOR_DEBOUNCE_MS);
Button bypassButton(PIN_BYPASS_BUTTON, BUTTON_INPUT_INVERTED, BUTTON_DEBOUNCE_MS);
Beeper beeper(PIN_BUZZER);
LightEngineNeo lightEngine(PIN_NEOPIXEL, NUM_PIXELS);
BatterySensor battery(PIN_BATTERY_SENSE);
AlarmController alarmController(doorSensor, bypassButton, beeper, lightEngine, battery);
NetworkService networkService(alarmController, alarmController);

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(100);
  Serial.println();
  Serial.println("Door Alarm Boot");

  alarmController.begin();
  networkService.begin();
}

void loop() {
  alarmController.update();
  networkService.update();
}