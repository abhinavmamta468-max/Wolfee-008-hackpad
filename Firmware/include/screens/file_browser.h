#ifndef FILE_BROWSER_H
#define FILE_BROWSER_H

/*======================================================================
  Wolfee-008 Firmware — File browser screen
  ---------------------------------------------------------------------
  Lists files on the MicroSD card. Navigate with joystick, open with
  button A / joystick-center. Back via button B.
======================================================================*/

#include "ui.h"
#include <vector>
#include <string>

class FileBrowser : public Screen
{
public:
    explicit FileBrowser(App *app);

    void onEnter(void) override;
    void update(void) override;
    void render(Display *disp) override;
    const char *id(void) const override { return "filebrowser"; }

private:
    int m_selected;
    int m_scrollOffset;
    unsigned long m_lastNavTime; // last navigation timestamp (ms)
    std::vector<std::string> m_files;

    static constexpr unsigned long kNavIntervalMs = 150;
    static constexpr int kVisibleRows = 14;

    void refreshList(void);
};

#endif // FILE_BROWSER_H
