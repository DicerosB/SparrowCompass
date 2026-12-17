#ifndef LSM9DS1_H
#define LSM9DS1_H

#include <Arduino.h>
#include <Wire.h>
#include "sensor_hub.h"

class LSM9DS1 : public SensorModule {
public:
  LSM9DS1(TwoWire* p_i2c);
  void begin();
  void poll(uint32_t nowUs, SensorFrame& frame);

private:
  TwoWire* i2c;
};

#endif // LSM9DS1_H