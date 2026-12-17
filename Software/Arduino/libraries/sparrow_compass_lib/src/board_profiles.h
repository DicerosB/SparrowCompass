#ifndef _BOARD_PROFILES_H_
#define _BOARD_PROFILES_H_

#include "sensor_hub.h"
#include "drivers/lsm9ds1.h"
#include "drivers/teseo-liv3f.h"

/*
 * board_profiles.h
 *
 *  Created on: 2023-03-30
 *      Author: Manuel Petzoldt
 *  This file contains the board profiles for the Sparrow Compass library. It defines the available board profiles and their corresponding configurations.
 */

 /*
 * Hardware version Sparrow V1
 *  Accelerometer:  LSM9DS1
 *  Gyroscope:      LSM9DS1
 *  Magnetometer:   LSM9DS1
 *  GNSS:           TESEO_LIV3F
 *  Motor:          STSPIN220
 *  Rotary Sensor:  EE-SX1320
 */
#define SPARROW_BOARD_PROFILE_SPARROW_V1 1

#ifndef SPARROW_BOARD_PROFILE
#define SPARROW_BOARD_PROFILE SPARROW_BOARD_PROFILE_SPARROW_V1
#endif

#if SPARROW_BOARD_PROFILE == SPARROW_BOARD_PROFILE_SPARROW_V1

// hardware pinout
#define DEBUG_LED_Pin PC13
#define GPS_nReset_Pin PA0
#define GPS_INT_Pin PA1
#define MAG_DRDY_Pin PA2
#define MAG_INT1_Pin PA3
#define GYR_DRDY_Pin PA4
#define MOT_nEnable_Pin PB11
#define MOT_STEP_Pin PB12
#define MOT_DIR_Pin PB13
#define MOT_SENS_B_Pin PB14
#define MOT_SENS_A_Pin PB15
#define MOT_SENS_B_EXTI_IRQn EXTI15_10_IRQn
#define MOT_SENS_A_EXTI_IRQn EXTI15_10_IRQn

struct BoardConfig {
  explicit BoardConfig(TwoWire* i2c)
      : imuModule(new LSM9DS1(i2c)),
        magnetometerModule(imuModule),
        gnssModule(new TESEO_LIV3F(i2c)) {}

  SensorModule* imuModule;
  SensorModule* magnetometerModule;
  SensorModule* gnssModule;
};
#endif


#endif // _BOARD_PROFILES_H_