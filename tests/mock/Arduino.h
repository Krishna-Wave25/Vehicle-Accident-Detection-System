#pragma once
#include <stdint.h>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <string>
#include <sstream>
#include <iomanip>
#include <deque>
#include <map>
using std::isfinite;
#define LOW 0
#define HIGH 1
#define OUTPUT 1
#define INPUT_PULLUP 2
#define SERIAL_8N1 0
class String: public std::string { public: using std::string::string; String():std::string(){} String(const std::string&s):std::string(s){} String(unsigned long n):std::string(std::to_string(n)){} String(unsigned n):std::string(std::to_string(n)){} String(int n):std::string(std::to_string(n)){} String(float n,int d):String((double)n,d){} String(double n,int d){std::ostringstream o;o<<std::fixed<<std::setprecision(d)<<n;assign(o.str());} bool startsWith(const char*s)const{return rfind(s,0)==0;} };
extern uint32_t clock_ms; extern int pins[64]; extern int modem_mode; extern int sms_count; extern std::string sms_text;
inline uint32_t millis(){return clock_ms;} inline void delay(unsigned n){clock_ms+=n;} inline void pinMode(int,int){} inline void digitalWrite(int p,int v){pins[p]=v;} inline int digitalRead(int p){return pins[p];}
class Port { public: int id; std::deque<char> rx; std::string out, cmd, body; bool sending=false; Port(int i):id(i){} void begin(int,int=0,int=0,int=0){} int available(){return rx.size();} int read(){char c=rx.front();rx.pop_front();return c;} void inject(std::string s){for(char c:s)rx.push_back(c);} void print(const String&s){out+=s;if(id==2){if(sending)body+=s;else cmd+=s;}} void println(const String&s){print(s);out+='\n';if(id==2&&!sending){if(cmd.rfind("AT+CMGS=",0)==0){if(modem_mode==1)inject("ERROR\r\n");else {sending=true;body.clear();inject("> ");}}else inject("OK\r\n");cmd.clear();}} void write(int c){if(id==2&&c==26&&sending){sms_count++;sms_text=body;sending=false;if(modem_mode==2)inject("ERROR\r\n");else if(modem_mode!=3)inject("+CMGS: 7\r\nOK\r\n");}if(c==27)sending=false;} template<typename... T> void printf(const char* f,T...args){char b[512];std::snprintf(b,sizeof(b),f,args...);out+=b;} };
extern Port Serial,Serial1,Serial2;
