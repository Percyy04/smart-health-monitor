<a id="readme-top"></a>

<div align="center">
  <h1>Smart Health Monitor — IoT Prototype</h1>
  <p>
    PlatformIO embedded prototype on <strong>NodeMCU (ESP-12E)</strong> monitoring heart rate, SpO2, and body temperature with local LCD/RTC display, buzzer alerts, and real-time <strong>Blynk IoT</strong> telemetry.
    <br />
    <a href="#getting-started"><strong>Setup Guide &raquo;</strong></a>
    <br />
    <br />
    <a href="#hardware-wiring--thresholds">Wiring &amp; Thresholds</a>
    &middot;
    <a href="#blynk-iot-configuration">Blynk Setup</a>
    &middot;
    <a href="https://github.com/Percyy04/smart-health-monitor/issues">Report Bug</a>
  </p>

  <p>
    <a href="https://platformio.org/"><img src="https://img.shields.io/badge/PlatformIO-FF7F00?style=for-the-badge&logo=platformio&logoColor=white" alt="PlatformIO" /></a>
    <a href="https://isocpp.org/"><img src="https://img.shields.io/badge/C%2B%2B-Arduino-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C++" /></a>
    <a href="https://www.espressif.com/"><img src="https://img.shields.io/badge/NodeMCU-ESP8266-E7352C?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP8266" /></a>
    <a href="https://blynk.io/"><img src="https://img.shields.io/badge/Blynk_IoT-23C48E?style=for-the-badge&logo=blynk&logoColor=white" alt="Blynk IoT" /></a>
  </p>
</div>

---

<details>
  <summary><strong>Table of Contents</strong></summary>
  <ol>
    <li><a href="#overview">Overview</a></li>
    <li><a href="#project-structure">Project Structure</a></li>
    <li><a href="#hardware-wiring--thresholds">Hardware, Wiring &amp; Thresholds</a></li>
    <li><a href="#blynk-iot-configuration">Blynk IoT Configuration</a></li>
    <li><a href="#getting-started">Getting Started</a></li>
    <li><a href="#dependencies">Dependencies</a></li>
    <li><a href="#contact">Contact</a></li>
  </ol>
</details>

## Overview

**`smart-health-monitor`** is a C++ / PlatformIO firmware prototype targeting **NodeMCU 1.0 (ESP-12E Module)**. It reads vital-sign sensors on a timed schedule (`BlynkTimer`), updates a 16x2 I2C LCD with RTC timestamps, triggers a piezo buzzer on abnormal readings, and streams metrics plus alert events to **Blynk IoT**.

### Task Intervals (`include/config.h`)

| Task | Interval | Description |
| :--- | :---: | :--- |
| `SENSOR_INTERVAL` | `2000 ms` | Read MAX30102 + LM35 and evaluate thresholds |
| `BLYNK_INTERVAL` | `5000 ms` | Push `V0`–`V3` virtual pin values to Blynk |
| `LCD_INTERVAL` | `1000 ms` | Refresh 16x2 I2C LCD display |
| `BUZZER_DURATION` | `3000 ms` | Auto-silence buzzer after trigger |

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Project Structure

```text
smart-health-monitor/
├── platformio.ini        # Board (nodemcuv2), upload/monitor speed (115200) & lib_deps
├── include/
│   ├── config.h          # WiFi, Blynk template/token, pins, I2C addr, thresholds & timings
│   ├── sensors.h         # MAX30102 & LM35 interfaces
│   ├── alert.h           # Threshold checking & buzzer/Blynk alerts
│   └── display.h         # LCD & RTC interfaces
└── src/
    ├── main.cpp          # setup(), loop() & BlynkTimer tasks
    ├── sensors.cpp       # Heart rate, SpO2 estimation & LM35 ADC conversion
    ├── alert.cpp         # Buzzer control & alert notification logic
    └── display.cpp       # 16x2 LCD + RTC rendering
```

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Hardware, Wiring &amp; Thresholds

### Pins &amp; I2C Bus

| Component | Interface / Pin | Address / Note |
| :--- | :--- | :--- |
| **MAX30102** (HR / SpO2) | Shared I2C (`SDA`/`SCL`) | `0x57` (`FINGER_IR_THRESHOLD = 50000`, `HR_RATE_SIZE = 4`) |
| **DS1307 RTC** | Shared I2C (`SDA`/`SCL`) | `0x68` |
| **LCD 16x2** (PCF8574) | Shared I2C (`SDA`/`SCL`) | `0x27` |
| **LM35** (Temperature) | Analog `A0` | Use a **3.3V &rarr; 1V voltage divider** (NodeMCU ADC max is **1V**) |
| **Piezo Buzzer** | Digital `D8` | Active alert output (`BUZZER_DURATION = 3000 ms`) |

### Default Alert Thresholds (`include/config.h`)

| Metric | Low Trigger | High Trigger |
| :--- | :---: | :---: |
| Heart Rate | `< 50 bpm` | `> 120 bpm` |
| SpO2 | `< 95%` | — |
| Body Temperature | `< 35.0°C` | `> 37.5°C` |

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Blynk IoT Configuration

1. Install **Blynk IoT** (not Blynk Legacy).
2. Create a new Template named **`Smart Health Monitor`**.
3. Add these **Datastreams**:

| Virtual Pin | Name | Type | Unit |
| :---: | :--- | :---: | :---: |
| `V0` | Heart Rate | Float | `bpm` |
| `V1` | SpO2 | Float | `%` |
| `V2` | Temperature | Float | `°C` |
| `V3` | Status | String | — |

4. Create an **Event** named `health_alert` and enable Notifications.

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Getting Started

1. Install **VS Code** and the **PlatformIO IDE** extension.
2. Clone and open the project folder in PlatformIO:
   ```bash
   git clone https://github.com/Percyy04/smart-health-monitor.git
   ```
3. Fill in your credentials in [`include/config.h`](./include/config.h) (do **not** commit real WiFi passwords or Blynk tokens):
   ```cpp
   #define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
   #define BLYNK_TEMPLATE_NAME "Smart Health Monitor"
   #define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"

   #define WIFI_SSID           "YOUR_WIFI_SSID"
   #define WIFI_PASS           "YOUR_WIFI_PASSWORD"
   ```
4. Build, upload via USB to NodeMCU (`115200` baud), and open the Serial Monitor (`115200` baud):
   - PlatformIO **Build** (`✓`) &rarr; **Upload** (`→`) &rarr; **Serial Monitor**

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Dependencies

Configured in [`platformio.ini`](./platformio.ini) (`platform = espressif8266`, `board = nodemcuv2`, `framework = arduino`):

- `blynkkk/Blynk @ ^1.3.2`
- `sparkfun/SparkFun MAX3010x Pulse and Proximity Sensor Library @ ^1.1.2`
- `marcoschwartz/LiquidCrystal_I2C @ ^1.1.4`
- `adafruit/RTClib @ ^2.1.4`

<p align="right">(<a href="#readme-top">back to top</a>)</p>

## Contact

**Truong Phat (Percy)**
- Portfolio: [dangtruongphat.cv](https://dangtruongphat.cv/)
- GitHub: [@Percyy04](https://github.com/Percyy04)
- Email: [dangtruongphat.work@gmail.com](mailto:dangtruongphat.work@gmail.com)

<p align="right">(<a href="#readme-top">back to top</a>)</p>

---

<div align="center">
  <sub>Layout inspired by <a href="https://github.com/othneildrew/Best-README-Template">Best-README-Template</a>.</sub>
</div>
