#include "modules.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
static Adafruit_SSD1306 oled(128,64,&Wire,-1);
static bool ready=false;
void displayBegin(){ready=oled.begin(SSD1306_SWITCHCAPVCC,0x3C);if(!ready) Serial.println("OLED init failed");}
void displayStatus(const String &state,float g,const String &line){
  if(!ready)return; oled.clearDisplay();oled.setTextColor(SSD1306_WHITE);oled.setTextSize(1);oled.setCursor(0,0);
  oled.println("ACCIDENT DETECTOR");oled.println(state);oled.print("Accel: ");oled.print(g,2);oled.println(" g");oled.println(line);oled.display();
}
