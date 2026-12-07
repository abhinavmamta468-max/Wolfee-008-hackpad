# Wolfee-008 — Development Plan

## Phase 0 — Documentation & Repo Setup (complete)
- [x] Repository structure created
- [x] PlatformIO configuration
- [x] Compile-time config (`config.h`) — no GPIO
- [x] TBD GPIO placeholder system (`pins.h`)
- [x] Hardware abstraction (`board.h/.cpp`)
- [x] Display driver (`display.h/.cpp`) — ILI9341 over SPI
- [x] Input driver (`input.h/.cpp`) — joystick + buttons
- [x] Storage driver (`storage.h/.cpp`) — MicroSD
- [x] UI framework + screen base (`ui.h/.cpp`, `app.h/.cpp`)
- [x] Screen implementations: splash, menu, file browser, editor
- [x] Entry point (`main.cpp`)
- [x] Core documentation (`PROJECT_OVERVIEW.md`, `FEATURES.md`)

## Phase 1 — Hardware Selection & Procurement
- [ ] Choose ESP32-S3 board/module (e.g., ESP32-S3-DevKitC-1, or custom PCB)
- [ ] Choose ILI9341 breakout / display module
- [ ] Choose joystick module (analog X/Y + digital press)
- [ ] Choose physical buttons (tactile switches)
- [ ] Choose MicroSD holder (SPI or SDMMC capable)
- [ ] Purchase all parts
- [ ] **Document actual wiring in `Hardware/hardware_notes.md`**
- [ ] **Fill in real GPIO numbers in `Firmware/include/pins.h`**

## Phase 2 — Bring-up & Verification
- [ ] Flash firmware to ESP32-S3 over USB
- [ ] Verify serial console output at 115200 baud
- [ ] Verify ILI9341 initialization (backlight, rotation, fill screen)
- [ ] Verify joystick ADC reads (X, Y, center press)
- [ ] Verify button debouncing
- [ ] Verify MicroSD detection + file read/write
- [ ] Update `pins.h` with final assignments

## Phase 3 — UI Polish
- [ ] Refine splash screen (logo, version)
- [ ] Add menu icons / better visual hierarchy
- [ ] Add scroll indicators to file browser
- [ ] Implement on-screen keyboard or define external keyboard HID path
- [ ] Text cursor blinking in editor
- [ ] Add "Save As" flow
- [ ] Add settings screen (backlight, orientation, etc.)

## Phase 4 — Features & Apps
- [ ] Plain text editor with line numbers
- [ ] File type filtering (.txt, .md, .cpp, .ino)
- [ ] Battery voltage monitor (if ADC available)
- [ ] Sleep / deep sleep with wake on button
- [ ] Optional: Wi-Fi file transfer (simple HTTP server)

## Phase 5 — Enclosure & Integration
- [ ] Design 3D-printed or CNC enclosure
- [ ] Mount display, buttons, joystick, SD slot
- [ ] Cable routing, strain relief
- [ ] Final firmware build with all pins locked in

## Testing checklist (per phase)
- Compile with `pio run` — must pass with zero warnings (enable `-Wall -Wextra`)
- Run on target — verify no watchdog resets
- Power cycle test — boot every time
- SD card hot-plug (if feasible)
- Long-running stability (24h+)

## Success criteria for v1.0
- Boots to splash → menu in < 2s
- Opens 50 KB text file in < 500ms
- Saves 50 KB text file in < 500ms
- All buttons/joystick responsive (< 50ms latency)
- 4+ hour battery life (if battery included)
