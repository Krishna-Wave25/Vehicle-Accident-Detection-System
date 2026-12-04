#include "modules.h"
#include <Preferences.h>
static Preferences prefs; static bool ready=false;
void logBegin(){ready=prefs.begin("accident",false);}
void logEvent(const String &event){
  String entry=String(millis())+" ms since boot | "+event;Serial.println(entry);
  if(!ready){Serial.println("NVS unavailable");return;}
  uint32_t n=prefs.getUInt("count",0); char key[12];snprintf(key,sizeof(key),"e%lu",(unsigned long)(n%10));
  if(!prefs.putString(key,entry) || !prefs.putUInt("count",n+1)) Serial.println("NVS write failed");
}
void showLog(){if(!ready)return;uint32_t n=prefs.getUInt("count",0);for(uint32_t i=(n>10?n-10:0);i<n;i++){char key[12];snprintf(key,sizeof(key),"e%lu",(unsigned long)(i%10));Serial.println(prefs.getString(key,"missing"));}}
