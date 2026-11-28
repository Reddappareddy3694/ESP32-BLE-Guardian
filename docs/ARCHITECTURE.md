# Architecture

## Data flow

~~~text
Nearby BLE advertisers
        |
        | BLE advertisements (receive only)
        v
ESP32 built-in BLE radio
        |
        v
Arduino-ESP32 BLE scan callback
        |
        | JSON line: uptime, RSSI, optional name, service-UUID flag
        v
USB serial
        |
        v
tools/serial_monitor.py
        |
        +----> terminal output
        |
        +----> optional local JSONL file
~~~

## Firmware responsibilities

- Initialize the ESP32 BLE stack.
- Configure passive scanning.
- Emit one compact JSON object for each observed advertisement.
- Avoid collecting Bluetooth addresses and raw advertisement payloads.

## Python utility responsibilities

- Read newline-delimited serial records.
- Parse valid JSON records.
- Add the local UTC receive timestamp.
- Print records and optionally append them to a JSONL file.

## Design constraints

The firmware does not pair with devices, initiate connections, send scan requests, transmit interference, or attempt to alter another device's behavior. RSSI is retained as a relative signal-strength measurement only; it is not converted into a distance estimate.
