#pragma once
#include "Arduino.h"
extern std::map<std::string,String> mock_records;extern std::map<std::string,uint32_t> mock_counts;
struct Preferences {bool begin(const char*,bool){return true;}uint32_t getUInt(const char*k,uint32_t d){return mock_counts.count(k)?mock_counts[k]:d;}size_t putUInt(const char*k,uint32_t n){mock_counts[k]=n;return 4;}size_t putString(const char*k,const String&s){mock_records[k]=s;return s.size();}String getString(const char*k,const char*d){return mock_records.count(k)?mock_records[k]:String(d);}};
