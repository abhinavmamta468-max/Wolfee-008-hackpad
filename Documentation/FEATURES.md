# Capabilities and feature roadmap

This page distinguishes code present in the repository from behavior that still needs implementation or hardware validation. The project has not been tested on physical hardware.

## Firmware scaffold present

- PlatformIO environment configured for Arduino on ESP32-S3, with DevKitC-1 as a provisional board target.
- Application startup and screen registration for splash, menu, file browser, and editor screens.
- Display wrapper for basic ILI9341 drawing operations.
- Input wrapper for analog joystick axes, center press, and four debounced buttons.
- Storage wrapper for SD file listing, read/write/append, remove, existence, and size operations.
- Compile-time configuration and a separate GPIO header whose assignments remain `TBD`.

These are source-level capabilities. They are not evidence that the corresponding peripherals initialize or work on a device. The SDMMC initialization path is not implemented; SPI initialization depends on confirmed wiring and compatible hardware.

## Planned user-facing behavior

| Area | Intended behavior | Remaining work |
| --- | --- | --- |
| Startup | Show a splash screen and enter the main menu | Validate startup and screen transitions on hardware |
| Display | Render interface on a 240 × 320 ILI9341 | Select module, wire it, and verify initialization and orientation |
| Controls | Navigate with joystick and buttons | Select parts, assign pins, and tune input behavior |
| File browser | List files on removable storage | Bring up SD hardware and verify directory operations |
| Text editor | Open, display, and save text files | Complete and validate editing workflow, limits, and error handling |

## Out of scope for the initial version

- Wi-Fi or Bluetooth features
- On-screen keyboard; the text-entry method is undecided
- Audio, battery charging, and real-time clock support

These items may be reconsidered after the core hardware and workflows are working.
