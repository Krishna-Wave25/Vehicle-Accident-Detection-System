#pragma once
#include <Arduino.h>
#include "Detector.h"
#include "config.h"
bool sensorBegin(); float sensorG();
void gpsBegin(); void pumpGPS(); String locationText();
void gsmBegin(); bool sendSMS(const String &msg);
void displayBegin(); void displayStatus(const String &state, float g, const String &line);
void logBegin(); void logEvent(const String &event); void showLog();
