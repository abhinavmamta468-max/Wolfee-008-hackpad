#ifndef UI_H
#define UI_H

/*======================================================================
  Wolfee-008 Firmware — UI framework
  ---------------------------------------------------------------------
  Minimal immediate-mode-ish screen system built on the ILI9341 display
  and input driver. Each screen owns its own render/update logic.
======================================================================*/

#include <Arduino.h>
#include <vector>
#include <functional>
#include "config.h"
#include "display.h"
#include "input.h"
#include "board.h"

// Forward declarations
class App;

// --- Screen base class ------------------------------------------------
class Screen
{
public:
    explicit Screen(App *app);
    virtual ~Screen() = default;

    // Called when the screen becomes active.
    virtual void onEnter(void) {}

    // Called when the screen is about to be deactivated.
    virtual void onExit(void) {}

    // Update logic (input handling, animations). Called every loop.
    virtual void update(void) {}

    // Render to the display. Called every loop after update().
    virtual void render(Display *disp) = 0;

    // Unique identifier for this screen.
    virtual const char *id(void) const = 0;

protected:
    App *m_app;
};

// --- Screen manager ---------------------------------------------------
class ScreenManager
{
public:
    ScreenManager(App *app);
    ~ScreenManager();

    // Register a screen (manager takes ownership).
    void addScreen(Screen *screen);

    // Switch to a screen by id. Returns true if found.
    bool switchTo(const char *screenId);

    // Current screen (may be nullptr).
    Screen *current(void) const { return m_current; }

    // Pump the current screen's update/render.
    void update(void);
    void render(Display *disp);

private:
    App *m_app;
    std::vector<Screen *> m_screens;
    Screen *m_current;
};

// --- Simple widget: labeled button ------------------------------------
struct ButtonWidget
{
    int16_t x, y;
    int16_t w, h;
    const char *label;
    uint16_t color;      // fill color
    uint16_t textColor;  // text color
    bool active;         // highlighted/focused
    std::function<void(void)> onClick;
};

#endif // UI_H
