#include "display_handler.h"
#include "battery_monitor.h"
#include "serial_config.h"  // Must be included before Arduino.h
#include <Arduino.h>
#include "../assets/no_wifi_image.h"  // Include the embedded image

// Maximum display buffer size for GxEPD2
#define MAX_DISPLAY_BUFFER_SIZE 16000
#define MAX_HEIGHT(EPD) (EPD::HEIGHT <= MAX_DISPLAY_BUFFER_SIZE / (EPD::WIDTH / 8) ? EPD::HEIGHT : MAX_DISPLAY_BUFFER_SIZE / (EPD::WIDTH / 8))

DisplayHandler::DisplayHandler() : initialized(false), display(nullptr), hspi(nullptr) {
}

DisplayHandler::~DisplayHandler() {
    if (initialized) {
        sleep();
    }
    if (display) {
        delete display;
    }
    if (hspi) {
        delete hspi;
    }
}

bool DisplayHandler::initialize() {
    Serial.println("Initializing GxEPD2 e-paper display for reTerminal E1002...");
    
    // Configure GPIO pins
    pinMode(EPD_RST_PIN, OUTPUT);
    pinMode(EPD_DC_PIN, OUTPUT);
    pinMode(EPD_CS_PIN, OUTPUT);
    
    // Initialize HSPI
    hspi = new SPIClass(HSPI);
    hspi->begin(EPD_SCK_PIN, -1, EPD_MOSI_PIN, -1);
    
    // Initialize display with GxEPD2_730c_GDEP073E01 driver (7.3" color)
    display = new GxEPD2_7C<GxEPD2_730c_GDEP073E01, MAX_HEIGHT(GxEPD2_730c_GDEP073E01)>(
        GxEPD2_730c_GDEP073E01(EPD_CS_PIN, EPD_DC_PIN, EPD_RST_PIN, EPD_BUSY_PIN)
    );
    
    // Configure SPI for display
    display->epd2.selectSPI(*hspi, SPISettings(2000000, MSBFIRST, SPI_MODE0));
    
    // Initialize display (0 = no initial refresh to keep display blank)
    display->init(0);
    
    initialized = true;
    Serial.println("GxEPD2 e-paper display initialized successfully");
    
    return true;
}

void DisplayHandler::clear() {
    if (!initialized || !display) return;
    
    Serial.println("Clearing display...");
    display->setFullWindow();
    display->firstPage();
    do {
        display->fillScreen(GxEPD_WHITE);
    } while (display->nextPage());
}

void DisplayHandler::showStatus(const char* message) {
    if (!initialized || !display) return;
    
    Serial.printf("Showing status: %s\n", message);
    
    // If this is configuration mode, show QR code
    if (strcmp(message, "Configuration Mode") == 0) {
        showConfigurationQR();
    } else {
        // For other statuses, show message
        showSimpleMessage(message);
    }
}

void DisplayHandler::showConfigurationQR() {
    if (!initialized || !display) return;
    
    Serial.println("Displaying configuration QR code...");
    
    drawQRCode(AP_SSID, AP_PASSWORD);
    
    Serial.println("Configuration QR code displayed");
}

void DisplayHandler::drawQRCode(const char* ssid, const char* password) {
    if (!initialized || !display) return;
    
    display->setRotation(0);
    display->setFont(&FreeSansBold12pt7b);
    display->setTextColor(GxEPD_BLACK);
    
    display->setFullWindow();
    display->firstPage();
    do {
        display->fillScreen(GxEPD_WHITE);
        
        // Title
        int16_t tbx, tby; uint16_t tbw, tbh;
        const char* title = "Smart Dashboard Setup";
        display->getTextBounds(title, 0, 0, &tbx, &tby, &tbw, &tbh);
        uint16_t x = ((display->width() - tbw) / 2) - tbx;
        display->setCursor(x, 50);
        display->print(title);
        
        // Instructions
        display->setFont(&FreeSans9pt7b);
        
        const char* inst1 = "1. Scan QR code to connect to WiFi";
        display->getTextBounds(inst1, 0, 0, &tbx, &tby, &tbw, &tbh);
        x = ((display->width() - tbw) / 2) - tbx;
        display->setCursor(x, display->height() - 90);
        display->print(inst1);
        
        const char* inst2 = "2. Open browser to 192.168.4.1";
        display->getTextBounds(inst2, 0, 0, &tbx, &tby, &tbw, &tbh);
        x = ((display->width() - tbw) / 2) - tbx;
        display->setCursor(x, display->height() - 60);
        display->print(inst2);
        
        const char* inst3 = "3. Configure your settings";
        display->getTextBounds(inst3, 0, 0, &tbx, &tby, &tbw, &tbh);
        x = ((display->width() - tbw) / 2) - tbx;
        display->setCursor(x, display->height() - 30);
        display->print(inst3);
        
        // Draw QR code (centered)
        // Generate WiFi QR code
        const int qrSize = 41;  // 41x41 QR code
        uint8_t* qrData = (uint8_t*)malloc(qrSize * qrSize);
        
        if (qrData) {
            QRCode::generateWiFiQR(ssid, password, qrData, qrSize);
            
            // Calculate center position and scale
            int scale = 6;  // 6x scaling
            int qrPixelSize = qrSize * scale;
            int qrX = (display->width() - qrPixelSize) / 2;
            int qrY = (display->height() - qrPixelSize) / 2 - 20;
            
            // Draw QR code
            for (int y = 0; y < qrSize; y++) {
                for (int x = 0; x < qrSize; x++) {
                    if (qrData[y * qrSize + x] & 1) {  // Black module
                        display->fillRect(qrX + x * scale, qrY + y * scale, scale, scale, GxEPD_BLACK);
                    }
                }
            }
            
            free(qrData);
        }
    } while (display->nextPage());
}

