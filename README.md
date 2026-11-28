# ESP32 BLE Guardian

![Status](https://img.shields.io/badge/status-prototype-blue)
![Platform](https://img.shields.io/badge/platform-ESP32-green)
![Protocol](https://img.shields.io/badge/radio-Bluetooth%20Low%20Energy-5b7fff)
![License](https://img.shields.io/badge/license-MIT-lightgrey)

**A privacy-conscious, passive Bluetooth Low Energy (BLE) discovery and signal-monitoring project for ESP32.**

ESP32 BLE Guardian turns a compatible ESP32 development board into a small wireless-observation tool. It passively listens for BLE advertisements and reports signal strength (RSSI), optional local name, and whether a service UUID is present over USB serial. A companion Python utility can display and save those observations locally.

> **Safety boundary:** This project is for passive observation and defensive learning. It does not transmit interference, jam radio channels, disconnect devices, spoof devices, or interfere with Bluetooth communications. Use it only where you have permission to observe radio activity.

## Features

- Passive BLE advertisement scanning using the ESP32's built-in Bluetooth LE radio.
- RSSI reporting in dBm for basic signal-strength comparisons.
- Minimal serial JSON output for easy integration.
- Optional local JSONL logging with the Python utility.
- Privacy-conscious output: no Bluetooth address or raw advertisement payload is collected.
- Hardware notes, setup instructions, and a clear safety scope.

## Hardware

- ESP32 development board with Bluetooth Low Energy support (exact module revision must be verified).
- USB data cable.
- Computer running PlatformIO.
- Optional external antenna only if supported by the exact ESP32 board design.

The supplied hardware photographs are retained under assets/. The additional RF modules visible in the photographs have not been identified with certainty and are **not required or used** by this firmware.

![Hardware overview](assets/hardware-front.jpg)
![Hardware detail](assets/hardware-detail.jpg)

See docs/HARDWARE.md before connecting or powering any external RF module.

## Repository layout

~~~text
.
├── assets/
│   ├── hardware-front.jpg
│   └── hardware-detail.jpg
├── docs/
│   ├── ARCHITECTURE.md
│   ├── HARDWARE.md
│   └── SAFETY.md
├── firmware/
│   └── src/
│       └── main.cpp
├── tools/
│   └── serial_monitor.py
├── .gitignore
├── CONTRIBUTING.md
├── LICENSE
├── platformio.ini
├── README.md
├── requirements.txt
└── SECURITY.md
~~~

## Quick start

### 1. Build and flash the ESP32 firmware

Install PlatformIO Core or the PlatformIO IDE extension, connect your ESP32, then run:

~~~bash
pio run
pio run --target upload
pio device monitor --baud 115200
~~~

The default PlatformIO environment is esp32dev. If your board is different, select the correct board identifier in platformio.ini.

### 2. Run the optional Python serial monitor

Python 3.9+ is recommended.

~~~bash
python -m venv .venv
# Windows:
.venv\Scripts\activate
# Linux/macOS:
source .venv/bin/activate

pip install -r requirements.txt
python tools/serial_monitor.py --port COM5
~~~

Replace COM5 with your serial port (for example, /dev/ttyUSB0 on Linux). To save observations locally:

~~~bash
python tools/serial_monitor.py --port COM5 --output observations.jsonl
~~~

Close PlatformIO's serial monitor before opening the Python monitor; only one program can normally own a serial port at a time.

## Example output

~~~json
{"event":"ble_advertisement","uptime_ms":12540,"rssi_dbm":-67,"name":"Example Sensor","has_service_uuid":true}
~~~

A missing name is represented as an empty string. RSSI is an approximate signal-strength indicator, **not a reliable distance measurement**. Device names are broadcast data and may be absent or change.

## How it works

1. The ESP32 starts a passive BLE scan.
2. The BLE stack reports received advertisements to a callback.
3. The firmware emits a small JSON record over USB serial.
4. The Python utility displays the record and optionally appends it to a local JSONL file.

See docs/ARCHITECTURE.md for the data flow and docs/SAFETY.md for project limits.

## Similar open-source work and references

These projects informed the feature selection and development approach. This repository is an independent implementation; it does not copy their source code.

- [Espressif Arduino ESP32 BLE documentation](https://github.com/espressif/arduino-esp32/tree/master/libraries/BLE)
- [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino)
- [gromeck/BLE-Scanner](https://github.com/gromeck/BLE-Scanner)
- [ESP32-BLECollector](https://github.com/tobozo/ESP32-BLECollector)

## Limitations

- The firmware observes BLE advertisements only; it does not connect or pair with devices.
- It does not identify people or reliably identify a physical device over time.
- RSSI varies with antenna orientation, walls, interference, and device transmit power.
- The external modules in the photographs are not identified and are not controlled by this project.
- Compatibility must be confirmed against the exact ESP32 board and Arduino-ESP32 core version.

## Contributing

Issues and pull requests are welcome for safe, passive monitoring, documentation, accessibility, and compatibility improvements. Read CONTRIBUTING.md first.

## License

MIT. See LICENSE.
