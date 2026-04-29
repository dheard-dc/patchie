#ifndef CONFIG_H
#define CONFIG_H

// ===== Pin Definitions =====

// T-Display Built-in (TFT_eSPI configured via build flags)
#define TFT_BL    4

// Rotary Encoder
#define ENCODER_CLK  25
#define ENCODER_DT   26
#define ENCODER_SW   27

// SD Card (SPI)
#define SD_CS    13
#define SD_MOSI  15
#define SD_MISO  2
#define SD_SCK   14

// MIDI (UART2)
#define MIDI_TX  17
#define MIDI_RX  16  // Not used for sending only
#define MIDI_BAUD 31250

// ===== Configuration Constants =====

// Display
#define SCREEN_WIDTH    135
#define SCREEN_HEIGHT   240
#define SCREEN_BRIGHTNESS 200
#define LONG_PRESS_MS   2000

// MIDI
#define ROLAND_MFG_ID   0x41
#define S10_MODEL_ID    0x10
#define DEFAULT_DEVICE_ID 0x00
#define SYSEX_START     0xF0
#define SYSEX_END       0xF7
#define ROLAND_DT1      0x12  // Data Set command
#define ROLAND_RQ1      0x11  // Data Request command

// Timing
#define SYSEX_DELAY_MS  10    // Delay between SysEx messages
#define BUFFER_SIZE     512   // SD card read buffer

// File System
#define PATCH_DIR       "/patches"
#define MAX_FILENAME    64
#define MAX_PATCHES     100

#endif // CONFIG_H
