#ifndef _SENSOR_FRAME_H
#define _SENSOR_FRAME_H

struct Vec3int {
  int32_t x, y, z;
};

struct Vec3Sample{
    Vec3int sample;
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

#endif