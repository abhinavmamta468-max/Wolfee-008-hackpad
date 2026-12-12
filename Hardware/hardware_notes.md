# Hardware notes

## Status

**Pre-purchase and pre-wiring.** The ESP32-S3 N16R8 is the selected module target. The development board or carrier, peripherals, and wiring have not been finalized. Values below are planning placeholders, not a wiring specification.

## Bill of materials

| Component | Current specification | Status / notes |
| --- | --- | --- |
| Controller | ESP32-S3 N16R8 module with compatible development board or carrier | Module target selected; exact board TBD |
| Display | ILI9341, 240 × 320, SPI | Module TBD |
| Joystick | Analog X/Y axes with digital press | Module TBD |
| Buttons | Tactile switches | Quantity and physical layout TBD |
| Removable storage | microSD card and holder | Interface (SPI or SDMMC) TBD |
| Power | Battery and charger, if required | TBD |
| Enclosure | Designed for selected components | TBD |

## GPIO assignment record

Complete this table from the actual board and wiring, then copy the assignments to `Firmware/include/pins.h`. Confirm each GPIO is available on the selected board and suitable for its role.

| Signal | GPIO | Notes |
| --- | --- | --- |
| Display MOSI | TBD | SPI; may be shared with SD in SPI mode |
| Display MISO | TBD | SPI; confirm whether the display module uses it |
| Display SCLK | TBD | SPI; may be shared with SD in SPI mode |
| Display CS | TBD | Chip select |
| Display DC | TBD | Data/command |
| Display RST | TBD | Reset |
| Display BL | TBD | Optional backlight control |
| SD CS | TBD | SPI mode |
| SD MOSI | TBD | SPI mode |
| SD MISO | TBD | SPI mode |
| SD SCLK | TBD | SPI mode |
| Joystick X | TBD | ADC input |
| Joystick Y | TBD | ADC input |
| Joystick press | TBD | Digital input |
| Button A | TBD | Digital input |
| Button B | TBD | Digital input |
| Button C | TBD | Digital input |
| Button D | TBD | Digital input |

If SDMMC is selected, replace the SPI SD signals with the actual SDMMC signals and document the bus width and board-specific setup. The current firmware SDMMC initialization path is not implemented.

## Electrical and integration checks

- Confirm the selected display and SD module logic levels are compatible with the ESP32-S3. The ILI9341 controller uses 3.3 V logic; check the breakout board documentation before connecting it.
- Choose joystick ADC pins supported by the selected board. If Wi-Fi or Bluetooth may be used, check the ESP32-S3 ADC restrictions and prefer ADC1-capable inputs where applicable.
- Confirm the SD card's chip-select behavior and pull-up requirements against its module documentation, especially during insertion and removal.
- Check the chosen board's pinout for boot-strapping, flash/PSRAM, USB, and other reserved pins before assigning GPIOs.
- Document supply voltage, current requirements, common ground, and any level shifting in the wiring record.

## Bring-up record

After assembly, record the exact board and module revisions, wiring, power source, firmware revision, and test results here. Keep this record synchronized with `Firmware/include/pins.h` and the [project overview](../Documentation/PROJECT_OVERVIEW.md).
