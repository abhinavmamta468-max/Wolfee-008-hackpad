# Wolfee-008

Wolfee-008 is a planned handheld development device based on an ESP32-S3 N16R8. The firmware is being built with the Arduino framework and PlatformIO. Its intended interfaces include a 240 × 320 ILI9341 display, joystick, physical buttons, and microSD storage.

> **Project status: pre-hardware.** The MCU/module target is identified, but the exact development board and peripherals have not been selected or wired. GPIO assignments remain placeholders, and firmware has not been verified on hardware. Treat the firmware as a scaffold until those decisions are made.

## Repository layout

| Path | Purpose |
| --- | --- |
| `Firmware/` | PlatformIO project, hardware interfaces, application logic, and screens |
| `Documentation/` | Project overview, planned capabilities, and development roadmap |
| `Hardware/` | Bill of materials and wiring notes |

## Getting started

### Requirements

- PlatformIO Core or the PlatformIO IDE extension
- A compatible ESP32-S3 development board once the exact board model is selected

### Build

From the `Firmware/` directory, run:

```sh
pio run
```

The current PlatformIO environment targets `esp32-s3-devkitc-1` as a provisional build target. Confirm that it matches the selected N16R8 board before relying on the build configuration. A successful compile does not verify hardware behavior.

**Do not upload the firmware yet.** The project has no confirmed wiring and all pin assignments are `TBD`. Select the board and peripherals, record the wiring in [`Hardware/hardware_notes.md`](Hardware/hardware_notes.md), then update [`Firmware/include/pins.h`](Firmware/include/pins.h) before flashing.

## Documentation

- [Project overview](Documentation/PROJECT_OVERVIEW.md) — architecture, components, and current constraints
- [Features](Documentation/FEATURES.md) — current firmware scaffold and planned behavior
- [Development plan](Documentation/DEVELOPMENT_PLAN.md) — milestones and acceptance criteria
- [Hardware notes](Hardware/hardware_notes.md) — component choices, pin map, and electrical considerations

## Contributions and changes

Keep hardware facts synchronized across the hardware notes, pin definitions, and project overview. Mark unverified behavior as planned until it has been tested on the selected hardware.
