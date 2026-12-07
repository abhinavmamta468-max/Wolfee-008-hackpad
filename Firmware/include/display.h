#ifndef DISPLAY_H
#define DISPLAY_H

/*======================================================================
  Wolfee-008 Firmware — ILI9341 display driver
  ---------------------------------------------------------------------
  Wraps the ILI9341 (SPI) for drawing. Uses Adafruit_ILI9341 /
  Adafruit_GFX as the underlying library (see platformio.ini).
======================================================================*/

#include <Arduino.h>
#include <cstdio>
#include <Adafruit_ILI9341.h>
#include <Adafruit_GFX.h>
#include "config.h"
#include "pins.h"

class Display
{
public:
    Display();
    ~Display();

    // Initialize SPI + ILI9341. Returns true on success.
    bool begin(void);

    // True after successful begin().
    bool isReady(void) const { return m_ready; }

    // --- Basic drawing primitives ------------------------------------
    void fillScreen(uint16_t color);
    void drawPixel(int16_t x, int16_t y, uint16_t color);
    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color);
    void drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);
    void fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color);

    // --- Text ---------------------------------------------------------
    void setTextSize(uint8_t size);
    void setTextColor(uint16_t color);
    void setCursor(int16_t x, int16_t y);
    void print(const char *text);
    void println(const char *text);
    void printf(const char *format, ...);

    // --- Access to underlying library (for advanced use) -------------
    Adafruit_ILI9341 *tft(void) { return m_tft; }

    int16_t width(void) const  { return DISPLAY_WIDTH; }
    int16_t height(void) const { return DISPLAY_HEIGHT; }

private:
    Adafruit_ILI9341 *m_tft;
    bool m_ready;
};

#endif // DISPLAY_H
