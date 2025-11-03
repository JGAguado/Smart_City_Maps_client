/**
 * reTerminal E1002 Hello World Example
 * 
 * This is a minimal test sketch to verify the GxEPD2 display is working
 * correctly with the XIAO ESP32S3.
 * 
 * Upload this sketch first to test your hardware setup before running
 * the full Smart Dashboard firmware.
 */

#include <GxEPD2_7C.h>
#include <Fonts/FreeMonoBold9pt7b.h>

// Define ePaper SPI pins for XIAO ESP32S3
#define EPD_SCK_PIN  7
#define EPD_MOSI_PIN 9
#define EPD_CS_PIN   10
#define EPD_DC_PIN   11
#define EPD_RES_PIN  12
#define EPD_BUSY_PIN 13

// Select the ePaper driver for reTerminal E1002 (7.3'' Color)
#define MAX_DISPLAY_BUFFER_SIZE 16000
#define MAX_HEIGHT(EPD) (EPD::HEIGHT <= MAX_DISPLAY_BUFFER_SIZE / (EPD::WIDTH / 8) ? EPD::HEIGHT : MAX_DISPLAY_BUFFER_SIZE / (EPD::WIDTH / 8))

// Initialize display object for 7.3" color e-paper
GxEPD2_7C<GxEPD2_730c_GDEP073E01, MAX_HEIGHT(GxEPD2_730c_GDEP073E01)> 
    display(GxEPD2_730c_GDEP073E01(/*CS=*/EPD_CS_PIN, /*DC=*/EPD_DC_PIN,
                                   /*RST=*/EPD_RES_PIN, /*BUSY=*/EPD_BUSY_PIN));

SPIClass hspi(HSPI);

const char HelloWorld[] = "Hello reTerminal E1002!";

void setup()
{
  Serial.begin(115200);
  delay(2000);
  
  Serial.println("\n=== reTerminal E1002 Test ===");
  Serial.println("Display: 7.3\" Color E-Paper");
  Serial.println("MCU: XIAO ESP32S3");
  Serial.println("Driver: GxEPD2_730c_GDEP073E01");
  
  // Configure pins
  pinMode(EPD_RES_PIN, OUTPUT);
  pinMode(EPD_DC_PIN, OUTPUT);
  pinMode(EPD_CS_PIN, OUTPUT);

  // Initialize SPI
  Serial.println("Initializing HSPI...");
  hspi.begin(EPD_SCK_PIN, -1, EPD_MOSI_PIN, -1);
  display.epd2.selectSPI(hspi, SPISettings(2000000, MSBFIRST, SPI_MODE0));

  // Initialize display
  Serial.println("Initializing display...");
  display.init(0);
  
  Serial.println("Display initialized successfully!");
  
  // Show hello world message
  helloWorld();
  
  // Show color test
  Serial.println("Displaying color test in 5 seconds...");
  delay(5000);
  colorTest();
  
  Serial.println("Test complete! Display will hibernate.");
  display.hibernate();
}

void helloWorld()
{
  Serial.println("Displaying Hello World...");
  
  display.setRotation(0);
  display.setFont(&FreeMonoBold9pt7b);
  display.setTextColor(GxEPD_GREEN);
  
  int16_t tbx, tby; 
  uint16_t tbw, tbh;
  display.getTextBounds(HelloWorld, 0, 0, &tbx, &tby, &tbw, &tbh);
  
  // Center the text
  uint16_t x = ((display.width() - tbw) / 2) - tbx;
  uint16_t y = ((display.height() - tbh) / 2) - tby;
  
  display.setFullWindow();
  display.firstPage();
  do
  {
    display.fillScreen(GxEPD_WHITE);
    display.setCursor(x, y);
    display.print(HelloWorld);
    
    // Add some additional info
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(250, 100);
    display.print("XIAO ESP32S3");
    
    display.setTextColor(GxEPD_RED);
    display.setCursor(280, 380);
    display.print("GxEPD2 Library");
  }
  while (display.nextPage());
  
  Serial.println("Hello World displayed!");
}

void colorTest()
{
  Serial.println("Displaying color blocks...");
  
  display.setRotation(0);
  display.setFullWindow();
  display.firstPage();
  
  int blockWidth = display.width() / 7;
  
  do
  {
    display.fillScreen(GxEPD_WHITE);
    
    // Draw 7 color blocks
    display.fillRect(0 * blockWidth, 0, blockWidth, display.height(), GxEPD_BLACK);
    display.fillRect(1 * blockWidth, 0, blockWidth, display.height(), GxEPD_WHITE);
    display.fillRect(2 * blockWidth, 0, blockWidth, display.height(), GxEPD_GREEN);
    display.fillRect(3 * blockWidth, 0, blockWidth, display.height(), GxEPD_BLUE);
    display.fillRect(4 * blockWidth, 0, blockWidth, display.height(), GxEPD_RED);
    display.fillRect(5 * blockWidth, 0, blockWidth, display.height(), GxEPD_YELLOW);
    display.fillRect(6 * blockWidth, 0, blockWidth, display.height(), GxEPD_ORANGE);
    
    // Add labels
    display.setFont(&FreeMonoBold9pt7b);
    display.setTextColor(GxEPD_WHITE);
    display.setCursor(10, display.height() / 2);
    display.print("BLACK");
    
    display.setTextColor(GxEPD_BLACK);
    display.setCursor(10 + blockWidth, display.height() / 2);
    display.print("WHITE");
    
    display.setCursor(10 + 2*blockWidth, display.height() / 2);
    display.print("GREEN");
    
    display.setCursor(10 + 3*blockWidth, display.height() / 2);
    display.print("BLUE");
    
    display.setCursor(10 + 4*blockWidth, display.height() / 2);
    display.print("RED");
    
    display.setCursor(10 + 5*blockWidth, display.height() / 2);
    display.print("YELLOW");
    
    display.setCursor(10 + 6*blockWidth, display.height() / 2);
    display.print("ORANGE");
  }
  while (display.nextPage());
  
  Serial.println("Color test displayed!");
}

void loop() 
{
  // Nothing to do in loop
}
