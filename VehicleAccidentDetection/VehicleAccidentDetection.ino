#include <Wire.h>
#include "modules.h"
Detector detector;
bool imuOK=false, rawButton=false, stableButton=false;
uint32_t changedAt=0,lastSample=0,lastDisplay=0,lastRetry=0;
float g=1.0f,simG=1.0f; String outcome="Ready";
bool buttonEdge(uint32_t now){
  bool raw=digitalRead(BUTTON)==LOW;
  if(raw!=rawButton){rawButton=raw;changedAt=now;}
  if(raw!=stableButton && uint32_t(now-changedAt)>=50){stableButton=raw;return stableButton;}
  return false;
}
void setup(){
  Serial.begin(115200);pinMode(BUZZER,OUTPUT);digitalWrite(BUZZER,LOW);pinMode(BUTTON,INPUT_PULLUP);
  Wire.begin(SDA_PIN,SCL_PIN);Wire.setClock(400000);gpsBegin();gsmBegin();displayBegin();logBegin();
  imuOK=SIMULATED_INPUT || sensorBegin();Serial.println("ESP32 accident prototype | l=logs");
  if(SIMULATED_INPUT)Serial.println("SIMULATION: i=impact, n=normal, c=cancel/rearm");
}
void loop(){
  pumpGPS();uint32_t now=millis();bool press=buttonEdge(now);
  while(Serial.available()){char c=Serial.read();if(c=='l')showLog();if(SIMULATED_INPUT){if(c=='i')simG=4.2;if(c=='n')simG=1;if(c=='c')press=true;}}
  auto before=detector.state;detector.tick(now,press);
  if(before!=detector.state && detector.state==Detector::MONITOR){logEvent(before==Detector::COUNTDOWN?"CANCELLED":"REARMED");outcome="Ready";lastSample=now;if(SIMULATED_INPUT)simG=1;}
  if(!imuOK && uint32_t(now-lastRetry)>=2000){lastRetry=now;imuOK=SIMULATED_INPUT||sensorBegin();}
  if(imuOK && uint32_t(now-lastSample)>=SAMPLE_MS){
    lastSample=now;g=SIMULATED_INPUT?simG:sensorG();
    if(!isfinite(g)){imuOK=false;detector.hits=0;}
    else {auto prior=detector.state;detector.sample(g,now);if(prior==Detector::MONITOR && detector.state==Detector::COUNTDOWN)logEvent(String("CANDIDATE peak=")+String(detector.peak,2)+"g");}
  }
  bool alarm=detector.state==Detector::COUNTDOWN || detector.state==Detector::ALERT;
  digitalWrite(BUZZER,alarm?HIGH:LOW);
  if(detector.state==Detector::ALERT){
    String msg=String("TEST prototype: possible accident. Peak ")+String(detector.peak,1)+"g. "+locationText();
    displayStatus("SENDING",g,"Please wait");logEvent(msg);
    if(!ENABLE_SMS)outcome="DRY RUN - no SMS";
    else outcome=sendSMS(msg)?"MODEM ACCEPTED":"SMS NOT CONFIRMED";
    logEvent(outcome);detector.finish();digitalWrite(BUZZER,LOW);
  }
  if(uint32_t(now-lastDisplay)>=250){lastDisplay=now;String state="MONITOR",line=locationText().startsWith("https")?"GPS fix valid":"GPS unavailable";
    if(!imuOK)state="SENSOR FAULT";
    if(detector.state==Detector::COUNTDOWN){state="POSSIBLE IMPACT";uint32_t elapsed=now-detector.started;line=String("Cancel: ")+String(elapsed>=10000?0:(10000-elapsed+999)/1000)+" s";}
    if(detector.state==Detector::LATCHED){state="LATCHED";line=outcome;}
    displayStatus(state,g,line);Serial.printf("g=%.2f | %s | %s\n",g,state.c_str(),line.c_str());
  }
  delay(1);
}
