#ifndef CONFIG_H
#define CONFIG_H

/*======================================================================
  Wolfee-008 Firmware — Compile-time configuration constants
  ---------------------------------------------------------------------
  This file contains compile-time constants only.
  GPIO pin assignments are deliberately NOT here — they live in pins.h
  and are all TBD placeholders until hardware is purchased.
======================================================================*/

#include <Arduino.h>
#include <cstdint>

// --- Display ----------------------------------------------------------
// ILI9341, 240 x 320 portrait orientation
#define DISPLAY_WIDTH    240
#define DISPLAY_HEIGHT   320
#define DISPLAY_ROTATION 0   // 0..3, Adafruit_GFX convention

// SPI bus settings for display (values are typical starting points,
// to be confirmed against the ILI9341 datasheet and chosen board).
#define DISPLAY_SPI_SPEED_HZ 40000000

// --- MicroSD ----------------------------------------------------------
#define SD_CARD_SPI_SPEED_HZ 25000000

// --- UI ---------------------------------------------------------------
#define UI_STATUS_BAR_HEIGHT 16
#define UI_DEFAULT_TEXT_SIZE 1
#define UI_DEFAULT_TEXT_COLOR 0xFFFF   // RGB565 white
#define UI_DEFAULT_BG_COLOR    0x0000  // RGB565 black

// --- Application ------------------------------------------------------
#define APP_NAME "Wolfee-008"
#define APP_VERSION "0.1.0"

// --- Debug ------------------------------------------------------------
// Set to 1 to enable serial debug output.
#define DEBUG_ENABLE 1

#if DEBUG_ENABLE
    #define DEBUG_PRINT(...)  Serial.printf(__VA_ARGS__)
#else
    #define DEBUG_PRINT(...)  ((void)0)
#endif

#endif // CONFIG_H
