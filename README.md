# Vehicle Accident Detection System | ESP32

Bleep Education LLP – Embedded Systems internship, December 2026. Educational prototype, not a certified vehicle safety device.

## Build
Use a classic ESP32-WROOM-32 DevKit, Arduino IDE, ESP32 Dev Module. Install Adafruit MPU6050, Adafruit Unified Sensor, Adafruit BusIO, Adafruit GFX Library, Adafruit SSD1306 and TinyGPSPlus. Follow hardware/Wiring.md. GPS and GSM use separate UARTs. SIM800L needs a dedicated regulated 4.0 V supply capable of 2 A bursts and suitable UART level translation. Do not connect to vehicle power directly.

## Operation
Two consecutive samples at or above 3g trigger a 10-second cancellation period. An uncancelled event generates a GPS link if fresh, an optional SMS and persistent event logs. SMS is disabled by default; enable only for a consenting test recipient. Serial monitor 115200 baud; simulated input mode supports i (impact), n (normal), c (cancel/rearm), l (logs). Never test by crashing a vehicle.

## Validation
Run `python3 tests/run_validation.py` with g++. Previous local host validation passed 22 checks using simulated peripherals; real GPS, SMS, power and physical hardware remain unverified. The GitHub workflow is intended to compile for ESP32 and repeat host tests. Modem acceptance is not handset delivery. Threshold is heuristic.

## Documentation
See hardware/Wiring.md and tests/extended_validation_results.txt. Keep phone numbers and personal information out of the repository. Private repository for internship evaluation.
