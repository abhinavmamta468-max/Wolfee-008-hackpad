#include "input.h"

Input::Input()
    : m_dir(JoyDir::None)
    , m_centerRaw(false)
    , m_centerState(false)
    , m_centerPrevState(false)
    , m_centerDebounceMs(0)
{
    for (size_t i = 0; i < static_cast<size_t>(ButtonId::Count); ++i) {
        m_buttonState[i] = false;   // current debounced state
        m_buttonPrevState[i] = false; // state at previous update()
        m_buttonRaw[i] = false;          // last raw reading
        m_buttonDebounceMs[i] = 0;
    }
}

Input::~Input()
{
}

bool Input::begin(void)
{
    // Joystick ADC pins
    if (PIN_JOYSTICK_X != TBD) {
        pinMode(PIN_JOYSTICK_X, INPUT);
    }
    if (PIN_JOYSTICK_Y != TBD) {
        pinMode(PIN_JOYSTICK_Y, INPUT);
    }

    // Joystick center press (digital)
    if (PIN_JOYSTICK_BTN != TBD) {
        pinMode(PIN_JOYSTICK_BTN, INPUT_PULLUP);
    }

    // Physical buttons
    if (PIN_BUTTON_A != TBD) pinMode(PIN_BUTTON_A, INPUT_PULLUP);
    if (PIN_BUTTON_B != TBD) pinMode(PIN_BUTTON_B, INPUT_PULLUP);
    if (PIN_BUTTON_C != TBD) pinMode(PIN_BUTTON_C, INPUT_PULLUP);
    if (PIN_BUTTON_D != TBD) pinMode(PIN_BUTTON_D, INPUT_PULLUP);

    // Prime first reading
    update();

    DEBUG_PRINT("[input] Initialized\n");
    return true;
}

void Input::update(void)
{
    // Refresh previous (debounced) state for every button at the start of
    // each update so that edge detection (buttonPressed/buttonReleased)
    // only reports true on the transition, not for the entire hold duration.
    for (size_t i = 0; i < static_cast<size_t>(ButtonId::Count); ++i) {
        m_buttonPrevState[i] = m_buttonState[i];
    }

    // --- Read joystick axes ------------------------------------------
    m_joy.x = readAxis(PIN_JOYSTICK_X);
    m_joy.y = readAxis(PIN_JOYSTICK_Y);

    // Center press (active-low because of INPUT_PULLUP)
    m_joy.pressed = false;
    if (PIN_JOYSTICK_BTN != TBD) {
        m_joy.pressed = (digitalRead(PIN_JOYSTICK_BTN) == LOW);
    }

    // --- Derive directional intent -----------------------------------
    const int16_t deadzone = 300;

    if (m_centerState) {
        m_dir = JoyDir::CenterPressed;
    } else if (m_joy.y < -deadzone) {
        m_dir = JoyDir::Up;
    } else if (m_joy.y > deadzone) {
        m_dir = JoyDir::Down;
    } else if (m_joy.x < -deadzone) {
        m_dir = JoyDir::Left;
    } else if (m_joy.x > deadzone) {
        m_dir = JoyDir::Right;
    } else {
        m_dir = JoyDir::None;
    }

    // --- Update buttons (debounced) ----------------------------------
    updateButton(static_cast<size_t>(ButtonId::A), PIN_BUTTON_A);
    updateButton(static_cast<size_t>(ButtonId::B), PIN_BUTTON_B);
    updateButton(static_cast<size_t>(ButtonId::C), PIN_BUTTON_C);
    updateButton(static_cast<size_t>(ButtonId::D), PIN_BUTTON_D);

    // --- Update joystick center press (debounced) -------------------
    updateCenterPress();
}

int16_t Input::readAxis(int pin)
{
    if (pin == TBD) return 0;
    int raw = analogRead(pin);   // 0 .. 4095 on ESP32-S3
    // Center at ~2048, map to -1024 .. 1024
    int16_t centered = static_cast<int16_t>(raw) - 2048;
    if (centered < -1024) centered = -1024;
    if (centered > 1024) centered = 1024;
    return centered;
}

void Input::updateButton(size_t index, int pin)
{
    if (pin == TBD) return;

    // Active-low because INPUT_PULLUP
    bool now = (digitalRead(pin) == LOW);
    unsigned long nowMs = millis();

    if (now != m_buttonRaw[index]) {
        // Raw reading changed — restart debounce timer, don't change
        // stable state yet.
        m_buttonRaw[index] = now;
        m_buttonDebounceMs[index] = nowMs;
        return;
    }

    // Raw stable for debounce period — promote to debounced state.
    if ((nowMs - m_buttonDebounceMs[index]) > 20) {
        if (now != m_buttonState[index]) {
            m_buttonPrevState[index] = m_buttonState[index];
            m_buttonState[index] = now;
        }
    }
}

bool Input::buttonPressed(ButtonId id) const
{
    size_t i = static_cast<size_t>(id);
    if (i >= static_cast<size_t>(ButtonId::Count)) return false;
    return m_buttonState[i] && !m_buttonPrevState[i];
}

bool Input::buttonReleased(ButtonId id) const
{
    size_t i = static_cast<size_t>(id);
    if (i >= static_cast<size_t>(ButtonId::Count)) return false;
    return !m_buttonState[i] && m_buttonPrevState[i];
}

bool Input::nextEvent(ButtonEvent &ev)
{
    // Return one pending button edge per call.
    for (size_t i = 0; i < static_cast<size_t>(ButtonId::Count); ++i) {
        if (m_buttonState[i] != m_buttonPrevState[i]) {
            ev.id = static_cast<ButtonId>(i);
            ev.pressed = m_buttonState[i];
            return true;
        }
    }
    return false;
}

// --- Joystick center press edge detection -----------------------------

bool Input::centerPressed(void) const
{
    return m_centerState && !m_centerPrevState;
}

bool Input::centerReleased(void) const
{
    return !m_centerState && m_centerPrevState;
}

void Input::updateCenterPress(void)
{
    if (PIN_JOYSTICK_BTN == TBD) {
        m_centerRaw = false;
        m_centerState = false;
        m_centerPrevState = false;
        return;
    }

    // Active-low because of INPUT_PULLUP
    bool now = (digitalRead(PIN_JOYSTICK_BTN) == LOW);
    unsigned long nowMs = millis();

    if (now != m_centerRaw) {
        m_centerRaw = now;
        m_centerDebounceMs = nowMs;
        return;
    }

    if ((nowMs - m_centerDebounceMs) > 20) {
        if (now != m_centerState) {
            m_centerPrevState = m_centerState;
            m_centerState = now;
        }
    }
}
