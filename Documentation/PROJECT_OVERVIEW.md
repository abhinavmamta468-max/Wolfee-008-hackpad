# Project overview

## Purpose

Wolfee-008 is a handheld device project intended to provide a small screen-based interface for browsing and editing text files stored on removable media.

## Current status

**Pre-hardware.** The target module is an ESP32-S3 N16R8, but the exact development board or carrier has not been selected. The display, controls, and storage hardware are also not yet confirmed. GPIO assignments in `Firmware/include/pins.h` are all `TBD`; no firmware has been flashed or tested on a device.

The source tree contains an initial firmware scaffold for the application, display, input, storage, and screen layers. Hardware-dependent behavior remains unverified, and SDMMC initialization is explicitly not implemented.

## Intended hardware

| Subsystem | Current target | Decision status |
| --- | --- | --- |
| Controller | ESP32-S3 N16R8 module | Module target identified; exact board TBD |
| Display | 240 × 320 ILI9341 over SPI | Planned; module TBD |
| Input | Analog X/Y joystick with press, plus buttons A–D | Planned; parts and wiring TBD |
| Storage | microSD | Planned; SPI or SDMMC selection TBD |
| Console | ESP32-S3 USB CDC serial at 115200 baud | Configured in firmware; not hardware-verified |

## Firmware structure

The firmware is organized into a few responsibilities:

- **Application and board:** `app.*` coordinates subsystem setup; `board.*` provides board-level initialization.
- **Drivers:** `display.*`, `input.*`, and `storage.*` wrap the display, controls, and SD-card interfaces.
- **UI:** `ui.*` manages screens. Screen implementations currently include splash, menu, file browser, and editor.
- **Configuration:** `config.h` contains compile-time settings; `pins.h` holds GPIO assignments and currently contains only `TBD` values.

See `Firmware/include/` and `Firmware/src/` for declarations and implementations.

## Design constraints and open decisions

1. Select a development board that matches the ESP32-S3 N16R8 target and confirm its PlatformIO board identifier.
2. Select peripheral modules and decide whether the display and SD card share an SPI bus.
3. Record actual wiring and validate GPIO availability, including ADC-capable pins for joystick axes.
4. Implement and verify the selected SD interface. The current SDMMC path is a placeholder that returns failure.
5. Confirm library compatibility, electrical requirements, and runtime behavior on the assembled device.

The [development plan](DEVELOPMENT_PLAN.md) tracks these decisions and bring-up work.
