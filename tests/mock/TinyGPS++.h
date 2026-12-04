#pragma once
#include "Arduino.h"
// Test double: F injects a synthetic fix. It does not implement NMEA parsing.
struct TinyGPSPlus {struct Location {bool valid=false; uint32_t time=0;bool isValid(){return valid;}uint32_t age(){return millis()-time;}double lat(){return 17.385;}double lng(){return 78.4867;}} location; void encode(char c){if(c=='F'){location.valid=true;location.time=millis();}}};
