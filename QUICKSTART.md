# PATCHIE Quick Start Guide

## 🚀 Get Started in 5 Minutes

### Step 1: Hardware Setup

#### Wire the Rotary Encoder
```
Encoder → T-Display
CLK  →  GPIO 25
DT   →  GPIO 26
SW   →  GPIO 27
VCC  →  3.3V
GND  →  GND
```

#### Wire the SD Card Module
```
SD Module → T-Display
CS   →  GPIO 13
MOSI →  GPIO 15
MISO →  GPIO 2
SCK  →  GPIO 14
VCC  →  3.3V
GND  →  GND
```

#### Wire MIDI Interface (see README for circuit)
```
UART2 TX (GPIO 17) → 6N138 Optocoupler → 5-pin DIN
```

### Step 2: Prepare SD Card

1. Format SD card as **FAT32**
2. Copy your `.syx` patches to the card:
   - Put them in `/patches/` directory, OR
   - Put them in root directory

Example:
```
📁 SD CARD
└── patches/
    ├── L-107 041 Strings.syx
    ├── L-107 042 Strings Variation.syx
    └── L-107 043 Violin.syx
```

### Step 3: Build & Upload

```bash
# Install PlatformIO if needed
pip install platformio

# Navigate to project
cd patchie

# Build
pio run

# Upload (connect T-Display via USB)
pio run --target upload

# Monitor serial output (optional)
pio device monitor
```

### Step 4: First Use

1. **Insert SD card** into SD module
2. **Power on** T-Display (USB-C)
3. **Watch display**:
   - Splash screen appears
   - Patch list loads
4. **Test encoder**:
   - Rotate to scroll patches
   - Press to send
5. **Connect MIDI** to S-10

## 🎮 Controls

### Browse Mode
- **Rotate CW/CCW**: Scroll through patches
- **Short Press**: Send selected patch
- **Long Press (2s)**: Settings (future)

### Sending Mode
- **Progress bar** shows transfer status
- **Hold Button (2s)**: Cancel transmission

## ⚡ Quick Checks

### ✅ SD Card Working?
```
Look for serial output:
> SD Card Type: SDHC
> SD Card Size: 16384MB
> Found 6 patches
```

### ✅ Display Working?
- Splash screen shows "PATCHIE"
- Patch list appears
- Bright and readable

### ✅ Encoder Working?
- Rotate: List scrolls
- Press: Sends patch
- Serial shows: "Selected: [patch name]"

### ✅ MIDI Working?
- Use MIDI monitor software to verify output
- Check S-10 receives data
- Verify optocoupler has 5V supply

## 🐛 Troubleshooting

### "SD Card initialization failed!"
- Check wiring (especially CS pin = GPIO 13)
- Verify SD card is FAT32
- Try different SD card

### "No patches found"
- Ensure files are `.syx` extension
- Files can be in root or `/patches/` directory
- Check serial monitor for file scan results

### Encoder Not Responding
- Verify connections: CLK=25, DT=26, SW=27
- Check 3.3V power
- Test button separately (LOW when pressed)

### Display Blank
- Check USB power connected
- Backlight pin = GPIO 4
- TFT_eSPI configured in platformio.ini

### MIDI Not Sending
- Verify MIDI circuit (6N138 optocoupler)
- Check 5V supply to optocoupler
- Test with MIDI monitor software first
- S-10 Device ID should be 00 (default)

## 📊 Serial Monitor Output

Expected output on startup:
```
================================
PATCHIE - Roland S-10 Manager
================================

Display initialized
Encoder initialized
MIDI Handler initialized at 31250 baud
Initializing SD card...
SD Card Type: SDHC
SD Card Size: 16384MB
Found: L-107 041 Strings (282986 bytes)
Found: L-107 042 Strings Variation (141493 bytes)
...
Found 6 patches
Ready!
```

When sending:
```
Selected: L-107 041 Strings
Sending patch: L-107 041 Strings Section 1 A-B-C-D Strings 1.syx
Sending file: 282986 bytes
Sent 282986 bytes
Sent successfully in 93 seconds
```

## 🎯 Tips

### Performance
- 280KB patch = ~90-120 seconds
- Progress updates every 1KB
- 10ms delay between SysEx messages

### Best Practices
- Keep SD card defragmented
- Use quality SD card (Class 10+)
- Stable 5V supply for MIDI circuit
- Test patches one at a time first

### File Naming
- Descriptive names display better
- Keep under 60 characters
- Use spaces or dashes (not underscores)

## 🔧 Advanced Configuration

Edit `src/config.h`:

```cpp
// Faster transmission (experimental)
#define SYSEX_DELAY_MS 5  // Default: 10ms

// More patches
#define MAX_PATCHES 200  // Default: 100

// Brighter display
#define SCREEN_BRIGHTNESS 255  // Default: 200
```

## 📞 Need Help?

1. Check serial monitor output
2. Review wiring connections
3. Test each component separately
4. See full README.md for details
5. Open GitHub issue with:
   - Serial output
   - Hardware setup photo
   - SD card contents

## ✨ Next Steps

Once working:
- **Organize** patches into subdirectories
- **Test** different patch types
- **Monitor** S-10 behavior during receive
- **Backup** your patches!

---

**You're ready to manage S-10 patches like a pro!** 🎵
