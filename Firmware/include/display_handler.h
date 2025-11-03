#ifndef DISPLAY_HANDLER_H
#define DISPLAY_HANDLER_H

#include <GxEPD2_7C.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeSans9pt7b.h>
#include <Fonts/FreeSansBold12pt7b.h>
#include "qr_code.h"
#include "config.h"

// Forward declaration
class BatteryMonitor;

class DisplayHandler {
public:
    DisplayHandler();
    ~DisplayHandler();
    
    bool initialize();
    void displayImage(const uint8_t* imageData, size_t dataSize);
    void displayImageWithBatteryOverlay(const uint8_t* imageData, size_t dataSize, BatteryMonitor* batteryMonitor);
    void displayNoWiFiImage();
    void showStatus(const char* message);
    void showSimpleMessage(const char* message);
    void showColorTest();
    void showConfigurationQR();
    void clear();
    void sleep();
    
private:
    bool initialized;
    
    // GxEPD2 display driver for 7.3" color e-paper
    // Using paged mode with MAX_HEIGHT for memory efficiency
    GxEPD2_7C<GxEPD2_730c_GDEP073E01, 160> *display;
    SPIClass *hspi;
    
    // QR code display functions
    void displayQRWithInstructions();
    void drawQRCode(const char* ssid, const char* password);
    
    // Battery overlay functions
    void drawBatteryOverlay(int percentage);
    void drawBatteryIcon(int x, int y, int percentage);
    
    // Helper functions
    uint16_t colorToGxEPD(uint8_t color);
};

#endif // DISPLAY_HANDLER_H