void DisplayHandler::showSimpleMessage(const char* message) {
    if (!initialized || !display) return;
    
    Serial.printf("Showing simple message: %s\n", message);
    
    display->setRotation(0);
    display->setFont(&FreeSansBold12pt7b);
    display->setTextColor(GxEPD_BLACK);
    
    int16_t tbx, tby; uint16_t tbw, tbh;
    display->getTextBounds(message, 0, 0, &tbx, &tby, &tbw, &tbh);
    
    // center the bounding box by transposition of the origin:
    uint16_t x = ((display->width() - tbw) / 2) - tbx;
    uint16_t y = ((display->height() - tbh) / 2) - tby;
    
    display->setFullWindow();
    display->firstPage();
    do {
        display->fillScreen(GxEPD_WHITE);
        display->setCursor(x, y);
        display->print(message);
    } while (display->nextPage());
}

void DisplayHandler::showColorTest() {
    if (!initialized || !display) return;
    
    Serial.println("Showing color test pattern...");
    
    display->setRotation(0);
    display->setFullWindow();
    display->firstPage();
    
    int blockWidth = display->width() / 7;
    
    do {
        display->fillScreen(GxEPD_WHITE);
        
        // Draw 7 color blocks
        display->fillRect(0 * blockWidth, 0, blockWidth, display->height(), GxEPD_BLACK);
        display->fillRect(1 * blockWidth, 0, blockWidth, display->height(), GxEPD_WHITE);
        display->fillRect(2 * blockWidth, 0, blockWidth, display->height(), GxEPD_GREEN);
        display->fillRect(3 * blockWidth, 0, blockWidth, display->height(), GxEPD_BLUE);
        display->fillRect(4 * blockWidth, 0, blockWidth, display->height(), GxEPD_RED);
        display->fillRect(5 * blockWidth, 0, blockWidth, display->height(), GxEPD_YELLOW);
        display->fillRect(6 * blockWidth, 0, blockWidth, display->height(), GxEPD_ORANGE);
    } while (display->nextPage());
}

void DisplayHandler::displayImage(const uint8_t* imageData, size_t dataSize) {
    if (!initialized || !display) return;
    
    Serial.printf("Displaying image (%d bytes)...\n", dataSize);
    
    // Expected format: 192000 bytes for 800x480 display (4 bits per pixel for 7-color)
    // Each byte contains 2 pixels (high nibble = first pixel, low nibble = second pixel)
    const int expectedSize = 800 * 480 / 2;  // 192000 bytes
    
    if (dataSize != expectedSize) {
        Serial.printf("Warning: Image data size mismatch. Expected %d bytes, got %d bytes\n", 
                     expectedSize, dataSize);
        showSimpleMessage("Invalid Image Size");
        return;
    }
    
    display->setRotation(2);  // 180 degree rotation
    display->setFullWindow();
    display->firstPage();
    
    do {
        display->fillScreen(GxEPD_WHITE);
        
        // Render the image pixel by pixel
        int byteIndex = 0;
        for (int y = 0; y < 480; y++) {
            for (int x = 0; x < 800; x += 2) {
                if (byteIndex >= dataSize) break;
                
                uint8_t pixelPair = imageData[byteIndex++];
                
                // High nibble (4 bits) = first pixel
                uint8_t pixel1 = (pixelPair >> 4) & 0x0F;
                // Low nibble (4 bits) = second pixel
                uint8_t pixel2 = pixelPair & 0x0F;
                
                // Draw first pixel
                display->drawPixel(x, y, colorToGxEPD(pixel1));
                
                // Draw second pixel (if not at edge)
                if (x + 1 < 800) {
                    display->drawPixel(x + 1, y, colorToGxEPD(pixel2));
                }
            }
        }
    } while (display->nextPage());
    
    Serial.println("Image displayed successfully");
}

