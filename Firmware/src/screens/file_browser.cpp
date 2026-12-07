#include "screens/file_browser.h"
#include "app.h"
#include <cstring>

FileBrowser::FileBrowser(App *app)
    : Screen(app)
    , m_selected(0)
    , m_scrollOffset(0)
    , m_lastNavTime(0)
{
}

void FileBrowser::onEnter(void)
{
    refreshList();
    m_selected = 0;
    m_scrollOffset = 0;
    render(m_app->display());
}

void FileBrowser::refreshList(void)
{
    m_files.clear();
    if (!m_app->storage() || !m_app->storage()->isReady()) return;

    m_files = m_app->storage()->listDir("/");
    // Filter to show only .txt files (placeholder policy).
    // f.size() > 4 guard prevents underflow in substr below.
    std::vector<std::string> filtered;
    for (const auto &f : m_files) {
        if (f.size() > 4 && f.substr(f.size() - 4) == ".txt") {
            filtered.push_back(f);
        }
    }
    m_files = filtered;
}

void FileBrowser::update(void)
{
    Input *inp = m_app->input();
    if (!inp) return;

    unsigned long now = millis();

    // Navigate with joystick (time-gated to suppress repeat).
    JoyDir dir = inp->direction();
    if (dir == JoyDir::Up || dir == JoyDir::Down) {
        if (now - m_lastNavTime >= kNavIntervalMs) {
            bool moved = false;
            if (dir == JoyDir::Up) {
                if (m_selected > 0) {
                    m_selected--;
                    moved = true;
                }
            } else if (dir == JoyDir::Down) {
                if (m_selected < static_cast<int>(m_files.size()) - 1) {
                    m_selected++;
                    moved = true;
                }
            }

            if (moved) {
                // Keep selection within the visible window.
                if (m_selected < m_scrollOffset) {
                    m_scrollOffset = m_selected;
                }
                const int kVisible = kVisibleRows;
                if (m_selected >= m_scrollOffset + kVisible) {
                    m_scrollOffset = m_selected - kVisible + 1;
                }
                render(m_app->display());
                m_lastNavTime = now;
            }
        }
    }

    // Open selected file with button A or joystick-center (edge-triggered).
    if (inp->buttonPressed(ButtonId::A) || inp->centerPressed()) {
        if (!m_files.empty() &&
            m_selected < static_cast<int>(m_files.size())) {
            std::string path = "/" + m_files[m_selected];
            m_app->setCurrentFilePath(path);
            m_app->screens()->switchTo("editor");
        }
    }

    // Back to menu with button B.
    if (inp->buttonPressed(ButtonId::B)) {
        m_app->screens()->switchTo("menu");
    }
}

void FileBrowser::render(Display *disp)
{
    if (!disp || !disp->isReady()) return;

    disp->fillScreen(0x0000);
    disp->setTextColor(0xFFFF);
    disp->setTextSize(1);
    disp->setCursor(5, 5);
    disp->print("OPEN FILE");

    const int kRowH = 20;
    const int kStartY = 30;

    int end = m_scrollOffset + kVisibleRows;
    if (end > static_cast<int>(m_files.size())) end = static_cast<int>(m_files.size());

    for (int i = m_scrollOffset; i < end; ++i) {
        int row = i - m_scrollOffset;
        bool selected = (i == m_selected);

        if (selected) {
            disp->fillRect(0, kStartY + row * kRowH, DISPLAY_WIDTH, kRowH - 2, 0xFFFF);
            disp->setTextColor(0x0000);
        } else {
            disp->setTextColor(0xFFFF);
        }

        disp->setCursor(5, kStartY + 2 + row * kRowH);
        disp->print(m_files[i].c_str());
    }
}
