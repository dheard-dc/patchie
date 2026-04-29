#include <Arduino.h>
#include "config.h"
#include "display.h"
#include "sd_manager.h"
#include "midi_handler.h"
#include "encoder.h"

// Global objects
DisplayManager display;
SDManager sdCard;
MIDIHandler midi;
EncoderHandler encoder;

// State
PatchInfo patches[MAX_PATCHES];
int patchCount = 0;
int selectedPatch = 0;

enum AppState {
    STATE_INIT,
    STATE_BROWSE,
    STATE_SENDING,
    STATE_ERROR
};

AppState currentState = STATE_INIT;
bool sendCancelled = false;

// Progress callback for MIDI transmission
void onSendProgress(size_t current, size_t total) {
    int progress = (current * 100) / total;
    display.showSending(patches[selectedPatch].displayName, progress, current, total);
    
    // Check for cancel
    encoder.update();
    if (encoder.wasButtonLongPressed()) {
        sendCancelled = true;
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n================================");
    Serial.println("PATCHIE - Roland S-10 Manager");
    Serial.println("================================\n");
    
    // Initialize display first
    display.begin();
    display.showSplash();
    delay(2000);
    
    // Initialize components
    encoder.begin();
    midi.begin();
    
    // Initialize SD card
    if (!sdCard.begin()) {
        Serial.println("SD Card initialization failed!");
        display.showError("SD Card Error");
        currentState = STATE_ERROR;
        delay(3000);
        return;
    }
    
    // List patches
    patchCount = sdCard.listPatches(patches, MAX_PATCHES);
    
    if (patchCount == 0) {
        Serial.println("No patches found on SD card");
        display.showError("No patches found");
        currentState = STATE_ERROR;
        delay(3000);
        return;
    }
    
    Serial.printf("Found %d patches\n", patchCount);
    
    // Show browse screen
    currentState = STATE_BROWSE;
    display.showBrowse(patches, patchCount, selectedPatch);
    
    Serial.println("Ready!\n");
}

void loop() {
    encoder.update();
    
    switch (currentState) {
        case STATE_BROWSE: {
            // Handle encoder rotation
            int32_t change = encoder.getPositionChange();
            if (change != 0) {
                selectedPatch += (change > 0) ? 1 : -1;
                
                // Wrap around
                if (selectedPatch < 0) {
                    selectedPatch = patchCount - 1;
                } else if (selectedPatch >= patchCount) {
                    selectedPatch = 0;
                }
                
                display.showBrowse(patches, patchCount, selectedPatch);
                Serial.printf("Selected: %s\n", patches[selectedPatch].displayName);
            }
            
            // Handle button click - send patch
            if (encoder.wasButtonClicked()) {
                Serial.printf("Sending patch: %s\n", patches[selectedPatch].filename);
                
                // Open file
                File patchFile = sdCard.openPatch(patches[selectedPatch].filename);
                if (!patchFile) {
                    Serial.println("Failed to open patch file");
                    display.showError("File open failed");
                    delay(2000);
                    display.showBrowse(patches, patchCount, selectedPatch);
                    break;
                }
                
                // Start sending
                currentState = STATE_SENDING;
                sendCancelled = false;
                display.showSending(patches[selectedPatch].displayName, 0, 0, patchFile.size());
                
                // Send file
                unsigned long startTime = millis();
                bool success = midi.sendFile(patchFile, onSendProgress);
                unsigned long duration = (millis() - startTime) / 1000;
                
                patchFile.close();
                
                // Show result
                if (sendCancelled) {
                    Serial.println("Send cancelled by user");
                    display.showError("Cancelled");
                    delay(1500);
                } else if (success) {
                    Serial.printf("Sent successfully in %lu seconds\n", duration);
                    display.showSuccess("Patch sent!");
                    delay(1500);
                } else {
                    Serial.println("Send failed");
                    display.showError("Send failed");
                    delay(2000);
                }
                
                // Return to browse
                currentState = STATE_BROWSE;
                display.showBrowse(patches, patchCount, selectedPatch);
            }
            
            // Handle long press - settings (future feature)
            if (encoder.wasButtonLongPressed()) {
                Serial.println("Long press detected (settings not implemented)");
            }
            
            break;
        }
        
        case STATE_SENDING: {
            // Progress is handled in callback
            // Cancellation is handled in callback
            break;
        }
        
        case STATE_ERROR: {
            // Wait for button press to retry
            if (encoder.wasButtonClicked()) {
                ESP.restart();
            }
            break;
        }
        
        default:
            break;
    }
    
    delay(10);
}
