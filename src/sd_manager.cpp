#include "sd_manager.h"

SDManager::SDManager() : initialized(false), spiSD(nullptr) {
}

bool SDManager::begin() {
    Serial.println("Initializing SD card...");
    
    // Create SPI instance for SD card
    spiSD = new SPIClass(VSPI);
    spiSD->begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
    
    // Initialize SD card
    if (!SD.begin(SD_CS, *spiSD)) {
        Serial.println("SD Card initialization failed!");
        initialized = false;
        return false;
    }
    
    uint8_t cardType = SD.cardType();
    if (cardType == CARD_NONE) {
        Serial.println("No SD card attached");
        initialized = false;
        return false;
    }
    
    Serial.print("SD Card Type: ");
    if (cardType == CARD_MMC) {
        Serial.println("MMC");
    } else if (cardType == CARD_SD) {
        Serial.println("SDSC");
    } else if (cardType == CARD_SDHC) {
        Serial.println("SDHC");
    } else {
        Serial.println("UNKNOWN");
    }
    
    uint64_t cardSize = SD.cardSize() / (1024 * 1024);
    Serial.printf("SD Card Size: %lluMB\n", cardSize);
    
    initialized = true;
    return true;
}

void SDManager::extractDisplayName(const char* filename, char* displayName) {
    // Extract display name from filename
    // "L-107 041 Strings Section 1.syx" -> "L-107 041 Strings"
    
    const char* name = strrchr(filename, '/');
    if (name) {
        name++;  // Skip the '/'
    } else {
        name = filename;
    }
    
    // Copy and remove .syx extension
    strncpy(displayName, name, MAX_FILENAME - 1);
    displayName[MAX_FILENAME - 1] = '\0';
    
    char* ext = strstr(displayName, ".syx");
    if (ext) {
        *ext = '\0';
    }
    
    // Truncate if too long (for display purposes)
    if (strlen(displayName) > 25) {
        displayName[25] = '\0';
    }
}

int SDManager::listPatches(PatchInfo* patches, int maxPatches, const char* directory) {
    if (!initialized) {
        Serial.println("SD card not initialized");
        return 0;
    }
    
    File root = SD.open(directory);
    if (!root) {
        Serial.printf("Failed to open directory: %s\n", directory);
        // Try root directory
        root = SD.open("/");
        if (!root) {
            return 0;
        }
    }
    
    if (!root.isDirectory()) {
        Serial.println("Not a directory");
        root.close();
        return 0;
    }
    
    int count = 0;
    File file = root.openNextFile();
    
    while (file && count < maxPatches) {
        if (!file.isDirectory()) {
            const char* filename = file.name();
            
            // Check if .syx file
            if (strstr(filename, ".syx") || strstr(filename, ".SYX")) {
                strncpy(patches[count].filename, filename, MAX_FILENAME - 1);
                patches[count].filename[MAX_FILENAME - 1] = '\0';
                
                extractDisplayName(filename, patches[count].displayName);
                patches[count].fileSize = file.size();
                patches[count].isValid = true;
                
                Serial.printf("Found: %s (%d bytes)\n", 
                             patches[count].displayName, 
                             patches[count].fileSize);
                
                count++;
            }
        }
        file.close();
        file = root.openNextFile();
    }
    
    root.close();
    
    Serial.printf("Found %d patches\n", count);
    return count;
}

File SDManager::openPatch(const char* filename) {
    if (!initialized) {
        return File();
    }
    
    // Try with patch directory prefix first
    char fullPath[MAX_FILENAME + 20];
    snprintf(fullPath, sizeof(fullPath), "%s/%s", PATCH_DIR, filename);
    
    File file = SD.open(fullPath);
    if (file) {
        return file;
    }
    
    // Try root directory
    snprintf(fullPath, sizeof(fullPath), "/%s", filename);
    file = SD.open(fullPath);
    if (file) {
        return file;
    }
    
    // Try as-is
    file = SD.open(filename);
    return file;
}

bool SDManager::getPatchInfo(const char* filename, PatchInfo& info) {
    File file = openPatch(filename);
    if (!file) {
        return false;
    }
    
    strncpy(info.filename, filename, MAX_FILENAME - 1);
    info.filename[MAX_FILENAME - 1] = '\0';
    
    extractDisplayName(filename, info.displayName);
    info.fileSize = file.size();
    info.isValid = true;
    
    file.close();
    return true;
}

bool SDManager::validateSysEx(const char* filename) {
    File file = openPatch(filename);
    if (!file) {
        return false;
    }
    
    // Check first byte is F0 (SysEx start)
    uint8_t firstByte = file.read();
    bool valid = (firstByte == SYSEX_START);
    
    file.close();
    return valid;
}
