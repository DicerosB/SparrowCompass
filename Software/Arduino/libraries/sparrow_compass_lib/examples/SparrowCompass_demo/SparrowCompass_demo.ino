#include "SparrowCompass.h"
#include "Wire.h"

SparrowCompass sp_compass = SparrowCompass(&Wire, &Serial);

void setup() {
  sp_compass.begin();
}

void loop() {
  sp_compass.work();
}