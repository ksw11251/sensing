#include <Arduino.h>
#include "sensors.h"

void setup(){
  Serial.begin(9600);
  sensors_init();
}

void loop(){
  uint32_t now = millis();
  sensors_update(now);

  Serial.println(sensors_get_light(), 4);
  delay(1);
}
