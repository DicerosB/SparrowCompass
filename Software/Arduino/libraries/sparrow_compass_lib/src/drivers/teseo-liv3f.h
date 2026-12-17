#ifndef TESEO_LIV3F_H
#define TESEO_LIV3F_H

#include <Arduino.h>
#include <Wire.h>
#include "sensor_hub.h"

class TESEO_LIV3F : public SensorModule {
public:
  TESEO_LIV3F(TwoWire* p_i2c);
  void begin();
  void poll(uint32_t nowUs, SensorFrame& frame);

private:
  TwoWire* i2c;
};

#endif // TESEO_LIV3F_H