# Wolfee-008 — Planned Features

## Milestone 1 — Bring-up (pre-hardware)
- ESP32-S3 + Arduino + PlatformIO build that compiles cleanly.
- TBD GPIO placeholder system so pin assignments can be filled in later
  without touching driver logic.
- Serial debug output over native USB CDC.

## Milestone 2 — Display
- ILI9341 initialization over SPI.
- Basic drawing primitives (pixel, rect, line, circle, text).
- Status bar and screen clear.

## Milestone 3 — Input
- Joystick X/Y axes read via ADC with deadzone handling.
- Joystick center press (digital).
- Physical buttons (A–D) with software debouncing.
- Directional intent mapping (Up/Down/Left/Right/CenterPressed).

## Milestone 4 — Storage
- MicroSD initialization (SPI or SDMMC, TBD).
- Directory listing, file read/write/append/delete.
- File existence and size queries.

## Milestone 5 — UI framework
- Screen base class + screen manager (push/switch lifecycle).
- Splash screen, main menu, file browser, editor screen.
- Simple button widgets with focus highlighting.

## Milestone 6 — Editor
- Load text file from SD into an in-memory buffer.
- Render buffer to the ILI9341.
- Save buffer back to SD.
- Return to menu.

## Not in scope (for now)
- Wi-Fi / Bluetooth (ESP32-S3 capable, but not planned for v1).
- On-screen keyboard (text entry method TBD).
- Audio, battery charging, RTC.
