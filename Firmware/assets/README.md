# Assets Folder

This folder contains images and resources for the Smart City Maps firmware.

## Files

- **No_Wifi.png** - Original PNG image displayed when device is in configuration mode
- **no_wifi_image.bin** - Binary representation of the No WiFi image (192,000 bytes)
- **no_wifi_image.h** - C header file with embedded image data for firmware

## Converting Images

To convert a PNG image to the binary format suitable for the 7-color e-paper display:

1. Ensure you have Python 3 and Pillow installed:
   ```bash
   pip install Pillow
   ```

2. Run the conversion script from the Firmware directory:
   ```bash
   python convert_image.py assets/your_image.png assets/output_image.bin
   ```

3. The script will generate:
   - `.bin` file - Binary image data
   - `.h` file - C header file to include in your firmware

### Image Requirements

- **Resolution**: 800x480 pixels (images will be resized automatically)
- **Color Format**: 7-color e-paper palette
  - Black (0x0)
  - White (0x1)
  - Green (0x2)
  - Blue (0x3)
  - Red (0x4)
  - Yellow (0x5)
  - Orange (0x6)
- **Output Format**: 4-bit color encoding, 2 pixels per byte

### Using Custom Images in Firmware

1. Convert your image using the script
2. Include the generated `.h` file in your source code:
   ```cpp
   #include "../assets/your_image.h"
   ```
3. Use the embedded data:
   ```cpp
   display->displayImage(your_image, your_image_size);
   ```

## Notes

- The converter automatically finds the nearest color from the 7-color palette
- Images are stored in PROGMEM to save RAM
- Each image is approximately 192KB in size
