#include "ui.h"

// --- Screen -----------------------------------------------------------
Screen::Screen(App *app)
    : m_app(app)
{
}

// --- ScreenManager ----------------------------------------------------
ScreenManager::ScreenManager(App *app)
    : m_app(app)
    , m_current(nullptr)
{
}

ScreenManager::~ScreenManager()
{
    for (Screen *s : m_screens) {
        delete s;
    }
    m_screens.clear();
    m_current = nullptr;
}

void ScreenManager::addScreen(Screen *screen)
{
    if (screen) m_screens.push_back(screen);
}

bool ScreenManager::switchTo(const char *screenId)
{
    // Guard: no-op if already on the requested screen. Prevents
    // onExit()/onEnter() from being called repeatedly (e.g. splash
    // calls switchTo("menu") every loop after its timeout).
    if (m_current && m_current->id() &&
        strcmp(m_current->id(), screenId) == 0) {
        return true;
    }

    for (Screen *s : m_screens) {
        if (s && s->id() && strcmp(s->id(), screenId) == 0) {
            if (m_current) {
                m_current->onExit();
            }
            m_current = s;
            m_current->onEnter();
            return true;
        }
    }
    return false;
}

void ScreenManager::update(void)
{
    if (m_current) {
        m_current->update();
    }
}

void ScreenManager::render(Display *disp)
{
    if (m_current && disp && disp->isReady()) {
        m_current->render(disp);
    }
}
