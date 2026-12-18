#include "sensor_hub.h"
#include "board_profiles.h"


SensorHub::SensorHub(TwoWire* p_i2c, SensorConfig* sensors)
  : i2c(p_i2c),
    sensors(sensors),
    frame{},
    started(false)
{}


void SensorHub::begin() {
  if (started) return;
  if (sensors->imuModule) sensors->imuModule->begin();
  if (sensors->magnetometerModule) sensors->magnetometerModule->begin();
  if (sensors->gnssModule) sensors->gnssModule->begin();


  started = true;
}

void SensorHub::update() {
  if (!started) return;

  const uint32_t nowUs = micros();
  // poll data from sensors
  if (sensors->imuModule) sensors->imuModule->poll(nowUs, frame);
  if (sensors->magnetometerModule) sensors->magnetometerModule->poll(nowUs, frame);
  if (sensors->gnssModule) sensors->gnssModule->poll(nowUs, frame);
}

SensorFrame* SensorHub::getSensorFrame() {
  return &frame;
}