void DisplayHandler::displayNoWiFiImage() {
    if (!initialized || !display) return;
    
    Serial.println("Displaying No WiFi image from embedded data...");
    
    // Display the embedded image
    displayImage(no_wifi_image, no_wifi_image_size);
    
    Serial.println("No WiFi image displayed");
}

void DisplayHandler::displayImageWithBatteryOverlay(const uint8_t* imageData, size_t dataSize, BatteryMonitor* batteryMonitor) {
    if (!initialized || !display || !batteryMonitor) return;
    
    Serial.printf("Displaying image with battery overlay (%d bytes)...\n", dataSize);
    
    // First display the image
    displayImage(imageData, dataSize);
    
    // Get battery percentage
    int batteryPercentage = (int)batteryMonitor->getBatteryPercentage();
    
    // Draw battery overlay
    drawBatteryOverlay(batteryPercentage);
    
    Serial.println("Image with battery overlay displayed successfully");
}

void DisplayHandler::drawBatteryOverlay(int percentage) {
    if (!initialized || !display) return;
    
    // Cap percentage to 100%
    if (percentage > 100) percentage = 100;
    if (percentage < 0) percentage = 0;
    
    // Position overlay in top-right corner
    int overlayWidth = 90;
    int overlayHeight = 30;
    int overlayX = display->width() - overlayWidth - 10;
    int overlayY = 10;
    
    display->setPartialWindow(overlayX, overlayY, overlayWidth, overlayHeight);
    display->firstPage();
    do {
        // Draw white background with black border
        display->fillRect(overlayX, overlayY, overlayWidth, overlayHeight, GxEPD_WHITE);
        display->drawRect(overlayX, overlayY, overlayWidth, overlayHeight, GxEPD_BLACK);
        
        // Draw battery percentage text
        char percentText[5];
        snprintf(percentText, sizeof(percentText), "%d%%", percentage);
        
        display->setFont(&FreeSans9pt7b);
        display->setTextColor(GxEPD_BLACK);
        
        int16_t tbx, tby; uint16_t tbw, tbh;
        display->getTextBounds(percentText, 0, 0, &tbx, &tby, &tbw, &tbh);
        display->setCursor(overlayX + 10, overlayY + 20);
        display->print(percentText);
        
        // Draw battery icon
        drawBatteryIcon(overlayX + overlayWidth - 25, overlayY + 5, percentage);
    } while (display->nextPage());
}

void DisplayHandler::drawBatteryIcon(int x, int y, int percentage) {
    if (!initialized || !display) return;
    
    // Battery icon: 20x12 pixels
    int batteryWidth = 20;
    int batteryHeight = 12;
    
    // Determine battery color based on percentage
    uint16_t fillColor = GxEPD_GREEN;
    if (percentage < 20) {
        fillColor = GxEPD_RED;
    } else if (percentage < 50) {
        fillColor = GxEPD_ORANGE;
    }
    
    // Draw battery outline
    display->drawRect(x, y, batteryWidth, batteryHeight, GxEPD_BLACK);
    
    // Draw battery terminal (positive end)
    display->fillRect(x + batteryWidth, y + 3, 2, 6, GxEPD_BLACK);
    
    // Draw battery fill level
    int fillWidth = ((batteryWidth - 4) * percentage) / 100;
    if (fillWidth > 0) {
        display->fillRect(x + 2, y + 2, fillWidth, batteryHeight - 4, fillColor);
    }
}

void DisplayHandler::sleep() {
    if (!initialized || !display) return;
    
    Serial.println("Putting display to sleep...");
    display->hibernate();
}

uint16_t DisplayHandler::colorToGxEPD(uint8_t color) {
    // Convert 7-color e-paper color codes to GxEPD2 colors
    switch (color) {
        case 0x0: return GxEPD_BLACK;
        case 0x1: return GxEPD_WHITE;
        case 0x2: return GxEPD_GREEN;
        case 0x3: return GxEPD_BLUE;
        case 0x4: return GxEPD_RED;
        case 0x5: return GxEPD_YELLOW;
        case 0x6: return GxEPD_ORANGE;
        default:  return GxEPD_WHITE;
    }
}
