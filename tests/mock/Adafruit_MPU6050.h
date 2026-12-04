#pragma once
#include "Adafruit_Sensor.h"
#define MPU6050_RANGE_16_G 0
#define MPU6050_BAND_44_HZ 0
extern float mock_g; extern bool mock_sensor_ok;
struct Adafruit_MPU6050 {bool begin(int){return mock_sensor_ok;} void setAccelerometerRange(int){} void setFilterBandwidth(int){} bool getEvent(sensors_event_t*a,sensors_event_t*,sensors_event_t*){a->acceleration={mock_g*9.80665f,0,0};return mock_sensor_ok;}};
