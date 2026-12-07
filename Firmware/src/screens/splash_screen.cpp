#include "screens/splash_screen.h"

SplashScreen::SplashScreen(App *app)
    : Screen(app)
    , m_startTime(0)
{
}

void SplashScreen::onEnter(void)
{
    m_startTime = millis();
    if (m_app->display() && m_app->display()->isReady()) {
        m_app->display()->fillScreen(0x0000);
        m_app->display()->setTextColor(0xFFFF);
        m_app->display()->setTextSize(2);
        m_app->display()->setCursor(20, 140);
        m_app->display()->print(APP_NAME);
    }
}

void SplashScreen::update(void)
{
    if (millis() - m_startTime > kSplashMs) {
        m_app->screens()->switchTo("menu");
    }
}

void SplashScreen::render(Display *disp)
{
    // Static content already drawn in onEnter(); nothing to animate.
    (void)disp;
}
