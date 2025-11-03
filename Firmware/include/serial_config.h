#ifndef SERIAL_CONFIG_H
#define SERIAL_CONFIG_H

// XIAO ESP32S3 Serial Configuration
// Use hardware UART Serial for stability
// USB CDC disabled on boot to prevent bootloops

#include <Arduino.h>

// Initialize hardware serial
inline void initSerial() {
    Serial.begin(115200);
    delay(1000); // Wait for serial to be ready
}

#endif // SERIAL_CONFIG_H
