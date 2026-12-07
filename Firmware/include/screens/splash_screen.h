#ifndef SPLASH_SCREEN_H
#define SPLASH_SCREEN_H

/*======================================================================
  Wolfee-008 Firmware — Splash screen
  ---------------------------------------------------------------------
  Boot screen showing the project name and version, then transitions
  to the menu.
======================================================================*/

#include "ui.h"

class SplashScreen : public Screen
{
public:
    explicit SplashScreen(App *app);

    void onEnter(void) override;
    void update(void) override;
    void render(Display *disp) override;
    const char *id(void) const override { return "splash"; }

private:
    unsigned long m_startTime;
    static constexpr unsigned long kSplashMs = 2000;
};

#endif // SPLASH_SCREEN_H
