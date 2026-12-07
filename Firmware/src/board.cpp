#include "board.h"
#include "display.h"
#include "input.h"
#include "storage.h"

// --- Global peripheral instances --------------------------------------
// These are created here so board.h can declare them extern without
// pulling every driver header into every translation unit.

Display    *gDisplay  = nullptr;
Input      *gInput    = nullptr;
Storage    *gStorage  = nullptr;

// --- boardInit --------------------------------------------------------
bool boardInit(void)
{
    DEBUG_PRINT("[board] Initializing Wolfee-008 hardware...\n");

    // Display (ILI9341)
    gDisplay = new Display();
    if (!gDisplay->begin()) {
        DEBUG_PRINT("[board] Display initialization FAILED\n");
        delete gDisplay;
        gDisplay = nullptr;
        return false;
    }
    DEBUG_PRINT("[board] Display initialized\n");

    // Input (joystick + buttons)
    gInput = new Input();
    if (!gInput->begin()) {
        DEBUG_PRINT("[board] Input initialization FAILED\n");
        delete gInput;
        gInput = nullptr;
        delete gDisplay;
        gDisplay = nullptr;
        return false;
    }
    DEBUG_PRINT("[board] Input initialized\n");

    // Storage (MicroSD)
    gStorage = new Storage();
    if (!gStorage->begin()) {
        DEBUG_PRINT("[board] Storage initialization FAILED\n");
        delete gStorage;
        gStorage = nullptr;
        delete gInput;
        gInput = nullptr;
        delete gDisplay;
        gDisplay = nullptr;
        return false;
    }
    DEBUG_PRINT("[board] Storage initialized\n");

    DEBUG_PRINT("[board] Hardware initialization complete\n");
    return true;
}

// --- displayReady -----------------------------------------------------
bool displayReady(void)
{
    return (gDisplay != nullptr) && gDisplay->isReady();
}

// --- sdReady ----------------------------------------------------------
bool sdReady(void)
{
    return (gStorage != nullptr) && gStorage->isReady();
}
