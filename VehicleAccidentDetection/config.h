#pragma once
// ESP32 Dev Module (classic ESP32-WROOM-32)
constexpr int SDA_PIN=21, SCL_PIN=22, GPS_RX=16, GPS_TX=17;
constexpr int GSM_RX=26, GSM_TX=27, BUZZER=25, BUTTON=33;
constexpr bool SIMULATED_INPUT=false; // true: USB serial i/n/c test inputs
constexpr bool ENABLE_SMS=false; // change only after hardware checks and consent
constexpr char ALERT_PHONE[]=""; // consenting test number in +country format
constexpr unsigned SAMPLE_MS=20, GPS_MAX_AGE=10000;
