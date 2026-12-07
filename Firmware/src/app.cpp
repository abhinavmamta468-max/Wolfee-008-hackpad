#include "app.h"

App::App()
    : m_screenMgr(this)
    , m_running(false)
{
}

App::~App()
{
}

bool App::init(void)
{
    if (!boardInit()) {
        DEBUG_PRINT("[app] boardInit() failed\n");
        return false;
    }

    m_running = true;
    DEBUG_PRINT("[app] Initialized\n");
    return true;
}

void App::run(void)
{
    // Poll input first so screens see fresh state.
    if (gInput) gInput->update();

    m_screenMgr.update();

    // Render frame.
    if (gDisplay && gDisplay->isReady()) {
        m_screenMgr.render(gDisplay);
    }
}

bool App::loadFile(const char *path, std::string &out)
{
    if (!gStorage || !gStorage->isReady()) return false;
    return gStorage->readFile(path, out);
}

bool App::saveFile(const char *path, const std::string &data)
{
    if (!gStorage || !gStorage->isReady()) return false;
    return gStorage->writeFile(path, data.c_str());
}
