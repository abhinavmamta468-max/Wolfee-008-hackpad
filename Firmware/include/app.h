#ifndef APP_H
#define APP_H

/*======================================================================
  Wolfee-008 Firmware — Application state & logic
  ---------------------------------------------------------------------
  Central app object holding global state, screen manager, and
  high-level operations (file load/save, settings, etc.).
======================================================================*/

#include <string>
#include "board.h"
#include "ui.h"

class App
{
public:
    App();
    ~App();

    // Initialize everything.
    bool init(void);

    // Main loop: call repeatedly.
    void run(void);

    // Accessors
    Display    *display(void)    { return gDisplay; }
    Input      *input(void)      { return gInput; }
    Storage    *storage(void)    { return gStorage; }
    ScreenManager *screens(void) { return &m_screenMgr; }

    // --- File operations ---------------------------------------------
    bool loadFile(const char *path, std::string &out);
    bool saveFile(const char *path, const std::string &data);

    // --- Settings / state --------------------------------------------
    std::string currentFilePath(void) const { return m_currentFile; }
    void setCurrentFilePath(const std::string &path) { m_currentFile = path; }

private:
    ScreenManager m_screenMgr;
    std::string m_currentFile;
    bool m_running;
};

#endif // APP_H
