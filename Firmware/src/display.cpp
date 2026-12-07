#include "display.h"

Display::Display()
    : m_tft(nullptr)
    , m_ready(false)
{
}

Display::~Display()
{
    delete m_tft;
    m_tft = nullptr;
    m_ready = false;
}

bool Display::begin(void)
{
    // Pins are TBD placeholders — guard against accidental use with
    // invalid GPIO numbers (-1). Real hardware must fill pins.h first.
    if (PIN_DISPLAY_CS == TBD ||
        PIN_DISPLAY_DC == TBD ||
        PIN_DISPLAY_RST == TBD) {
        DEBUG_PRINT("[display] ERROR: Display pins not assigned (TBD)\n");
        return false;
    }

    m_tft = new Adafruit_ILI9341(PIN_DISPLAY_CS,
                                 PIN_DISPLAY_DC,
                                 PIN_DISPLAY_RST,
                                 PIN_DISPLAY_MOSI,
                                 PIN_DISPLAY_SCLK,
                                 PIN_DISPLAY_MISO);

    if (!m_tft->begin(DISPLAY_SPI_SPEED_HZ)) {
        DEBUG_PRINT("[display] ERROR: ILI9341 begin() failed\n");
        delete m_tft;
        m_tft = nullptr;
        return false;
    }

    m_tft->setRotation(DISPLAY_ROTATION);
    m_tft->fillScreen(0x0000); // black
    m_ready = true;

    DEBUG_PRINT("[display] ILI9341 ready (%dx%d)\n", DISPLAY_WIDTH, DISPLAY_HEIGHT);
    return true;
}

void Display::fillScreen(uint16_t color)
{
    if (!m_ready) return;
    m_tft->fillScreen(color);
}

void Display::drawPixel(int16_t x, int16_t y, uint16_t color)
{
    if (!m_ready) return;
    m_tft->drawPixel(x, y, color);
}

void Display::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
{
    if (!m_ready) return;
    m_tft->drawRect(x, y, w, h, color);
}

void Display::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
{
    if (!m_ready) return;
    m_tft->fillRect(x, y, w, h, color);
}

void Display::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color)
{
    if (!m_ready) return;
    m_tft->drawLine(x0, y0, x1, y1, color);
}

void Display::drawCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color)
{
    if (!m_ready) return;
    m_tft->drawCircle(x0, y0, r, color);
}

void Display::fillCircle(int16_t x0, int16_t y0, int16_t r, uint16_t color)
{
    if (!m_ready) return;
    m_tft->fillCircle(x0, y0, r, color);
}

void Display::setTextSize(uint8_t size)
{
    if (!m_ready) return;
    m_tft->setTextSize(size);
}

void Display::setTextColor(uint16_t color)
{
    if (!m_ready) return;
    m_tft->setTextColor(color);
}

void Display::setCursor(int16_t x, int16_t y)
{
    if (!m_ready) return;
    m_tft->setCursor(x, y);
}

void Display::print(const char *text)
{
    if (!m_ready) return;
    m_tft->print(text);
}

void Display::println(const char *text)
{
    if (!m_ready) return;
    m_tft->println(text);
}

void Display::printf(const char *format, ...)
{
    if (!m_ready) return;
    char buffer[128];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    m_tft->print(buffer);
}
