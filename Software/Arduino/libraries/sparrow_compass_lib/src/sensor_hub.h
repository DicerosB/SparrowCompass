#ifndef SENSOR_HUB_H
#define SENSOR_HUB_H

/*
 * sensor_hub.h
 *
 *  Created on: Dec 17, 2026
 *      Author: Manuel
 *  this module is iterfaceing with hardware sensors and provides a unified interface for accessing sensor data. 
 */

#include <Arduino.h>
#include <Wire.h>
#include "sensor_frame.h"

struct SensorConfig;

class SensorModule {
public:
  virtual void begin() = 0;
  virtual void poll(uint32_t nowUs, SensorFrame& frame) = 0;
  virtual ~SensorModule() {}
};

class SensorHub {
  public:
    SensorHub(TwoWire* p_i2c, SensorConfig* sensors);

    void begin();
    void update();
    SensorFrame* getSensorFrame();

  private:

    TwoWire* i2c;
    SensorConfig* sensors;
    SensorFrame frame;
    bool started;
};

#endif