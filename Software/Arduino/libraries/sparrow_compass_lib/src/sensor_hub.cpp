#include "sensor_hub.h"

#include "board_profiles.h"

SensorHub::SensorHub(TwoWire* p_i2c)
    : i2c(p_i2c),
      _frame{},
      _modules{},
      _moduleCount(0),
      _started(false) {}

SensorHub::~SensorHub() {
  for (uint8_t i = 0; i < _moduleCount; ++i) {
    delete _modules[i];
  }
}

void SensorHub::addModule(SensorModule* module) {
  if (module == nullptr || _moduleCount >= MAX_MODULES) {
    return;
  }

  for (uint8_t i = 0; i < _moduleCount; ++i) {
    if (_modules[i] == module) {
      return;
    }
  }

  _modules[_moduleCount++] = module;
}

void SensorHub::begin() {
  if (_started) {
    return;
  }

  i2c->begin();

  BoardConfig config(i2c);
  addModule(config.imuModule);
  addModule(config.magnetometerModule);
  addModule(config.gnssModule);

  for (uint8_t i = 0; i < _moduleCount; ++i) {
    _modules[i]->begin();
  }

  _started = true;
}

void SensorHub::update() {
  if (!_started) {
    return;
  }

  const uint32_t nowUs = micros();
  for (uint8_t i = 0; i < _moduleCount; ++i) {
    _modules[i]->poll(nowUs, _frame);
  }
}

SensorFrame SensorHub::getSensorFrame() {
  return _frame;
}
