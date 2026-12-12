# Development plan

This roadmap tracks the work from the current firmware scaffold through a first usable device. A milestone should be marked complete only after its stated outcome has been checked; source files alone do not establish hardware readiness.

## Milestone 0 — Repository and firmware scaffold

- [x] Establish repository structure and PlatformIO project
- [x] Add configuration and `TBD` GPIO definitions
- [x] Add initial board, display, input, storage, application, UI, and screen modules
- [ ] Record a known-good firmware build and toolchain version

## Milestone 1 — Hardware selection

- [x] Specify ESP32-S3 N16R8 as the module target
- [ ] Select a compatible development board or carrier and confirm its exact model
- [ ] Select the ILI9341 display module
- [ ] Select joystick and physical buttons
- [ ] Select microSD hardware and choose SPI or SDMMC
- [ ] Purchase components and document actual wiring in `Hardware/hardware_notes.md`
- [ ] Replace `TBD` values in `Firmware/include/pins.h` with verified GPIO assignments
- [ ] Confirm the PlatformIO board identifier matches the selected development board

## Milestone 2 — Hardware bring-up

- [ ] Build and upload firmware to the selected board
- [ ] Verify USB serial output at 115200 baud
- [ ] Verify display initialization, backlight, rotation, and basic drawing
- [ ] Verify joystick axes, center press, and button debounce behavior
- [ ] Verify SD-card detection and file operations
- [ ] Record the tested board, wiring, library versions, and results

## Milestone 3 — Core interaction

- [ ] Complete splash-to-menu navigation
- [ ] Refine menu hierarchy and add useful visual feedback
- [ ] Add file-browser scrolling and empty/error states
- [ ] Decide and implement a text-entry method
- [ ] Add editor cursor behavior and a Save As flow
- [ ] Add settings for supported display or input options

## Milestone 4 — Reliability and optional features

- [ ] Define supported file types and file-size limits
- [ ] Add robust handling for missing media, failed reads, and failed writes
- [ ] Evaluate battery monitoring and low-power behavior if battery hardware is selected
- [ ] Consider Wi-Fi file transfer only after core workflows are stable

## Milestone 5 — Enclosure and integration

- [ ] Design and fabricate an enclosure for the selected components
- [ ] Check mounting, cable routing, access to USB, controls, and SD card
- [ ] Perform integrated functional and power-cycle checks
- [ ] Freeze the hardware revision and update documentation

## Initial acceptance targets

These are goals to measure after hardware bring-up, not current guarantees:

- Reach the menu from power-on in under 2 seconds.
- Open and save a 50 KB text file in under 500 ms.
- Keep input response below 50 ms.
- Achieve at least 4 hours of battery life if a battery is included.

Record test conditions and measured results before treating a target as met.
