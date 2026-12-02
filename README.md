# ESP32 Multi-Sensor Forest Fire Early Warning Hardware

Standalone embedded fire early warning node built on the **ESP32** microcontroller. The hardware fuses **infrared flame detection**, **ambient thermal sensing (`DHT11`)**, and **combustible gas/smoke detection (`MQ-135`)** into a deterministic 3-stage alarm state machine with local **SSD1306 OLED** diagnostics and audible/visual interlocks.

## Engineering Motivation

Single-sensor fire detectors suffer from high false-alarm rates in outdoor and industrial perimeter environments (direct sunlight triggers IR photodiodes; ambient heat waves trigger simple thermistors). Multi-sensor fusion correlates optical flame presence, smoke/gas concentration rise, and thermal escalation to separate benign environmental spikes from true ignition events.

## Hardware Architecture & Build

![Circuit schematic](assets/schematic.jpeg)

![Final hardware build](assets/hardware_final.jpeg)

## 3-Stage Alarm & Interlock Logic

| Threat Level | Sensor Fusion Condition | Hardware Response |
| :--- | :--- | :--- |
| **Level 0: Normal** | All 3 channels within nominal baseline | Green status indicator; periodic OLED telemetry refresh |
| **Level 1: Advisory / Pre-Alarm** | Elevated `MQ-135` smoke/gas or thermal threshold exceeded | Amber warning state on `SSD1306` OLED; intermittent alert pulse |
| **Level 2: Critical Fire Alarm** | Correlated IR flame detection + gas/thermal confirmation | Continuous high-priority buzzer & red strobe interlock; latched fault display |

## Component Specification

- **MCU:** Espressif ESP32 (Dual-Core Xtensa LX6, 3.3 V logic)
- **Optical Flame Channel:** Infrared Flame Sensor module (`760 nm to 1100 nm` spectral band)
- **Gas & Smoke Channel:** `MQ-135` semiconductor air-quality/smoke sensor (analog ADC input)
- **Thermal Channel:** `DHT11` digital temperature and relative humidity sensor
- **Local HMI:** `0.96"` I2C `SSD1306` OLED display (`128x64`) + active buzzer + status LEDs

## Repository Layout

```text
esp32-forest-fire-early-warning/
├── firmware/
│   └── EWS_Kebakaran_Hutan.ino    # ESP32 sensor-fusion acquisition and 3-stage interlock firmware
├── assets/
│   ├── schematic.jpeg             # Wiring and pinout schematic
│   └── hardware_final.jpeg        # Assembled prototype enclosure
├── docs/                          # Technical documentation
├── .gitignore
├── LICENSE
└── README.md
```

## Flashing & Verification

1. Open `firmware/EWS_Kebakaran_Hutan.ino` in Arduino IDE or PlatformIO with the ESP32 board package installed.
2. Install required libraries: `Adafruit_SSD1306`, `Adafruit_GFX`, and `DHT sensor library`.
3. Allow the `MQ-135` heater element to warm up for 60 seconds before baselining smoke thresholds.
4. Verify each stage transitions cleanly on the OLED display and serial console (`115200 baud`).

## Author & Portfolio

- **Author:** Oktafian Bayu Prakosa, S.T. (Electrical & Industrial Automation Engineer)
- **Interactive Portfolio:** https://bit.ly/oktafianbp-portfolio
- **LinkedIn:** https://www.linkedin.com/in/oktafianbp/
- **GitHub:** https://github.com/oktafianbp
