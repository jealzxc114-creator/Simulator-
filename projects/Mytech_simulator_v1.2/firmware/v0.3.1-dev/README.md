# Mytech simulator v1.2 — firmware v0.3.1-dev

This folder is a versioned development snapshot. `v1.2` is the product/project name; `0.3.1-dev` is the firmware version compiled into the UI. It is not a release package.

## Control UI

The live UI is embedded in `firmware-source/ESP32_WiFi_StandAlone_Test/WebPage.h`. After a compatible ESP32 runs this firmware, connect your computer or phone to the access point configured in `firmware-source/ESP32_WiFi_StandAlone_Test/AppConfig.h`, then open `http://192.168.4.1`.

The UI provides RPM, START/STOP, CKP/CMP, SELF TEST, LED/SCOPE, sensor sliders and reference vehicle profiles. The profile entries are metadata; the generator still uses a generic waveform. `ui-preview/index.html` is an offline mock and does not connect to a board.

## Tool setup

The pinned local setup is Arduino CLI 1.5.1 plus ESP32 Core 3.3.11. The core supplies esptool for upload. Arduino IDE 2.x is also suitable. Run `tools/Install-Tools.ps1`, then `Build-Firmware.ps1` from this directory to build a fresh candidate. The build script does not upload or erase a board.

## Current verification state — 2026-12-16

- Source snapshot: upstream `main` commit `c4b907e4eba9a142d441688d9fe5272fbf62481f`.
- The upstream build-evidence file is historical and its recorded source hashes do not match this checked-out source snapshot.
- A fresh build was attempted with the pinned core. Windows blocked the compiler process with `Illegal System DLL Relocation`; no current binary was produced.
- The computer currently exposes COM4 through a CP210x USB-to-UART adapter. Arduino IDE has COM4 selected for a NodeMCU ESP-12E project, and esptool could not open the port because it was busy. This does not identify the attached chip as an ESP32.
- No upload was attempted in this session. Confirm the correct device/port, free the serial port, and get a fresh successful build before flashing.

## Electrical limit

ESP32 GPIO outputs are 3.3 V logic. The documented firmware does not provide a verified 0–5 V DAC, VR waveform driver, or ECU-safe output stage. Do not connect these GPIO outputs directly to a vehicle ECU. See `firmware-source/ESP32_WiFi_StandAlone_Test/HARDWARE_INTERFACE_GUIDE.md` and `docs/HARDWARE_STATIC_REVIEW.md`.

## Contents

- `firmware-source/ESP32_WiFi_StandAlone_Test/` — firmware source and wiring guide
- `ui-preview/` — offline mock preview
- `docs/` — upstream QC and hardware reports
- `evidence/upstream-2026-10-04/` — historical build/upload/boot records, not current-device proof
- `tools/` — pinned local toolchain installer



