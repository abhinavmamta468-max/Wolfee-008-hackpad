#include "screens/editor_screen.h"
#include "app.h"

EditorScreen::EditorScreen(App *app)
    : Screen(app)
    , m_cursorX(0)
    , m_cursorY(0)
    , m_dirty(false)
{
}

void EditorScreen::onEnter(void)
{
    loadCurrentFile();
    render(m_app->display());
}

void EditorScreen::update(void)
{
    Input *inp = m_app->input();
    if (!inp) return;

    // Button B returns to menu.
    if (inp->buttonPressed(ButtonId::B)) {
        if (m_dirty) {
            saveCurrentFile();
        }
        m_app->screens()->switchTo("menu");
    }

    // Placeholder: any joystick movement could move the cursor later.
    // Button A could trigger insert character once an input method exists.
}

void EditorScreen::render(Display *disp)
{
    if (!disp || !disp->isReady()) return;

    disp->fillScreen(0x0000);
    disp->setTextColor(0xFFFF);
    disp->setTextSize(1);

    // Header: current file name
    disp->setCursor(0, 0);
    std::string path = m_app->currentFilePath();
    if (path.empty()) {
        disp->print("EDITOR (untitled)");
    } else {
        disp->print("EDITOR: ");
        disp->print(path.c_str());
    }

    // Content area (placeholder: show buffer or empty hint)
    disp->setCursor(0, 20);
    if (m_buffer.empty()) {
        disp->print("(empty)");
    } else {
        disp->print(m_buffer.c_str());
    }

    // Status bar
    disp->setCursor(0, DISPLAY_HEIGHT - 10);
    disp->setTextColor(0x07E0); // green
    disp->print(m_dirty ? "unsaved" : "saved");
    disp->setTextColor(0xFFFF);
    disp->print("   [B] Menu");
}

void EditorScreen::loadCurrentFile(void)
{
    std::string path = m_app->currentFilePath();
    if (path.empty()) {
        m_buffer.clear();
        m_dirty = false;
        return;
    }
    if (m_app->loadFile(path.c_str(), m_buffer)) {
        m_dirty = false;
    } else {
        m_buffer.clear();
        m_dirty = true;
    }
}

void EditorScreen::saveCurrentFile(void)
{
    std::string path = m_app->currentFilePath();
    if (path.empty()) return;
    if (m_app->saveFile(path.c_str(), m_buffer)) {
        m_dirty = false;
    }
}
