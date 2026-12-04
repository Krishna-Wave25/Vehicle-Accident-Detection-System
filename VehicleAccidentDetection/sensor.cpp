#include "modules.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
static Adafruit_MPU6050 mpu;
bool sensorBegin(){
  if(!mpu.begin(0x68)) return false;
  mpu.setAccelerometerRange(MPU6050_RANGE_16_G);
  mpu.setFilterBandwidth(MPU6050_BAND_44_HZ);
  return true;
}
float sensorG(){
  sensors_event_t a,g,t;
  if(!mpu.getEvent(&a,&g,&t)) return NAN;
  return sqrtf(a.acceleration.x*a.acceleration.x + a.acceleration.y*a.acceleration.y + a.acceleration.z*a.acceleration.z)/9.80665f;
}
