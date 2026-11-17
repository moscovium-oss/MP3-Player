#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// ESP32-S3 display pin assignments
#define TFT_CS 8
#define TFT_DC 9
#define TFT_RST -1
#define TFT_MOSI 11
#define TFT_SCK 12

// Create the display object
Adafruit_ILI9341 tft = Adafruit_ILI9341(
    TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);

void setup()
{
  Serial.begin(115200);
  Serial.println("Initializing display...");

  tft.begin();
  tft.setRotation(0);

  // Set background
  tft.fillScreen(ILI9341_BLACK);

  // Set text properties
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);

  // Draw text
  tft.setCursor(20, 100);
  tft.println("PORTABLE MP3");

  tft.setCursor(20, 130);
  tft.println("PLAYER");

  Serial.println("Display ready!");
}

void loop()
{
  // Nothing to repeat yet
}
