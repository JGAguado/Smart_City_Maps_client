# Quick Start Guide - Configuration Portal

## What's Changed?

The configuration portal has been simplified and improved:

1. **GitHub Repository is Fixed** - No need to enter repository details
2. **City Selection Dropdown** - Choose from available cities instead of typing paths
3. **No WiFi Image** - Custom image displayed when WiFi is unavailable

---

## Using the Configuration Portal

### Step 1: Access Configuration Mode

When the device has no WiFi or can't connect, it will:
1. Display the "No WiFi" image on the e-paper screen
2. Create a WiFi hotspot named: **SmartCityMaps**
3. Password: **Welcome2025**

### Step 2: Connect to the Device

1. On your phone or computer, connect to the **SmartCityMaps** WiFi network
2. Enter the password: **Welcome2025**
3. You may see a captive portal notification - tap it
4. If not, open a browser and go to: **http://192.168.4.1**

### Step 3: Configure Your Device

You'll see a simple form with:

1. **WiFi Network** - Enter your home/office WiFi name
2. **WiFi Password** - Enter your WiFi password (leave blank if open network)
3. **Select City** - Choose from the dropdown:
   - Vienna, Austria
   - Shenzhen, China

### Step 4: Save and Restart

1. Click "Save Configuration"
2. You'll see a success message
3. The device will automatically restart
4. It will connect to your WiFi and start displaying your selected city map

---

## Troubleshooting

### Device won't connect to my WiFi

**Possible causes:**
- Wrong WiFi password
- WiFi network is 5GHz only (device only supports 2.4GHz)
- WiFi network has MAC address filtering
- Network is too far away

**Solution:**
- Device will automatically return to configuration mode after ~2 minutes
- Try again with correct credentials

### Can't see the configuration portal

**Check:**
1. Are you connected to the **SmartCityMaps** WiFi?
2. Try manually navigating to: http://192.168.4.1
3. Try turning off mobile data on your phone
4. Try a different device

### Display shows wrong image

**Reset the configuration:**
1. Hold the reset button on the device
2. Wait for it to restart
3. It will enter configuration mode
4. Reconfigure with the correct city

---

## Adding More Cities

To add more cities (for developers):

1. Open `src/web_server.cpp`
2. In `getIndexPage()`, add a new option:
   ```html
   <option value="madrid">Madrid, Spain</option>
   ```
3. In `handleConfig()`, add the path mapping:
   ```cpp
   } else if (citySelect == "madrid") {
       githubPath = "Server/Maps/Madrid_Spain.png";
   ```
4. Rebuild and upload the firmware

---

## Device Information

- **Device:** XIAO ESP32-S3 + reTerminal E1002
- **Display:** 7.3" 7-Color E-Paper (800x480)
- **Repository:** JGAguado/Smart_City_Maps
- **Update Frequency:** Every 30 minutes during active hours (7:00-22:00)
- **Update Frequency:** Every 9 hours during inactive hours (22:00-7:00)

---

## Support

For issues or questions:
- Check the device serial output for debugging info
- Verify the map images exist in the GitHub repository
- Ensure the device has a stable internet connection after WiFi setup
