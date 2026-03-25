# ESP32-JC2432W328C

ESP-IDF project for the JC2432W328C board (ESP32 + 2.8" ST7789 TFT + CST820 Capacitive Touch).

# Overview
<img src="docs/IMG_3213.JPG" width="600">

## Hardware

- **MCU:** ESP32
- **Display:** 2.8" 240x320 ST7789 (SPI/HSPI)
- **Touch:** CST820 Capacitive Touch (I2C)

## Pin Configuration

### Display (SPI - HSPI)

| Signal | GPIO |
|--------|------|
| SCK    | 14   |
| MOSI   | 13   |
| MISO   | 12   |
| DC     | 2    |
| CS     | 15   |
| BL     | 27   |

### Capacitive Touch (I2C)

| Signal | GPIO |
|--------|------|
| SDA    | 33   |
| SCL    | 32   |
| RST    | 25   |

### Other

| Signal         | GPIO |
|----------------|------|
| RGB LED 1      | 17   |
| RGB LED 2      | 4    |
| RGB LED 3      | 16   |
| Speaker        | 26   |
| Photoresistor  | 34   |

## Project Structure

```
main/
├── CMakeLists.txt
├── idf_component.yml
├── main.cpp
├── display/
│   ├── LGFX.h
│   └── LGFX.cpp
└── touch/
    ├── CST820.h
    └── CST820.cpp
```

## Dependencies

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) v1.2.19

## Build

```bash
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor
```
