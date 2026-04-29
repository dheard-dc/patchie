#ifndef ENCODER_H
#define ENCODER_H

#include <Arduino.h>
#include <ESP32Encoder.h>
#include "config.h"

class EncoderHandler {
private:
    ESP32Encoder encoder;
    int32_t lastPosition;
    unsigned long buttonPressTime;
    bool buttonWasPressed;
    bool longPressTriggered;
    
public:
    EncoderHandler();
    void begin();
    void update();
    
    // Get position change since last call
    int32_t getPositionChange();
    
    // Button state
    bool isButtonPressed();
    bool wasButtonClicked();
    bool wasButtonLongPressed();
    
    // Reset
    void resetPosition();
};

#endif // ENCODER_H
