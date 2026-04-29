#ifndef DISPLAY_H
#define DISPLAY_H

#include <TFT_eSPI.h>
#include "config.h"
#include "sd_manager.h"

enum DisplayMode {
    MODE_SPLASH,
    MODE_BROWSE,
    MODE_SENDING,
    MODE_ERROR
};

class DisplayManager {
private:
    TFT_eSPI tft;
    DisplayMode currentMode;
    int selectedIndex;
    int scrollOffset;
    
    // Color scheme
    const uint16_t COLOR_BG = TFT_BLACK;
    const uint16_t COLOR_TEXT = TFT_WHITE;
    const uint16_t COLOR_SELECTED = TFT_YELLOW;
    const uint16_t COLOR_HEADER = TFT_CYAN;
    const uint16_t COLOR_ERROR = TFT_RED;
    const uint16_t COLOR_SUCCESS = TFT_GREEN;
    const uint16_t COLOR_PROGRESS = TFT_BLUE;
    
public:
    DisplayManager();
    void begin();
    void setBrightness(uint8_t level);
    
    // Display modes
    void showSplash();
    void showBrowse(PatchInfo* patches, int count, int selected);
    void showSending(const char* patchName, int progress, size_t current, size_t total);
    void showError(const char* message);
    void showSuccess(const char* message);
    
    // Helper functions
    void clear();
    void drawProgressBar(int x, int y, int w, int h, int progress);
    String formatFileSize(size_t bytes);
    String formatTime(unsigned long seconds);
};

#endif // DISPLAY_H
