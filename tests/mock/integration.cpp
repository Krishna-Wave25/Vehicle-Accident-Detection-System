#include "Arduino.h"
#include "Wire.h"
#include "modules.h"
#include <cassert>
#include <iostream>
uint32_t clock_ms=0;int pins[64]={};int modem_mode=0,sms_count=0;std::string sms_text,mock_screen;
float mock_g=1;bool mock_sensor_ok=true;Port Serial(0),Serial1(1),Serial2(2);WireMock Wire;
std::map<std::string,String> mock_records;std::map<std::string,uint32_t> mock_counts;
extern Detector detector;extern bool imuOK;void setup();void loop();
void run(unsigned ms){uint32_t s=millis();while(millis()-s<ms)loop();}
void impact(){mock_g=4.2;run(65);assert(detector.state==Detector::COUNTDOWN);mock_g=1;}
void button(){pins[BUTTON]=LOW;run(70);pins[BUTTON]=HIGH;run(70);}
void pass(const char*s){std::cout<<"PASS "<<s<<"\n";}
int main(){pins[BUTTON]=HIGH;setup();run(300);assert(imuOK&&detector.state==Detector::MONITOR&&mock_screen.find("MONITOR")!=std::string::npos);pass("firmware setup / sensor / OLED monitor");
impact();assert(pins[BUZZER]==HIGH);pass("impact drives buzzer and countdown");button();assert(detector.state==Detector::MONITOR&&pins[BUZZER]==LOW&&sms_count==0);pass("debounced cancellation prevents SMS");
impact();run(9500);Serial1.inject("F");run(600);assert(detector.state==Detector::LATCHED&&sms_count==1&&sms_text.find("17.385000,78.486700")!=std::string::npos);pass("fresh synthetic GPS fix included in mock SMS");assert(Serial.out.find("MODEM ACCEPTED")!=std::string::npos&&pins[BUZZER]==LOW);pass("mock modem acceptance / buzzer off");run(1000);assert(sms_count==1);pass("latched state prevents repeated SMS");button();assert(detector.state==Detector::MONITOR);pass("button re-arms firmware");
impact();run(10100);assert(sms_count==2&&sms_text.find("GPS unavailable")!=std::string::npos);pass("stale GPS fallback");button();modem_mode=1;impact();run(10100);assert(sms_count==2&&Serial.out.find("SMS NOT CONFIRMED")!=std::string::npos);pass("mock modem prompt error handled");button();modem_mode=2;impact();run(10100);assert(sms_count==3&&detector.state==Detector::LATCHED);pass("mock modem submission error handled");button();modem_mode=3;impact();run(10100);assert(sms_count==4&&detector.state==Detector::LATCHED);pass("mock modem timeout bounded / latch");assert(mock_counts["count"]>10&&mock_records.size()==10);Serial.inject("l");run(5);pass("event log ten-slot ring / read path");button();mock_sensor_ok=false;run(40);assert(!imuOK);run(300);assert(mock_screen.find("SENSOR FAULT")!=std::string::npos);mock_sensor_ok=true;run(2200);assert(imuOK);pass("sensor fault and recovery");}
