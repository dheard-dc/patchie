#include "display.h"

DisplayManager::DisplayManager() 
    : currentMode(MODE_SPLASH),
      selectedIndex(0),
      scrollOffset(0) {
}

void DisplayManager::begin() {
    tft.init();
    tft.setRotation(0);  // Portrait
    tft.fillScreen(COLOR_BG);
    
    pinMode(TFT_BL, OUTPUT);
    setBrightness(SCREEN_BRIGHTNESS);
    
    Serial.println("Display initialized");
}

void DisplayManager::setBrightness(uint8_t level) {
    analogWrite(TFT_BL, level);
}

void DisplayManager::clear() {
    tft.fillScreen(COLOR_BG);
}

void DisplayManager::showSplash() {
    clear();
    tft.setTextColor(COLOR_HEADER, COLOR_BG);
    tft.setTextDatum(MC_DATUM);
    
    tft.setTextSize(3);
    tft.drawString("PATCHIE", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 40);
    
    tft.setTextSize(1);
    tft.setTextColor(COLOR_TEXT, COLOR_BG);
    tft.drawString("Roland S-10", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2);
    tft.drawString("Patch Manager", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 20);
    
    tft.setTextSize(1);
    tft.setTextColor(COLOR_SELECTED, COLOR_BG);
    tft.drawString("v1.0", SCREEN_WIDTH / 2, SCREEN_HEIGHT - 30);
    
    currentMode = MODE_SPLASH;
}

void DisplayManager::showBrowse(PatchInfo* patches, int count, int selected) {
    clear();
    
    // Header
    tft.setTextColor(COLOR_HEADER, COLOR_BG);
    tft.setTextDatum(TL_DATUM);
    tft.setTextSize(1);
    tft.drawString("PATCHIE", 5, 5);
    
    tft.setTextDatum(TR_DATUM);
    tft.drawString("[SD]", SCREEN_WIDTH - 5, 5);
    
    // Draw line
    tft.drawLine(0, 20, SCREEN_WIDTH, 20, COLOR_HEADER);
    
    // Patch list
    int y = 30;
    int lineHeight = 18;
    int visibleItems = (SCREEN_HEIGHT - 60) / lineHeight;
    
    // Calculate scroll offset
    if (selected < scrollOffset) {
        scrollOffset = selected;
    } else if (selected >= scrollOffset + visibleItems) {
        scrollOffset = selected - visibleItems + 1;
    }
    
    tft.setTextDatum(TL_DATUM);
    
    for (int i = 0; i < visibleItems && (scrollOffset + i) < count; i++) {
        int index = scrollOffset + i;
        bool isSelected = (index == selected);
        
        if (isSelected) {
            tft.fillRect(0, y - 2, SCREEN_WIDTH, lineHeight, COLOR_SELECTED);
            tft.setTextColor(COLOR_BG, COLOR_SELECTED);
            tft.drawString(">", 2, y);
        } else {
            tft.setTextColor(COLOR_TEXT, COLOR_BG);
        }
        
        // Draw patch name
        String displayText = String(patches[index].displayName);
        if (displayText.length() > 20) {
            displayText = displayText.substring(0, 20) + "...";
        }
        tft.drawString(displayText, 15, y);
        
        y += lineHeight;
    }
    
    // Footer
    tft.drawLine(0, SCREEN_HEIGHT - 35, SCREEN_WIDTH, SCREEN_HEIGHT - 35, COLOR_HEADER);
    
    tft.setTextColor(COLOR_TEXT, COLOR_BG);
    tft.setTextDatum(TL_DATUM);
    
    String status = String(count) + " patches";
    tft.drawString(status, 5, SCREEN_HEIGHT - 30);
    
    if (count > 0) {
        String sizeStr = formatFileSize(patches[selected].fileSize);
        tft.setTextDatum(TR_DATUM);
        tft.drawString(sizeStr, SCREEN_WIDTH - 5, SCREEN_HEIGHT - 30);
    }
    
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(COLOR_SELECTED, COLOR_BG);
    tft.drawString("[PRESS] Send", SCREEN_WIDTH / 2, SCREEN_HEIGHT - 12);
    
    currentMode = MODE_BROWSE;
    selectedIndex = selected;
}

