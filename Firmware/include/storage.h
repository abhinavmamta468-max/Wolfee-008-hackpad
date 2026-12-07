#ifndef STORAGE_H
#define STORAGE_H

/*======================================================================
  Wolfee-008 Firmware — MicroSD storage driver
  ---------------------------------------------------------------------
  Wraps the Arduino SD library (FAT filesystem). Supports SPI or SDMMC;
  pin selection happens in pins.h (all TBD until hardware is bought).
======================================================================*/

#include <Arduino.h>
#include <SD.h>
#include <vector>
#include <string>
#include "config.h"
#include "pins.h"

class Storage
{
public:
    Storage();
    ~Storage();

    // Initialize the SD card. Returns true on success.
    bool begin(void);

    // True after successful begin().
    bool isReady(void) const { return m_ready; }

    // --- File / directory listing ------------------------------------
    // List entries in a directory. Returns names (without path).
    std::vector<std::string> listDir(const char *path = "/");

    // --- File read ---------------------------------------------------
    // Read entire file into out. Returns true on success (even if the
    // file is empty), false on error / not ready.
    bool readFile(const char *path, std::string &out);

    // Write (overwrite) a file with the given contents.
    bool writeFile(const char *path, const char *data);

    // Append data to a file (create if not exists).
    bool appendFile(const char *path, const char *data);

    // Delete a file.
    bool removeFile(const char *path);

    // Check if a file exists.
    bool exists(const char *path);

    // Get file size in bytes.
    size_t fileSize(const char *path);

    // --- Low-level access --------------------------------------------
    fs::FS &fs(void) { return SD; }

private:
    bool m_ready;
    bool m_useSDMMC;   // true if SDMMC pins assigned, else SPI

    bool initSPI(void);
    bool initSDMMC(void);
};

#endif // STORAGE_H
