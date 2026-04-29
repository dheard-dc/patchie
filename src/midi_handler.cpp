#include "midi_handler.h"

MIDIHandler::MIDIHandler() 
    : midiSerial(2), 
      deviceID(DEFAULT_DEVICE_ID), 
      modelID(S10_MODEL_ID),
      lastByteTime(0) {
}

void MIDIHandler::begin() {
    midiSerial.begin(MIDI_BAUD, SERIAL_8N1, MIDI_RX, MIDI_TX);
    Serial.println("MIDI Handler initialized at 31250 baud");
}

void MIDIHandler::setDeviceID(uint8_t id) {
    deviceID = id;
}

uint8_t MIDIHandler::calculateChecksum(const uint8_t* data, size_t length) {
    uint8_t sum = 0;
    for (size_t i = 0; i < length; i++) {
        sum = (sum + data[i]) & 0x7F;  // Keep in 7-bit range
    }
    return (128 - sum) & 0x7F;
}

bool MIDIHandler::sendSysEx(const uint8_t* data, size_t length) {
    if (length == 0) return false;
    
    // Send each byte
    for (size_t i = 0; i < length; i++) {
        midiSerial.write(data[i]);
        
        // Small delay for MIDI transmission
        delayMicroseconds(320);  // ~320µs per byte at 31250 baud
    }
    
    midiSerial.flush();
    return true;
}

bool MIDIHandler::sendRolandSysEx(const uint8_t* address, const uint8_t* data, size_t dataLength) {
    // Build Roland SysEx message
    // F0 41 [DevID] [Model] 12 [Addr1] [Addr2] [Addr3] [Data...] [ChkSum] F7
    
    size_t msgLength = 9 + dataLength;  // Header(5) + Addr(3) + Data + Checksum + End
    uint8_t* message = new uint8_t[msgLength];
    
    if (!message) {
        Serial.println("Failed to allocate message buffer");
        return false;
    }
    
    // Build message
    message[0] = SYSEX_START;
    message[1] = ROLAND_MFG_ID;
    message[2] = deviceID;
    message[3] = modelID;
    message[4] = ROLAND_DT1;
    message[5] = address[0];
    message[6] = address[1];
    message[7] = address[2];
    
    // Copy data
    memcpy(&message[8], data, dataLength);
    
    // Calculate checksum (address + data)
    uint8_t checksumData[dataLength + 3];
    memcpy(checksumData, address, 3);
    memcpy(&checksumData[3], data, dataLength);
    uint8_t checksum = calculateChecksum(checksumData, dataLength + 3);
    
    message[8 + dataLength] = checksum;
    message[9 + dataLength] = SYSEX_END;
    
    // Send message
    bool result = sendSysEx(message, msgLength);
    
    delete[] message;
    return result;
}

bool MIDIHandler::sendFile(File& file, ProgressCallback callback) {
    if (!file) {
        Serial.println("Invalid file handle");
        return false;
    }
    
    size_t fileSize = file.size();
    size_t bytesRead = 0;
    uint8_t buffer[BUFFER_SIZE];
    
    Serial.printf("Sending file: %d bytes\n", fileSize);
    
    file.seek(0);  // Start from beginning
    
    bool inSysEx = false;
    unsigned long lastMessageTime = 0;
    
    while (file.available()) {
        size_t toRead = min((size_t)BUFFER_SIZE, (size_t)file.available());
        size_t read = file.read(buffer, toRead);
        
        if (read == 0) break;
        
        // Send buffer byte by byte, respecting SysEx message boundaries
        for (size_t i = 0; i < read; i++) {
            uint8_t byte = buffer[i];
            
            // Check for SysEx start
            if (byte == SYSEX_START) {
                inSysEx = true;
                
                // Add delay between SysEx messages (except first)
                if (lastMessageTime > 0) {
                    unsigned long elapsed = millis() - lastMessageTime;
                    if (elapsed < SYSEX_DELAY_MS) {
                        delay(SYSEX_DELAY_MS - elapsed);
                    }
                }
            }
            
            // Send byte
            midiSerial.write(byte);
            delayMicroseconds(320);
            
            // Check for SysEx end
            if (byte == SYSEX_END && inSysEx) {
                inSysEx = false;
                lastMessageTime = millis();
            }
            
            bytesRead++;
            
            // Progress callback every 1KB
            if (callback && bytesRead % 1024 == 0) {
                callback(bytesRead, fileSize);
            }
        }
    }
    
    midiSerial.flush();
    
    // Final progress callback
    if (callback) {
        callback(bytesRead, fileSize);
    }
    
    Serial.printf("Sent %d bytes\n", bytesRead);
    return bytesRead == fileSize;
}
