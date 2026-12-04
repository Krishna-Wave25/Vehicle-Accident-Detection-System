#include "modules.h"
void gsmBegin(){ Serial2.begin(9600,SERIAL_8N1,GSM_RX,GSM_TX); }
static void drain(){ while(Serial2.available()) Serial2.read(); }
static bool waitToken(const char *token,uint32_t timeout){
  char buf[160]={0}; size_t n=0; uint32_t start=millis();
  while(uint32_t(millis()-start)<timeout){
    pumpGPS();
    while(Serial2.available()){
      char c=Serial2.read(); if(n==sizeof(buf)-1){memmove(buf,buf+1,--n);}
      buf[n++]=c; buf[n]=0;
      if(strstr(buf,"ERROR")) return false;
      if(strstr(buf,token)) return true;
    } delay(1);
  } return false;
}
static bool command(const char *cmd,const char *expected,uint32_t ms){drain(); Serial2.println(cmd); return waitToken(expected,ms);}
bool sendSMS(const String &msg){
  if(!ENABLE_SMS || !strlen(ALERT_PHONE)) return false;
  if(!command("AT","OK",2000)||!command("ATE0","OK",2000)||!command("AT+CMGF=1","OK",2000)) return false;
  drain(); Serial2.print("AT+CMGS=\""); Serial2.print(ALERT_PHONE); Serial2.println("\"");
  if(!waitToken(">",5000)){Serial2.write(27);return false;}
  Serial2.print(msg); Serial2.write(26);
  if(!waitToken("+CMGS:",60000)) return false;
  return waitToken("OK",3000); // modem acceptance, not handset delivery
}