void DisplayManager::showSending(const char* patchName, int progress, size_t current, size_t total) {
    if (currentMode != MODE_SENDING) {
        clear();
        currentMode = MODE_SENDING;
    }
    
    // Header
    tft.setTextColor(COLOR_HEADER, COLOR_BG);
    tft.setTextDatum(MC_DATUM);
    tft.setTextSize(1);
    tft.drawString("SENDING TO S-10", SCREEN_WIDTH / 2, 10);
    
    // Patch name
    tft.setTextColor(COLOR_TEXT, COLOR_BG);
    String name = String(patchName);
    if (name.length() > 20) {
        name = name.substring(0, 20) + "...";
    }
    tft.drawString(name, SCREEN_WIDTH / 2, 40);
    
    // Progress bar
    int barX = 10;
    int barY = 80;
    int barW = SCREEN_WIDTH - 20;
    int barH = 30;
    
    // Clear progress area
    tft.fillRect(barX, barY, barW, barH + 40, COLOR_BG);
    
    drawProgressBar(barX, barY, barW, barH, progress);
    
    // Progress text
    String progressText = String(progress) + "% (" + formatFileSize(current) + ")";
    tft.setTextColor(COLOR_TEXT, COLOR_BG);
    tft.drawString(progressText, SCREEN_WIDTH / 2, barY + barH + 15);
    
    // Time estimate
    static unsigned long startTime = 0;
    if (progress == 0) {
        startTime = millis();
    }
    
    if (progress > 0 && progress < 100) {
        unsigned long elapsed = (millis() - startTime) / 1000;
        unsigned long estimated = (elapsed * 100) / progress;
        unsigned long remaining = estimated - elapsed;
        
        String timeText = "Est: " + formatTime(remaining) + " remaining";
        tft.drawString(timeText, SCREEN_WIDTH / 2, barY + barH + 35);
    }
    
    // Footer
    tft.setTextColor(COLOR_ERROR, COLOR_BG);
    tft.drawString("[HOLD] Cancel", SCREEN_WIDTH / 2, SCREEN_HEIGHT - 15);
}

void DisplayManager::showError(const char* message) {
    clear();
    
    tft.setTextColor(COLOR_ERROR, COLOR_BG);
    tft.setTextDatum(MC_DATUM);
    tft.setTextSize(2);
    tft.drawString("ERROR", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 30);
    
    tft.setTextSize(1);
    tft.setTextColor(COLOR_TEXT, COLOR_BG);
    tft.drawString(message, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10);
    
    currentMode = MODE_ERROR;
}

void DisplayManager::showSuccess(const char* message) {
    clear();
    
    tft.setTextColor(COLOR_SUCCESS, COLOR_BG);
    tft.setTextDatum(MC_DATUM);
    tft.setTextSize(2);
    tft.drawString("SUCCESS", SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 - 30);
    
    tft.setTextSize(1);
    tft.setTextColor(COLOR_TEXT, COLOR_BG);
    tft.drawString(message, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + 10);
}

void DisplayManager::drawProgressBar(int x, int y, int w, int h, int progress) {
    // Border
    tft.drawRect(x, y, w, h, COLOR_TEXT);
    
    // Fill
    int fillWidth = ((w - 4) * progress) / 100;
    if (fillWidth > 0) {
        tft.fillRect(x + 2, y + 2, fillWidth, h - 4, COLOR_PROGRESS);
    }
}

String DisplayManager::formatFileSize(size_t bytes) {
    if (bytes < 1024) {
        return String(bytes) + "B";
    } else if (bytes < 1024 * 1024) {
        return String(bytes / 1024) + "KB";
    } else {
        return String(bytes / (1024 * 1024)) + "MB";
    }
}

String DisplayManager::formatTime(unsigned long seconds) {
    if (seconds < 60) {
        return String(seconds) + "s";
    } else {
        unsigned long mins = seconds / 60;
        unsigned long secs = seconds % 60;
        return String(mins) + "m " + String(secs) + "s";
    }
}
