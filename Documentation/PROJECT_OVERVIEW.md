# Wolfee-008 — Project Overview

## Device
Handheld device built around an **ESP32-S3** microcontroller running the
**Arduino framework** via **PlatformIO**.

## Core peripherals
- **Display:** 240×320 ILI9341 (SPI)
- **Input:** Analog joystick (X/Y axes + center press) and physical buttons
- **Storage:** MicroSD card (SPI or SDMMC, TBD)
- **USB:** Native ESP32-S3 USB CDC (serial console over USB)

## Status
**Pre-hardware.** No hardware has been purchased. All GPIO pin assignments
are `TBD` placeholders in `Firmware/include/pins.h`. No firmware has been
flashed or tested.

## Firmware layout
```
Firmware/
├── platformio.ini
├── include/
│   ├── config.h        # compile-time constants (no GPIO)
│   ├── pins.h          # GPIO assignments — ALL TBD
│   ├── board.h         # hardware abstraction
│   ├── display.h       # ILI9341 driver
│   ├── input.h         # joystick + buttons
│   ├── storage.h       # MicroSD
│   ├── ui.h            # UI framework + screen base
│   ├── app.h           # application state
│   └── screens/
│       ├── screen_base.h
│       ├── splash_screen.h
│       ├── menu_screen.h
│       ├── file_browser.h
│       └── editor_screen.h
├── src/
│   ├── main.cpp
│   ├── board.cpp
│   ├── display.cpp
│   ├── input.cpp
│   ├── storage.cpp
│   ├── ui.cpp
│   ├── app.cpp
│   └── screens/
│       ├── splash_screen.cpp
│       ├── menu_screen.cpp
│       ├── file_browser.cpp
│       └── editor_screen.cpp
└── lib/
```

See `Documentation/DEVELOPMENT_PLAN.md` for the phased roadmap.
