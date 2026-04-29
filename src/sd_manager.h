#ifndef SD_MANAGER_H
#define SD_MANAGER_H

#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include "config.h"

struct PatchInfo {
    char filename[MAX_FILENAME];
    char displayName[MAX_FILENAME];
    size_t fileSize;
    bool isValid;
};

class SDManager {
private:
    bool initialized;
    SPIClass* spiSD;
    
    // Extract display name from filename
    void extractDisplayName(const char* filename, char* displayName);
    
public:
    SDManager();
    bool begin();
    bool isReady() const { return initialized; }
    
    // List patches in directory
    int listPatches(PatchInfo* patches, int maxPatches, const char* directory = PATCH_DIR);
    
    // Open patch file for reading
    File openPatch(const char* filename);
    
    // Get file info
    bool getPatchInfo(const char* filename, PatchInfo& info);
    
    // Validate SysEx file
    bool validateSysEx(const char* filename);
};

#endif // SD_MANAGER_H
