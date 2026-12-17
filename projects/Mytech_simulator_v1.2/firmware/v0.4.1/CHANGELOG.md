# Changelog

## v0.4.0

- Rebuilt the embedded web UI as a responsive automotive cockpit control deck.
- Added animated RPM tachometer, shift indicators, CKP/CMP live state strips, and a visual signal overview.
- Reworked sensor controls into live PWM command cards with GPIO labels and level meters.
- Added immediate slider feedback, a sequential command queue, connection state, and self-test progress feedback.
- UI sends POST commands for v0.3.1-style firmware and falls back to GET for the installed v0.3.0 firmware.

## v0.3.0

- Added Wi-Fi Access Point auto-start, startup retry and health recovery.
- Added Messenger/Android WebView-compatible Web UI and cache control.
- Added vehicle/engine trigger profiles with Hall and Magnetic VR descriptions.
- Added CKP/CMP, RPM, sensor controls and GPIO self-test.
- Added Hall, VR, analog and resistance-emulator hardware guides and diagrams.
- Verified compile and upload using ESP32 Arduino core 3.3.11 on ESP32 Dev Module.
