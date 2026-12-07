#ifndef EDITOR_SCREEN_H
#define EDITOR_SCREEN_H

/*======================================================================
  Wolfee-008 Firmware — Editor screen
  ---------------------------------------------------------------------
  Minimal text editor. Placeholder until a real text-entry method
  (on-screen keyboard or external keyboard) is defined.
======================================================================*/

#include "ui.h"
#include <string>

class EditorScreen : public Screen
{
public:
    explicit EditorScreen(App *app);

    void onEnter(void) override;
    void update(void) override;
    void render(Display *disp) override;
    const char *id(void) const override { return "editor"; }

private:
    std::string m_buffer;
    size_t m_cursorX;
    size_t m_cursorY;
    bool m_dirty;

    void loadCurrentFile(void);
    void saveCurrentFile(void);
};

#endif // EDITOR_SCREEN_H
