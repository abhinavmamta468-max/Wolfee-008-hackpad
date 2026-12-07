#include "storage.h"

Storage::Storage()
    : m_ready(false)
    , m_useSDMMC(false)
{
}

Storage::~Storage()
{
    if (m_ready) {
        SD.end();
    }
}

bool Storage::begin(void)
{
    // Decide SPI vs SDMMC based on which pins are assigned.
    bool mmcPinsAssigned = (PIN_SD_D0 != TBD) && (PIN_SD_CLK != TBD) &&
                           (PIN_SD_CMD != TBD);
    bool spiPinsAssigned = (PIN_SD_CS != TBD) && (PIN_SD_MOSI != TBD) &&
                           (PIN_SD_MISO != TBD) && (PIN_SD_SCLK != TBD);

    if (!mmcPinsAssigned && !spiPinsAssigned) {
        DEBUG_PRINT("[storage] ERROR: No SD pins assigned (TBD)\n");
        return false;
    }

    m_useSDMMC = mmcPinsAssigned;

    if (m_useSDMMC) {
        return initSDMMC();
    } else {
        return initSPI();
    }
}

bool Storage::initSPI(void)
{
    DEBUG_PRINT("[storage] Initializing SD on SPI (CS=GPIO%d)\n", PIN_SD_CS);

    // Arduino SD.begin(cs, spi) uses the default SPI bus.
    if (!SD.begin(PIN_SD_CS, SPI)) {
        DEBUG_PRINT("[storage] ERROR: SD.begin() failed\n");
        return false;
    }

    m_ready = true;
    DEBUG_PRINT("[storage] SD ready\n");
    return true;
}

bool Storage::initSDMMC(void)
{
    // SDMMC pin assignments are all TBD until hardware is purchased.
    // The Arduino SD.h library does not expose a 6-argument SDMMC
    // begin() in a portable way; SDMMC initialisation is board/core
    // specific and must be implemented once the real wiring is known.
    // Returning false here is safe: initSDMMC() is only reached when
    // SDMMC pins are assigned, which they never are while TBD.
    DEBUG_PRINT("[storage] SDMMC selected but not yet implemented "
                "(pins TBD). Fill in real SDMMC init after hardware purchase.\n");
    (void)0;
    return false;
}

std::vector<std::string> Storage::listDir(const char *path)
{
    std::vector<std::string> entries;
    if (!m_ready) return entries;

    File root = SD.open(path);
    if (!root || !root.isDirectory()) {
        if (root) root.close();
        return entries;
    }

    File file = root.openNextFile();
    while (file) {
        const char *name = file.name();
        if (name) entries.emplace_back(name);
        file.close();
        file = root.openNextFile();
    }
    root.close();
    return entries;
}

bool Storage::readFile(const char *path, std::string &out)
{
    out.clear();
    if (!m_ready) return false;

    File file = SD.open(path, FILE_READ);
    if (!file) return false;

    size_t size = file.size();
    bool ok = false;

    if (size == 0) {
        // Empty file is still a successful read.
        ok = true;
    } else {
        out.resize(size);
        size_t nread = file.read(reinterpret_cast<uint8_t *>(&out[0]), size);
        ok = (nread == size);
    }

    file.close();
    return ok;
}

bool Storage::writeFile(const char *path, const char *data)
{
    if (!m_ready) return false;

    File file = SD.open(path, FILE_WRITE);
    if (!file) return false;

    bool ok = file.write(reinterpret_cast<const uint8_t *>(data),
                         strlen(data)) == strlen(data);
    file.close();
    return ok;
}

bool Storage::appendFile(const char *path, const char *data)
{
    if (!m_ready) return false;

    File file = SD.open(path, FILE_APPEND);
    if (!file) return false;

    bool ok = file.write(reinterpret_cast<const uint8_t *>(data),
                         strlen(data)) == strlen(data);
    file.close();
    return ok;
}

bool Storage::removeFile(const char *path)
{
    if (!m_ready) return false;
    return SD.remove(path);
}

bool Storage::exists(const char *path)
{
    if (!m_ready) return false;
    return SD.exists(path);
}

size_t Storage::fileSize(const char *path)
{
    if (!m_ready) return 0;
    File file = SD.open(path, FILE_READ);
    if (!file) return 0;
    size_t s = file.size();
    file.close();
    return s;
}
