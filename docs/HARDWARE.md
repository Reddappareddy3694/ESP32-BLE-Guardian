# Hardware notes

## What is visible in the supplied photographs

The supplied 12-page photo document shows:

- An ESP32-style development board mounted on a larger green PCB.
- Two separate antenna-connected RF modules.
- Two external antennas.
- A USB adapter in the final photograph.

The exact part numbers and RF module protocols cannot be confirmed from the photographs alone. The firmware in this repository uses only the BLE radio built into a compatible ESP32 development board.

## Required for this firmware

- A compatible ESP32 board with BLE support.
- A USB data cable.
- A computer with PlatformIO.

## Not currently supported

The two external RF modules, their antennas, and the custom PCB are not addressed by this firmware. Do not connect unknown modules to GPIO pins or power rails until their exact model, voltage, pinout, and electrical limits are identified from their datasheets.

## Before powering the board

1. Read the silkscreen and identify the ESP32 module and development-board revision.
2. Confirm the USB cable supports data.
3. Check that no external module can back-feed a supply rail.
4. Disconnect unidentified RF modules for the first firmware test.
5. Use a current-limited USB source where practical.

## Hardware photo archive

The two original repository photographs are kept in assets/ as reference images. They are not proof that every pictured module is compatible with this BLE-only firmware.
