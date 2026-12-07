#ifndef INPUT_H
#define INPUT_H

/*======================================================================
  Wolfee-008 Firmware — Input driver
  ---------------------------------------------------------------------
  Reads analog joystick axes (X, Y) and digital physical buttons.
  Debouncing is applied to buttons in software.
======================================================================*/

#include <Arduino.h>
#include "config.h"
#include "pins.h"

// --- Joystick ---------------------------------------------------------
struct JoystickState {
    int16_t x;   // -1024 .. 1024 (center = 0)
    int16_t y;   // -1024 .. 1024 (center = 0)
    bool  pressed;  // center press button
};

// Directional events derived from joystick position.
enum class JoyDir {
    None,
    Up,
    Down,
    Left,
    Right,
    CenterPressed
};

// --- Buttons ----------------------------------------------------------
// Physical buttons A–D. IDs match PIN_BUTTON_A..D in pins.h.
enum class ButtonId {
    A = 0,
    B,
    C,
    D,
    Count
};

struct ButtonEvent {
    ButtonId id;
    bool pressed;   // true = pressed, false = released
};

// --- Input class ------------------------------------------------------
class Input
{
public:
    Input();
    ~Input();

    // Initialize ADC for joystick + pinMode for buttons.
    bool begin(void);

    // Poll inputs. Call once per loop iteration.
    void update(void);

    // Latest sampled joystick state.
    const JoystickState &joystick(void) const { return m_joy; }

    // Directional intent based on joystick position + deadzone.
    JoyDir direction(void) const { return m_dir; }

    // Check whether a specific button changed since last update().
    bool buttonPressed(ButtonId id) const;
    bool buttonReleased(ButtonId id) const;

    // Joystick center press edge detection (debounced).
    bool centerPressed(void) const;
    bool centerReleased(void) const;

    // Populate a ButtonEvent if any button changed; returns false if none.
    bool nextEvent(ButtonEvent &ev);

private:
    JoystickState m_joy;
    JoyDir m_dir;

    // Button debounce state
    bool m_buttonState[static_cast<size_t>(ButtonId::Count)];
    bool m_buttonPrevState[static_cast<size_t>(ButtonId::Count)];
    bool m_buttonRaw[static_cast<size_t>(ButtonId::Count)];
    unsigned long m_buttonDebounceMs[static_cast<size_t>(ButtonId::Count)];

    // Joystick center press debounce state (active-low, INPUT_PULLUP).
    bool m_centerRaw;
    bool m_centerState;
    bool m_centerPrevState;
    unsigned long m_centerDebounceMs;

    // Helpers
    int16_t readAxis(int pin);
    void updateButton(size_t index, int pin);
    void updateCenterPress(void);
};

#endif // INPUT_H
