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

struct Vec3int {
  int32_t x, y, z;
};

struct Vec3Sample{
    Vec3int acceleration_mm_s2;
    Vec3int angularRate_mrad_s;
    Vec3int magneticField_nT;
    uint32_t timestampUs;
    uint8_t valid;
};

struct GnssFix {
  int32_t latitude_udeg;
  int32_t longitude_udeg;
  int32_t altitude_mm;
  uint32_t speed_mm_s;
  uint32_t course_mrad;
  uint32_t hdop_1_k;
  uint8_t satellites;
  uint32_t timestampUs;
  uint8_t valid;
  
};

struct SensorFrame {
  Vec3Sample acceleration_mm_s2;
  Vec3Sample angularRate_mrad_s;
  Vec3Sample magneticField_nT;
  GnssFix fix;
};

class SensorModule {
public:
  virtual void begin() = 0;
  virtual void poll(uint32_t nowUs, SensorFrame& frame) = 0;
  virtual ~SensorModule() {}
};

class SensorHub {
  public:
    SensorHub(TwoWire* p_i2c);
    ~SensorHub();

    SensorHub(const SensorHub&) = delete;
    SensorHub& operator=(const SensorHub&) = delete;

    void begin();
    void update();
    SensorFrame getSensorFrame();
    inline const SensorFrame& frame() const { return _frame; };

  private:
    void addModule(SensorModule* module);

    static const uint8_t MAX_MODULES = 3;

    TwoWire* i2c;
    SensorFrame _frame;
    SensorModule* _modules[MAX_MODULES];
    uint8_t _moduleCount;
    bool _started;
};

#endif