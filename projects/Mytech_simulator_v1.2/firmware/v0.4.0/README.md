# Mytech simulator v1.2 — firmware v0.4.0

This is a development snapshot based on the v0.3.1-dev firmware source with a cockpit-style UI redesign. The product name remains `Mytech_simulator_v1.2`; `0.4.0` is the firmware/UI version.

## Control UI

The live page is embedded in `firmware-source/ESP32_WiFi_StandAlone_Test/WebPage.h`. It adds a live RPM tachometer and shift lights, CKP/CMP status strips, a cockpit signal overview, trigger-profile details, PWM sensor command cards, GPIO feedback, and a timed self-test progress indicator.

The control client queues commands and coalesces rapid slider changes. It uses the validated POST API in this snapshot and falls back to GET for the previously installed v0.3.0 firmware. Values shown for sensor channels are commanded PWM duty, not measured voltage.

After uploading this version, connect to `PUK_SIMULATOR_TEST` (password `12345678`) and open `http://192.168.4.1`.

## Build and device state

- Target board: classic ESP32 module; Arduino IDE board selection: `ESP32 Dev Module`; current port: `COM4`.
- The user's screenshot confirms that the prior v0.3.0 image uploaded to COM4 and verified its written hash. This v0.4.0 snapshot has **not** been compiled or uploaded yet.
- `Build-Firmware.ps1` remains a compile-only workflow. A previous build launched from Codex's managed shell was blocked when Windows refused to start the compiler with `Illegal System DLL Relocation`; build from the desktop Arduino IDE to obtain current verification.
- The offline mock in `ui-preview/` is retained from v0.3.1-dev and has not been redesigned; the embedded `WebPage.h` is the v0.4.0 UI source of truth.

## Electrical limits

ESP32 outputs are 3.3 V digital. This firmware does not provide a verified DAC, magnetic VR driver, or ECU-safe output stage. Do not connect GPIO outputs directly to an ECU. Review `firmware-source/ESP32_WiFi_StandAlone_Test/HARDWARE_INTERFACE_GUIDE.md` before wiring external equipment.

## Version contents

- `firmware-source/ESP32_WiFi_StandAlone_Test/` — Arduino firmware and wiring guide.
- `tools/` — local Arduino CLI/core setup guidance and installer script.
- `docs/` and `evidence/` — inherited v0.3.1-dev review records; they do not certify v0.4.0.
