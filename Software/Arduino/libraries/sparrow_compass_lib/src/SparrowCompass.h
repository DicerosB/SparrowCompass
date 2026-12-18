#ifndef _SPARROWCOMPASS_H_
#define _SPARROWCOMPASS_H_

// boot flag value for entering bootloader mode
#define DFU_BOOT_FLAG 0xDEADBEEF

// config
#define SPARROW_BOARD_PROFILE SPARROW_BOARD_PROFILE_SPARROW_V1
#define MAIN_INTERVAL 10000 // in us (10ms)
#define BLINK_INTERVAL 1000000 // in us (1s)

#include <Arduino.h>
#include <Wire.h>
#include <ostream>
#include "Streaming.h"
#include "board_profiles.h"
#include "sensor_hub.h"
#include "sensor_frame.h"

// project metadata
#define PROJECT_VERSION "0.0.2"
#define PROJECT_AUTHOR "Petzoldt"

extern int _bflag;
const String hello_world_message = F(
  "\n~~~~~ Sparrow Compass ~~~~~~~\n"
  " Arduino Library\n"
  " Project Version: " PROJECT_VERSION "\n"
  " Author: " PROJECT_AUTHOR
  "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n\n");
  

#ifdef __cplusplus
extern "C" {
#endif

class SparrowCompass{
  public:
  
  SparrowCompass(TwoWire* p_i2c, USBSerial* p_usb);
  void begin();
  void work();

  private:
  uint8_t plot_mode; // 0bxxxxxgam 
  uint32_t loopcounter, blink_interval_timer, main_interval_timer;

  TwoWire *i2c;
  USBSerial *usb;
  SensorConfig sensorConfig;
  SensorHub sensorHub;

  void switch_to_bootloader();
  void setup_usb();
  void hw_init();
  void init_modules();
  void handle_usb();
  void print_frame(SensorFrame* frame);
};

#ifdef __cplusplus
}
#endif

#endif 