#include "modules.h"
#include <TinyGPS++.h>
static TinyGPSPlus gps;
void gpsBegin(){ Serial1.begin(9600,SERIAL_8N1,GPS_RX,GPS_TX); }
void pumpGPS(){ while(Serial1.available()) gps.encode(Serial1.read()); }
String locationText(){
  if(!gps.location.isValid() || gps.location.age()>GPS_MAX_AGE) return "GPS unavailable";
  return String("https://maps.google.com/?q=")+String(gps.location.lat(),6)+","+String(gps.location.lng(),6);
}
