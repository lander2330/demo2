// Sketch: demo2.ino
// Version: 2025.11.08
// Author: Larry Anderson
//
// This ESP32 microcontroller program displays a sample menu on an OLED display module.
//
// It uses the following 2 hardware components:
//
// 1. UCTRONICS
//    0.96 inch 128x64 pixel display OLED module
//
// 2. Espressif Systems
//    ESP32-C6-DEVKITC-1-N8-Microcontroller

// I2C serial wire interface library
#include <Wire.h>
#define SDA_PIN 21
#define SCL_PIN 22

// SSD1306 OLED display libraries
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
// oled width maximum pixels
#define SCREEN_WIDTH 128
// oled height maximum pixels
#define SCREEN_HEIGHT 64 
// oled power-on-reset pin # OR -1 indicates there is no oled power-on-reset pin
#define OLED_RESET_PIN -1
Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET_PIN);

int displayState = 1;

void setup()
    {
    // I2C initialization  
    Wire.begin(SDA_PIN,SCL_PIN);

    // oled initialization  
    oledInit();
    }

// these statements are executed every 5 seconds
void loop()
    {      
    if (displayState == 1)
      {
      displayDemo();
      displayState = 2;
      }
    else
      {
      displayMenu(); 
      displayState = 1;
      } 
    delay(5*1000);                  // delay 5 seconds
    }

void displayDemo()
  {
  oledClear();   
  oledPrint(10,32,1,"OLED Demonstration");
  oledDisplay();
  }    

void displayMenu()
  {
  oledClear();   
  oledPrint(40,0,2,"MENU");
  oledPrint(16,16,1,"1.WiFi Settings");
  oledPrint(16,24,1,"2.Email Settings");
  oledPrint(16,32,1,"3.Clear Log");
  oledPrint(16,40,1,"4.Email Log");
  oledPrint(16,48,1,"5.Factory Reset");
  oledPrint(16,56,1,"6.Resume");
  oledDisplay();
  }

// oled initialization
void oledInit()
  {
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C))  // oled I2C device address
    {
    while (true);                               // if oled initialization fails, loop forever
    }
  oled.setTextColor(WHITE);                     // configure to draw the ON pixels
  oled.cp437(true);                             // use correct ibm/pc character interpretation 
  oledClear();
  }

// clear oled buffer and then display oled cleared buffer
void oledClear()
  {
  oled.clearDisplay();              // clear oled buffer
  oledDisplay();                    // display cleared oled buffer
  }

// add text to oled buffer starting at a horizontal offset 0 thru 127 and a vertical offset 0 thru 63 
void oledPrint(int hOffset, int vOffset, int textSize, char * text)
  {
  oled.setTextSize(textSize);       // 1 for 21 chars per row or 2 for 10 chars per row
  oled.setCursor(hOffset,vOffset);  // set horizontal and vertical offset coordinates
  oled.print(text);                 // place text at the buffer offset coordinates 
  }

// display oled buffer
void oledDisplay()
  {
  oled.display();  
  } 

// show my software development environment
// Microsoft Windows 10 
// Arduino IDE 2.3.6
// Board: ESP32C6 Dev Module (specifically Espressif Systems ESP32-C6-DEVKITC-1-N8 Microcontroller)
// Flash Size: 8MB(64Mb)
// Partition Scheme: 8M with spiffs (3MB APP/1.5MB SPIFFS)
// Using library Wire at version 3.3.0 in folder: C:\Users\larry\AppData\Local\Arduino15\packages\esp32\hardware\esp32\3.3.0-alpha1\libraries\Wire 
// Using library Adafruit GFX Library at version 1.12.1 in folder: C:\Users\larry\OneDrive\Documents\Arduino\libraries\Adafruit_GFX_Library 
// Using library Adafruit BusIO at version 1.17.1 in folder: C:\Users\larry\OneDrive\Documents\Arduino\libraries\Adafruit_BusIO 
// Using library SPI at version 3.3.0 in folder: C:\Users\larry\AppData\Local\Arduino15\packages\esp32\hardware\esp32\3.3.0-alpha1\libraries\SPI 
// Using library Adafruit SSD1306 at version 2.5.13 in folder: C:\Users\larry\OneDrive\Documents\Arduino\libraries\Adafruit_SSD1306 

  