#include "screens/menu_screen.h"
#include "app.h"
#include <cstring>

MenuScreen::MenuScreen(App *app)
    : Screen(app)
    , m_selected(0)
    , m_lastNavTime(0)
{
    m_items[0] = "New";
    m_items[1] = "Open";
    m_items[2] = "Save";
    m_items[3] = "Settings";
}

void MenuScreen::onEnter(void)
{
    m_selected = 0;
    render(m_app->display());
}

void MenuScreen::update(void)
{
    Input *inp = m_app->input();
    if (!inp) return;

    unsigned long now = millis();

    // Navigate with joystick (time-gated to suppress repeat).
    JoyDir dir = inp->direction();
    if (dir == JoyDir::Up || dir == JoyDir::Down) {
        if (now - m_lastNavTime >= kNavIntervalMs) {
            if (dir == JoyDir::Up) {
                m_selected = (m_selected - 1 + kItemCount) % kItemCount;
            } else {
                m_selected = (m_selected + 1) % kItemCount;
            }
            render(m_app->display());
            m_lastNavTime = now;
        }
    }

    // Select with button A (edge-triggered).
    if (inp->buttonPressed(ButtonId::A)) {
        const char *choice = m_items[m_selected];
        if (strcmp(choice, "New") == 0) {
            m_app->setCurrentFilePath("");
            m_app->screens()->switchTo("editor");
        } else if (strcmp(choice, "Open") == 0) {
            m_app->screens()->switchTo("filebrowser");
        } else if (strcmp(choice, "Save") == 0) {
            // placeholder
        } else if (strcmp(choice, "Settings") == 0) {
            // placeholder
        }
    }

    // Select with joystick-center press (true edge-triggered).
    if (inp->centerPressed()) {
        const char *choice = m_items[m_selected];
        if (strcmp(choice, "New") == 0) {
            m_app->setCurrentFilePath("");
            m_app->screens()->switchTo("editor");
        } else if (strcmp(choice, "Open") == 0) {
            m_app->screens()->switchTo("filebrowser");
        } else if (strcmp(choice, "Save") == 0) {
            // placeholder
        } else if (strcmp(choice, "Settings") == 0) {
            // placeholder
        }
    }
}

void MenuScreen::render(Display *disp)
{
    if (!disp || !disp->isReady()) return;

    disp->fillScreen(0x0000);
    disp->setTextColor(0xFFFF);
    disp->setTextSize(2);
    disp->setCursor(30, 30);
    disp->print("MENU");

    disp->setTextSize(1);
    for (int i = 0; i < kItemCount; ++i) {
        if (i == m_selected) {
            disp->setTextColor(0x0000);      // black text
            disp->fillRect(20, 60 + i * 20, 200, 16, 0xFFFF); // highlight
        } else {
            disp->setTextColor(0xFFFF);
        }
        disp->setCursor(30, 62 + i * 20);
        disp->print(m_items[i]);
    }
}
