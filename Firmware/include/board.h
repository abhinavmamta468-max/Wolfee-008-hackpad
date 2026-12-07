#ifndef BOARD_H
#define BOARD_H

/*======================================================================
  Wolfee-008 Firmware — Board hardware abstraction
  ---------------------------------------------------------------------
  Single place to initialize all peripherals. When hardware is
  purchased, update pins.h and fill in the real init logic here.
======================================================================*/

#include <Arduino.h>
#include "config.h"
#include "pins.h"

// --- Initialization ---------------------------------------------------
bool boardInit(void);   // Call once from setup()

// --- Peripheral status ------------------------------------------------
bool displayReady(void);
bool sdReady(void);

// --- Display access ---------------------------------------------------
// Returns true if the ILI9341 is initialized and ready to draw.
class Display;
extern Display *gDisplay;

// --- Storage access ---------------------------------------------------
class Storage;
extern Storage *gStorage;

// --- Input access -----------------------------------------------------
class Input;
extern Input *gInput;

#endif // BOARD_H
