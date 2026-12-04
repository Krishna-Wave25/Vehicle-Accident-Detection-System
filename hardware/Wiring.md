# Wiring – ESP32-WROOM-32 DevKit
Power off before wiring. Use short common-ground connections. Check exact breakout pin labels and input ratings.

| Module | Module pin | ESP32 / power |
|---|---|---|
| MPU6050 breakout | SDA / SCL | GPIO21 / GPIO22 |
| MPU6050 breakout | VCC / GND / AD0 | 3.3 V compatible breakout / GND / GND (0x68) |
| SSD1306 I2C 128x64 | SDA / SCL | GPIO21 / GPIO22 |
| SSD1306 | VCC / GND | 3.3 V compatible breakout / GND (0x3C) |
| NEO-6M breakout | TX / RX | GPIO16 / GPIO17 (RX optional) |
| NEO-6M breakout | VCC / GND | regulated supply matching breakout label / GND; UART 3.3 V |
| SIM800L | TXD / RXD | GPIO26 / GPIO27 via two direction-specific level shifters (2.8 V modem side, 3.3 V ESP side) |
| SIM800L | VBAT / GND | dedicated regulated 4.0 V, >=2 A transient capability / common GND |
| Active 3.3 V buzzer | + / - | 3.3 V / NPN collector; emitter GND, base GPIO25 through 1k resistor; 10k base-to-GND; diode across inductive buzzer (cathode +) |
| Cancel pushbutton | contacts | GPIO33 / GND (internal pull-up) |

Use I2C pull-ups to 3.3 V if boards lack them. Power ESP32 by USB. Use a separate regulated supply for GPS if required by breakout; verify UART signal levels. Place low-ESR bulk capacitor (e.g. 470uF) and 100nF near SIM800L power, with short thick leads; follow module design guidelines. Do not power SIM800L from ESP32 3.3 V pin. Attach antenna before powering, use PWRKEY as required by board. Confirm modem baud 9600 (AT test) and 2G service. Never connect to vehicle 12 V directly.

## Connection diagram (logical)
```mermaid
flowchart LR
  IMU[MPU6050 0x68] ---|I2C GPIO21/22| ESP[ESP32 WROOM]
  OLED[OLED 0x3C] ---|I2C GPIO21/22| ESP
  GPS[NEO-6M] ---|UART1 GPIO16/17| ESP
  ESP ---|UART2 GPIO26/27 via level shifters| GSM[SIM800L]
  PSU[4.0V 2A burst supply] --- GSM
  ESP -->|GPIO25 transistor driver| BUZ[Buzzer]
  BTN[Cancel button to GND] ---|GPIO33| ESP
```
All grounds common. See full circuit drawing in the downloadable project package.
