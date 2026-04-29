#ifndef MIDI_HANDLER_H
#define MIDI_HANDLER_H

#include <Arduino.h>
#include <HardwareSerial.h>
#include <FS.h>
#include <SD.h>
#include "config.h"

class MIDIHandler {
private:
    HardwareSerial midiSerial;
    uint8_t deviceID;
    uint8_t modelID;
    unsigned long lastByteTime;
    
    // Calculate Roland checksum
    uint8_t calculateChecksum(const uint8_t* data, size_t length);
    
public:
    MIDIHandler();
    void begin();
    void setDeviceID(uint8_t id);
    
    // Send raw SysEx message
    bool sendSysEx(const uint8_t* data, size_t length);
    
    // Send SysEx with checksum calculation
    bool sendRolandSysEx(const uint8_t* address, const uint8_t* data, size_t dataLength);
    
    // Send file byte by byte with progress callback
    typedef void (*ProgressCallback)(size_t current, size_t total);
    bool sendFile(File& file, ProgressCallback callback = nullptr);
};

#endif // MIDI_HANDLER_H
