#ifndef MENU_SCREEN_H
#define MENU_SCREEN_H

/*======================================================================
  Wolfee-008 Firmware — Main menu screen
  ---------------------------------------------------------------------
  Simple vertical list: New, Open, Save, Settings. Navigation via
  joystick up/down; select via joystick-center or button A.
======================================================================*/

#include "ui.h"

class MenuScreen : public Screen
{
public:
    explicit MenuScreen(App *app);

    void onEnter(void) override;
    void update(void) override;
    void render(Display *disp) override;
    const char *id(void) const override { return "menu"; }

private:
    int m_selected;              // index into m_items
    unsigned long m_lastNavTime; // last navigation timestamp (ms)
    static constexpr int kItemCount = 4;
    static constexpr unsigned long kNavIntervalMs = 150;
    const char *m_items[kItemCount];
};

#endif // MENU_SCREEN_H
