# Smart City Maps - Firmware

Embedded firmware for the Smart City Maps project, designed for **XIAO ESP32S3** microcontroller with **reTerminal E1002** and a 7.3" 7-color E-Paper display. The device automatically fetches and displays location-based maps from GitHub repositories with optimized power management through deep sleep functionality.

## 🔧 Hardware Requirements

### Main Components
- **XIAO ESP32S3** - Seeed Studio compact ESP32-S3 module
- **reTerminal E1002** - Display extension board
- **[7.3" E-Paper Display](https://www.seeedstudio.com/7-3-Seven-Color-ePaper-Display-with-800x480-Pixels-p-5787.html)** (800x480, 7-color ACeP technology)
  - Driver: GxEPD2_730c_GDEP073E01
  - Colors: Black, White, Green, Blue, Red, Yellow, Orange

### Pin Configuration (XIAO ESP32S3 + reTerminal E1002)
```cpp
// E-Paper Display GPIO Configuration (SPI)
#define EPD_SCK_PIN     7   // GPIO7 - SPI Clock
#define EPD_MOSI_PIN    9   // GPIO9 - SPI MOSI (Data In)
#define EPD_CS_PIN      10  // GPIO10 - Chip Select (SPI)
#define EPD_DC_PIN      11  // GPIO11 - Data/Command selection
#define EPD_RST_PIN     12  // GPIO12 - Reset pin
#define EPD_BUSY_PIN    13  // GPIO13 - Busy signal from display

// Button Configuration
#define BUTTON_PIN      4   // GPIO4 - KEY1 button for city switching
```

## ⚡ Features

### Core Functionality
- **City Selection via Button**: Switch between available cities using the KEY1 button
- **Automatic Map Updates**: Fetches images from the Smart City Maps GitHub repository
- **Web Configuration Portal**: Easy setup via WiFi hotspot when not configured
- **Deep Sleep Power Management**:
    - **Active Hours**: 7:00-22:00 (30-minute sleep cycles)
    - **Inactive Hours**: 22:00-7:00 (9-hour sleep cycles)
- **E-Paper Optimization**: 7-color display using GxEPD2 library
- **Time Synchronization**: NTP-based scheduling for optimal wake times
- **Custom "No WiFi" Image**: Displays helpful information when WiFi is unavailable

### Available Cities (Pre-configured)
- Vienna, Austria
- Shenzhen, China

*More cities can be added by modifying `config.h`*

## 🚀 Quick Start

### Prerequisites
- **PlatformIO** (recommended) or Arduino IDE
- **USB-C Cable** for programming the XIAO ESP32S3

### Installation

1. **Clone the Repository**:
   ```bash
   git clone https://github.com/JGAguado/Smart_City_Maps.git
   cd Smart_City_Maps/Firmware/
   ```

2. **Install PlatformIO** (if not already installed):
   - [PlatformIO IDE](https://platformio.org/install/ide?install=vscode) (VS Code extension recommended)
   - Or use PlatformIO Core CLI

3. **Configure Default Settings** (Optional):
   Edit `include/config.h` to pre-configure your device:
   ```cpp
   #define DEFAULT_WIFI_SSID       "YourWiFiName"
   #define DEFAULT_WIFI_PASSWORD   "YourPassword"
   #define DEFAULT_GITHUB_REPO     "JGAguado/Smart_City_Maps"
   #define DEFAULT_GITHUB_PATH     "Server/Maps/Vienna_Austria.png"
   ```

4. **Build and Upload**:
   ```bash
   pio run -t upload      # Build and upload firmware
   pio device monitor     # Monitor serial output
   ```

### First Time Setup (Configuration Portal)

If you didn't configure defaults or want to change settings:

1. **Power On**: The device will display "No WiFi" image and create a hotspot
2. **Connect**: Join WiFi network **"SmartCityMaps"** with password **"Welcome2025"**
3. **Configure**: Open browser to `http://192.168.4.1`
4. **Enter Details**:
   - Your WiFi SSID and password
   - Select a city from the dropdown
5. **Save**: Device will restart and connect to your WiFi

See [QUICK_START.md](QUICK_START.md) for detailed configuration instructions.

## 📁 Project Structure

```
Firmware/
├── platformio.ini              # PlatformIO configuration (ESP32S3)
├── README.md                   # This file
├── QUICK_START.md             # Configuration portal guide
├── convert_image.py           # Python script to convert images to e-paper format
├── test_display.cpp           # Display testing utilities
├── include/                   # Header files
│   ├── config.h              #   - Hardware pins and system configuration
│   ├── display_handler.h     #   - E-paper display management (GxEPD2)
│   ├── github_fetcher.h      #   - Image downloading from GitHub
│   ├── battery_monitor.h     #   - Battery monitoring (disabled for E1002)
│   ├── config_manager.h      #   - Configuration storage (EEPROM)
│   ├── web_server.h         #   - WiFi configuration web interface
│   ├── qr_code.h            #   - QR code generation for WiFi setup
│   ├── serial_config.h      #   - USB CDC serial configuration
│   └── utils.h              #   - Utility functions
├── src/                      # Source files
│   ├── main.cpp             #   - Main program with deep sleep logic
│   ├── display_handler.cpp  #   - GxEPD2 display implementation
│   ├── github_fetcher.cpp   #   - HTTPS GitHub API client
│   ├── battery_monitor.cpp  #   - MAX17048 fuel gauge (disabled)
│   ├── config_manager.cpp   #   - EEPROM configuration manager
│   ├── web_server.cpp       #   - Captive portal web server
│   ├── qr_code.cpp         #   - WiFi QR code generator
│   └── utils.cpp           #   - Helper and utility functions
└── assets/                  # Asset files
    ├── no_wifi_image.h     #   - "No WiFi" display image
    └── README.md           #   - Asset documentation
```

## ⚙️ Configuration

### System Settings (`config.h`)

The main configuration file contains all hardware and network settings:

```cpp
// Network Configuration
#define AP_SSID         "SmartCityMaps"
#define AP_PASSWORD     "Welcome2025"
#define CONFIG_TIMEOUT  300000  // 5 minutes timeout for configuration

// GitHub Configuration
#define GITHUB_HOST     "raw.githubusercontent.com"
#define GITHUB_PORT     443
#define MAX_IMAGE_SIZE  200000  // 200KB max image size

// Deep Sleep Configuration
#define ACTIVE_HOURS_SLEEP_MIN   30  // 30 minutes during day
#define INACTIVE_HOURS_SLEEP_H   9   // 9 hours during night

// Available Cities
#define NUM_CITIES      2
const char* const CITY_NAMES[NUM_CITIES] = {
    "Vienna, Austria",
    "Shenzhen, China"
};

const char* const CITY_PATHS[NUM_CITIES] = {
    "Server/Maps/Vienna_Austria.png",
    "Server/Maps/Shenzhen_China.png"
};
```

### Default Configuration (Optional Pre-configuration)

You can pre-configure the device by editing these values in `config.h`:

```cpp
// WiFi Configuration
#define DEFAULT_WIFI_SSID       "MyHomeWiFi"
#define DEFAULT_WIFI_PASSWORD   "MyPassword123"

// GitHub Repository (fixed to Smart City Maps)
#define DEFAULT_GITHUB_REPO     "JGAguado/Smart_City_Maps"

// Default city map to display
#define DEFAULT_GITHUB_PATH     "Server/Maps/Vienna_Austria.png"

// Force default config (skip web portal)
#define FORCE_DEFAULT_CONFIG    false

// Show default config on startup
#define SHOW_DEFAULT_CONFIG     true
```

### Runtime Configuration (EEPROM)

The device stores configuration in EEPROM at these addresses:
- **0-63**: WiFi SSID
- **64-127**: WiFi Password
- **128-191**: GitHub Repository
- **192-255**: GitHub Image Path
- **256-259**: Configuration validation flag
- **260-263**: Current city index

Configuration persists across power cycles and can be updated via:
1. Web configuration portal
2. Button press to cycle through cities
3. Serial commands (if enabled)

## 🔋 Power Management

### Deep Sleep Operation

The firmware implements intelligent power management to extend battery life:

**Normal Operation Cycle:**
1. **Wake Up**: Device wakes from deep sleep
2. **WiFi Connect**: Attempts to connect to configured network (60s timeout)
3. **Time Sync**: Synchronizes with NTP servers for accurate scheduling
4. **Image Fetch**: Downloads latest map image from GitHub via HTTPS
5. **Display Update**: Renders image on 7.3" e-paper display
6. **Sleep Calculation**: Determines next wake time based on current hour
7. **Deep Sleep**: Enters low-power mode until next update

### Sleep Duration Logic

```cpp
bool isActiveHours() {
    // Active hours: 7:00 AM - 10:00 PM (30-minute updates)
    // Inactive hours: 10:00 PM - 7:00 AM (9-hour sleep)
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo)) return true;
    
    int hour = timeinfo.tm_hour;
    return (hour >= 7 && hour < 22);
}
```

**Sleep Periods:**
- **07:00 - 22:00**: 30-minute sleep cycles (frequent updates during day)
- **22:00 - 07:00**: 9-hour sleep (minimal power usage at night)

### Power Consumption Estimates

- **Active Mode** (WiFi + Display): ~80-150mA for 30-60 seconds
- **Deep Sleep Mode**: ~10-50µA (minimal power drain)
- **E-Paper Display**: 0mA when idle (maintains image without power)

### Button Wake-Up

The KEY1 button (GPIO4) can wake the device from deep sleep:
- Press button → Device wakes → Cycles to next city → Updates display → Returns to sleep


## 📡 GitHub Integration

### Image Fetching Process

The device downloads map images directly from GitHub using HTTPS:

1. **HTTPS Connection**: Secure connection to `raw.githubusercontent.com:443`
2. **Repository Access**: Downloads from public repositories (no authentication needed)
5. **Size Validation**: Ensures image fits within 200KB size limit
6. **Display Update**: Direct rendering to e-paper display

### Fixed Repository Structure

The firmware is configured to use the **JGAguado/Smart_City_Maps** repository:

```
JGAguado/Smart_City_Maps/
├── Server/
│   └── Maps/
│       ├── Vienna_Austria.png     # Pre-configured city
│       ├── Shenzhen_China.png     # Pre-configured city
│       └── [Your_City].png        # Add more cities here
```

### Supported Image Formats

- **Resolution**: 800x480 pixels (matches display)
- **Size Limit**: 200KB maximum (configurable in `config.h`)
- **Colors**: Automatically mapped to 7-color e-paper palette:
  - Black, White, Green, Blue, Red, Yellow, Orange
- **Repository**: Must be publicly accessible (no authentication)

### Adding New Cities

To add a new city map:

1. **Add Image**: Upload your 800x480 PNG to `Server/Maps/` in the repository
2. **Update Firmware**: Edit `include/config.h`:
   ```cpp
   #define NUM_CITIES      3  // Increment count
   const char* const CITY_NAMES[NUM_CITIES] = {
       "Vienna, Austria",
       "Shenzhen, China",
       "New York, USA"  // Add new city
   };
   
   const char* const CITY_PATHS[NUM_CITIES] = {
       "Server/Maps/Vienna_Austria.png",
       "Server/Maps/Shenzhen_China.png",
       "Server/Maps/NewYork_USA.png"  // Add path
   };
   ```
3. **Update Web Server**: Optionally update `src/web_server.cpp` to add the city to the dropdown
4. **Rebuild & Upload**: Flash the updated firmware to your device

## 🔧 Development

### PlatformIO Configuration

The project uses PlatformIO with the following configuration (`platformio.ini`):

```ini
[env:xiao-esp32s3]
platform = espressif32
board = seeed_xiao_esp32s3
framework = arduino
monitor_speed = 115200
monitor_filters = esp32_exception_decoder
upload_speed = 921600
upload_protocol = esptool

build_flags = 
    -DCORE_DEBUG_LEVEL=1
    -DCONFIG_ARDUHAL_LOG_COLORS
    -DBOARD_HAS_PSRAM
    -Os
    -DARDUINO_USB_MODE=1
    -DARDUINO_USB_CDC_ON_BOOT=0

lib_deps = 
    bblanchon/ArduinoJson@^7.0.4
    zinggjm/GxEPD2@^1.5.9
```

### Dependencies

- **ArduinoJson** (7.0.4+): JSON parsing for configuration and API responses
- **GxEPD2** (1.5.9+): E-paper display driver library supporting 7-color displays
- **Arduino Framework**: Core ESP32 libraries for WiFi, HTTPS, and peripherals

### Serial Debugging

The firmware uses USB CDC serial output for debugging:

```bash
# Monitor serial output
pio device monitor

# Or with baud rate specification
pio device monitor -b 115200
```

**Key Serial Output:**
- Device startup and initialization
- WiFi connection status
- GitHub fetch progress
- Display update status
- Deep sleep timing information
- Error messages and diagnostics

### Building and Uploading

```bash
# Clean build
pio run -t clean

# Build firmware
pio run

# Upload to device
pio run -t upload

# Build + Upload + Monitor
pio run -t upload && pio device monitor

# Upload filesystem (if needed)
pio run -t uploadfs
```

## 🧪 Testing

### Display Test

A test file is included for verifying display functionality:

```bash
# The test_display.cpp file contains test patterns and functions
# To use it, temporarily modify main.cpp to call test functions
```

### Image Conversion

Use `convert_image.py` to prepare images for the display:

```bash
# Convert PNG to e-paper format
python convert_image.py input_image.png output_image.png
```

## 🐛 Troubleshooting

### Device Won't Connect to WiFi

**Symptoms**: Device shows "No WiFi" image and creates hotspot

**Solutions**:
- Verify WiFi credentials in configuration
- Ensure WiFi is 2.4GHz (ESP32S3 doesn't support 5GHz)
- Check WiFi signal strength
- Try moving device closer to router
- Verify network doesn't have MAC filtering enabled

### Display Not Updating

**Symptoms**: Display shows old image or blank screen

**Solutions**:
- Check serial output for error messages
- Verify GitHub repository and image path are correct
- Ensure images are accessible publicly
- Check image size (must be <200KB)
- Verify display connections to reTerminal E1002
- Try power cycling the device

### Configuration Portal Not Accessible

**Symptoms**: Can't connect to SmartCityMaps WiFi or access 192.168.4.1

**Solutions**:
- Wait 2 minutes for device to enter config mode
- Disable mobile data on phone
- Try different device (phone/laptop)
- Check that you're connecting to the correct SSID
- Reset device and try again

### Deep Sleep Issues

**Symptoms**: Device doesn't wake up or wakes too frequently

**Solutions**:
- Check serial output for sleep duration calculations
- Verify NTP time synchronization is working
- Check `ACTIVE_HOURS_SLEEP_MIN` and `INACTIVE_HOURS_SLEEP_H` in config.h
- Ensure device has accurate time (requires internet connection)

### Image Appears Distorted or Wrong Colors

**Symptoms**: Map displays with incorrect colors or artifacts

**Solutions**:
- Verify image is 800x480 pixels
- Ensure PNG format is RGB (not indexed color)
- Check that image colors map well to 7-color palette
- Try reconverting the image with better color mapping
- Verify display is GxEPD2_730c_GDEP073E01 compatible

## 📝 License

This firmware is part of the Smart City Maps project. See the main repository for license information.

## 🤝 Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create a feature branch
3. Test your changes thoroughly
4. Submit a pull request

## 📧 Support

For issues, questions, or suggestions:
- Open an issue on the GitHub repository
- Check existing documentation and issues first
- Include serial output and hardware details when reporting problems

## 🙏 Acknowledgments

- **GxEPD2 Library**: ZinggJM for the excellent e-paper display library
- **Seeed Studio**: For the XIAO ESP32S3 and reTerminal E1002 hardware
- **Smart City Maps Community**: For feedback and contributions

---

**Version**: 2.0.0  
**Device**: XIAO ESP32S3 + reTerminal E1002  
**Display**: 7.3" 7-Color E-Paper (GxEPD2_730c_GDEP073E01)  
**Last Updated**: November 2025

