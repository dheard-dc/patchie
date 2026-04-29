#include "encoder.h"

EncoderHandler::EncoderHandler() 
    : lastPosition(0), 
      buttonPressTime(0), 
      buttonWasPressed(false),
      longPressTriggered(false) {
}

void EncoderHandler::begin() {
    // Setup encoder
    ESP32Encoder::useInternalWeakPullResistors = UP;
    encoder.attachHalfQuad(ENCODER_DT, ENCODER_CLK);
    encoder.clearCount();
    
    // Setup button
    pinMode(ENCODER_SW, INPUT_PULLUP);
    
    Serial.println("Encoder initialized");
}

void EncoderHandler::update() {
    // Button handling with debounce
    bool buttonState = digitalRead(ENCODER_SW) == LOW;  // Active low
    
    if (buttonState && !buttonWasPressed) {
        // Button just pressed
        buttonPressTime = millis();
        buttonWasPressed = true;
        longPressTriggered = false;
    } else if (buttonState && buttonWasPressed) {
        // Button held - check for long press
        if (!longPressTriggered && (millis() - buttonPressTime > LONG_PRESS_MS)) {
            longPressTriggered = true;
        }
    } else if (!buttonState && buttonWasPressed) {
        // Button released
        buttonWasPressed = false;
    }
}

int32_t EncoderHandler::getPositionChange() {
    int32_t currentPosition = encoder.getCount();
    int32_t change = currentPosition - lastPosition;
    lastPosition = currentPosition;
    return change;
}

bool EncoderHandler::isButtonPressed() {
    return buttonWasPressed;
}

bool EncoderHandler::wasButtonClicked() {
    // Check for short press (button released before long press threshold)
    if (!buttonWasPressed && buttonPressTime > 0 && !longPressTriggered) {
        unsigned long pressDuration = millis() - buttonPressTime;
        if (pressDuration < LONG_PRESS_MS && pressDuration > 50) {  // Debounce
            buttonPressTime = 0;
            return true;
        }
    }
    return false;
}

bool EncoderHandler::wasButtonLongPressed() {
    if (longPressTriggered) {
        longPressTriggered = false;
        buttonPressTime = 0;
        return true;
    }
    return false;
}

void EncoderHandler::resetPosition() {
    encoder.clearCount();
    lastPosition = 0;
}
