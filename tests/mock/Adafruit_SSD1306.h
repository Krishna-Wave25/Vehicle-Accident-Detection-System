#pragma once
#include "Arduino.h"
#include "Wire.h"
#define SSD1306_SWITCHCAPVCC 0
#define SSD1306_WHITE 1
extern std::string mock_screen;
struct Adafruit_SSD1306 {Adafruit_SSD1306(int,int,WireMock*,int){}bool begin(int,int){return true;}void clearDisplay(){mock_screen.clear();}void setTextColor(int){}void setTextSize(int){}void setCursor(int,int){}void println(const String&s){mock_screen+=s+"\n";}void print(const String&s){mock_screen+=s;}void print(float x,int n){mock_screen+=String(x,n);}void display(){}};
