# PATCHIE - Roland S-10 Patch Manager

![PATCHIE](https://img.shields.io/badge/ESP32-T--Display-blue)
![MIDI](https://img.shields.io/badge/MIDI-SysEx-green)
![License](https://img.shields.io/badge/license-MIT-orange)

**PATCHIE** is an ESP32-based patch manager for the Roland S-10 sampler. Browse and send patches stored on an SD card directly to your S-10 via MIDI.

## ✨ Features

- 📁 Browse patches from SD card
- 📤 Send SysEx patches to Roland S-10
- 📊 Real-time progress display
- 🎛️ Rotary encoder navigation
- 🖥️ 135x240 TFT display
- ⚡ Fast MIDI transmission (31,250 baud)
- ✅ Roland checksum validation

## 🔧 Hardware Requirements

### Components
- **ESP32 T-Display (TTGO)** - Built-in ST7789 TFT (135x240)
- **Rotary Encoder** - KY-040 or similar with push button
- **MicroSD Card Module** - SPI interface
- **MIDI Interface Circuit** - 5-pin DIN MIDI OUT

### Pin Connections

```
T-Display Built-in:
├─ TFT Display (pre-configured)
└─ USB-C (power & programming)

Rotary Encoder:
├─ CLK → GPIO 25
├─ DT  → GPIO 26
├─ SW  → GPIO 27
├─ VCC → 3.3V
└─ GND → GND

MicroSD Card Module:
├─ CS   → GPIO 13
├─ MOSI → GPIO 15
├─ MISO → GPIO 2
├─ SCK  → GPIO 14
├─ VCC  → 3.3V
└─ GND  → GND

MIDI Interface:
├─ TX  → GPIO 17 (UART2)
└─ OUT → 5-pin DIN connector
```

### MIDI Interface Circuit

For proper MIDI output, you need a simple optocoupler circuit:

```
     ESP32 GPIO17
         │
         ├──[220Ω]──┐
         │          │
         │      ┌───┴────┐
         │      │ 6N138  │
         └──────┤1      8├─── +5V
                │        │
           GND──┤5      6├───[220Ω]─── MIDI Pin 5
                │        │             (Current Source)
           GND──┤  3   4 ├──────────── MIDI Pin 4
                └────────┘             (Current Sink)
                
    MIDI DIN-5 Connector:
    Pin 4: Current Sink
    Pin 5: Current Source
    Pin 2: Shield/GND (optional)
```

## 💾 SD Card Setup

1. Format SD card as FAT32
2. Create a `/patches` directory (optional)
3. Copy `.syx` files to SD card
4. Patch files should be Roland S-10 compatible SysEx format

### Example Directory Structure
```
SD CARD ROOT
├─ patches/
│  ├─ L-107 041 Strings.syx
│  ├─ L-107 042 Strings Variation.syx
│  └─ L-107 043 Violin.syx
└─ (or place .syx files in root)
```

## 📦 Installation

### 1. Prerequisites
- [PlatformIO](https://platformio.org/) (recommended) or Arduino IDE
- USB-C cable for programming
- Python 3.x (for data scripts, optional)

### 2. Build & Upload

```bash
# Clone repository
git clone <repository-url>
cd patchie

# Build with PlatformIO
pio run

# Upload to T-Display
pio run --target upload

# Monitor serial output
pio device monitor
```

### 3. Arduino IDE Setup (Alternative)

1. Install ESP32 board support
2. Install libraries:
   - TFT_eSPI
   - ESP32Encoder
3. Configure TFT_eSPI for T-Display (see `platformio.ini` build flags)
4. Open `src/main.cpp` and upload

## 🎮 Usage

### Power On
1. Insert SD card with patches
2. Connect USB-C power
3. **PATCHIE** splash screen appears
4. Patch list displays automatically

### Browse Patches
- **Rotate encoder CW/CCW**: Scroll through patches
- Display shows:
  - Patch name
  - File size
  - Total patches available

### Send Patch
1. Select desired patch
2. **Press encoder button** (short press)
3. Transmission begins
4. Progress bar shows:
   - Percentage complete
   - Bytes transferred
   - Estimated time remaining
5. **Hold button (2s)** to cancel during send

### After Sending
- **SUCCESS** message displays
- Returns to browse mode
- Select next patch to send

## 🔬 Technical Details

### MIDI Implementation
- **Baud Rate**: 31,250 bps
- **Protocol**: Roland SysEx format
- **Manufacturer ID**: 0x41 (Roland)
- **Model ID**: 0x10 (S-10)
- **Command**: 0x12 (Data Set/DT1)

### SysEx Format
```
F0 41 [DevID] 10 12 [Addr1] [Addr2] [Addr3] [Data...] [ChkSum] F7

Where:
- F0: SysEx Start
- 41: Roland Manufacturer ID
- DevID: Device ID (00 = any device)
- 10: S-10 Model ID
- 12: Data Set command
- Address: 3-byte memory address
- Data: Variable length patch data
- ChkSum: Roland checksum
- F7: SysEx End
```

### Roland Checksum Calculation
```cpp
sum = 0;
for each byte in (address + data):
    sum = (sum + byte) & 0x7F;
checksum = (128 - sum) & 0x7F;
```

### Transmission Timing
- **Byte time**: ~320µs per byte at 31,250 baud
- **Inter-message delay**: 10ms between SysEx messages
- **Typical 280KB patch**: ~90-120 seconds

### Memory Management
- SD card reads in 512-byte chunks
- Streaming transmission (no full file buffering)
- Minimal RAM usage (~10KB for patch list)

## 📁 Project Structure

```
patchie/
├── platformio.ini       # PlatformIO configuration
├── README.md           # This file
├── src/
│   ├── main.cpp        # Main application logic
│   ├── config.h        # Pin definitions & constants
│   ├── midi_handler.*  # MIDI SysEx transmission
│   ├── sd_manager.*    # SD card file operations
│   ├── display.*       # TFT display management
│   └── encoder.*       # Rotary encoder input
├── docs/
│   ├── S-10_OM.pdf     # S-10 Owner's Manual
│   └── sysex-tutorial.md # Roland SysEx reference
└── patch_library/
    └── L-107/          # Example patches
```

## 🐛 Troubleshooting

### SD Card Not Detected
- ✅ Check wiring (especially CS pin)
- ✅ Verify SD card is FAT32 formatted
- ✅ Try different SD card
- ✅ Check serial monitor for errors

### No Patches Found
- ✅ Ensure `.syx` files are on SD card
- ✅ Files can be in root or `/patches` directory
- ✅ Check file extensions (.syx or .SYX)

### Display Issues
- ✅ TFT_eSPI library configured for T-Display
- ✅ Check build flags in `platformio.ini`
- ✅ Verify display brightness (adjust in config.h)

### MIDI Not Sending
- ✅ Verify MIDI circuit (check optocoupler)
- ✅ Test with MIDI monitor software
- ✅ Check S-10 MIDI settings (Device ID = 00)
- ✅ Ensure proper 5V supply for MIDI circuit

### Encoder Not Responding
- ✅ Check CLK/DT/SW wiring
- ✅ Verify internal pullups enabled
- ✅ Test button separately (should be LOW when pressed)

## ⚙️ Configuration

Edit `src/config.h` to customize:

```cpp
// MIDI Settings
#define MIDI_BAUD 31250
#define DEFAULT_DEVICE_ID 0x00
#define SYSEX_DELAY_MS 10

// Display
#define SCREEN_BRIGHTNESS 200
#define LONG_PRESS_MS 2000

// File System
#define PATCH_DIR "/patches"
#define MAX_PATCHES 100
```

## 🚀 Future Enhancements

- [ ] Receive patches FROM S-10 (backup)
- [ ] Organize patches into banks/categories
- [ ] Search/filter patches
- [ ] Settings menu (MIDI channel, device ID)
- [ ] Batch send multiple patches
- [ ] Patch preview/metadata display
- [ ] WiFi patch downloads
- [ ] Battery level indicator

## 📚 References

- [Roland S-10 Owner's Manual](docs/S-10_OM.pdf)
- [Roland SysEx Tutorial](docs/sysex-tutorial.md)
- [MIDI Specification](https://www.midi.org/specifications)
- [TFT_eSPI Library](https://github.com/Bodmer/TFT_eSPI)

## 📄 License

MIT License - See LICENSE file for details

## 🤝 Contributing

Contributions welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Test on hardware
4. Submit pull request

## 💬 Support

For issues or questions:
- Open an issue on GitHub
- Check troubleshooting section
- Review S-10 manual for MIDI details

---

**Made with ❤️ for vintage sampler enthusiasts**

*Compatible with Roland S-10, S-50, S-550, W-30, and other Roland samplers using similar SysEx format*
