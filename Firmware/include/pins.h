#ifndef PINS_H
#define PINS_H

/*======================================================================
  Wolfee-008 Firmware — GPIO pin assignments
  ---------------------------------------------------------------------
  HARDWARE HAS NOT BEEN PURCHASED YET.
  Every assignment below is a TBD placeholder. DO NOT invent GPIO
  numbers. Replace each TBD with the actual GPIO from your ESP32-S3
  board / breakout wiring once the hardware is selected.
======================================================================*/

#include <cstdint>

// Sentinel used to mark unassigned pins.
#ifndef TBD
    #define TBD (-1)
#endif

// --- Display (ILI9341 via SPI) ----------------------------------------
// SPI bus pins (shared with SD if using one SPI bus)
#define PIN_DISPLAY_MOSI   TBD
#define PIN_DISPLAY_MISO   TBD
#define PIN_DISPLAY_SCLK   TBD

// Display control pins
#define PIN_DISPLAY_CS     TBD
#define PIN_DISPLAY_DC     TBD
#define PIN_DISPLAY_RST    TBD
#define PIN_DISPLAY_BL     TBD   // backlight (optional, set TBD if not used)

// --- MicroSD ----------------------------------------------------------
#define PIN_SD_CS          TBD
#define PIN_SD_MOSI        TBD
#define PIN_SD_MISO        TBD
#define PIN_SD_SCLK        TBD
// If using SDMMC instead of SPI, leave the above TBD and define:
// #define PIN_SD_D0        TBD
// #define PIN_SD_D1        TBD
// #define PIN_SD_D2        TBD
// #define PIN_SD_D3        TBD
// #define PIN_SD_CLK       TBD
// #define PIN_SD_CMD       TBD

// --- Joystick (analog axes + digital center press) --------------------
#define PIN_JOYSTICK_X     TBD   // ADC channel
#define PIN_JOYSTICK_Y     TBD   // ADC channel
#define PIN_JOYSTICK_BTN   TBD   // digital, center press

// --- Physical buttons -------------------------------------------------
// Add / remove buttons to match your hardware once purchased.
#define PIN_BUTTON_A       TBD
#define PIN_BUTTON_B       TBD
#define PIN_BUTTON_C       TBD
#define PIN_BUTTON_D       TBD

#endif // PINS_H
