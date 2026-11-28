# Safety, privacy, and lawful use

BLE Guardian is a passive learning and diagnostics project.

## Allowed project scope

- Receive publicly broadcast BLE advertisements.
- Observe signal-strength changes in a controlled environment.
- Learn how BLE advertising and RSSI work.
- Log minimal observations from devices you own or are authorized to test.

## Explicit exclusions

This project does not implement or document:

- Bluetooth or Wi-Fi jamming or interference.
- Deauthentication, forced disconnection, or denial of service.
- Spoofing, impersonation, or unauthorized pairing.
- Exploitation of nearby devices.
- Collection of raw payloads or persistent device identifiers.

## Privacy choices

The firmware intentionally omits Bluetooth addresses and raw advertisement payloads from serial output. Device names are included only when broadcast by the device; names can still reveal personal or organizational information. Avoid publishing logs that contain identifying names.

## Responsible testing

Test with your own BLE beacon or development board in a controlled space. Follow local radio regulations and obtain permission before monitoring environments you do not control. Stop if testing affects other users or devices.
