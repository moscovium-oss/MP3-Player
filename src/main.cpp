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

void drawHomeScreen()
{
  // Dark blue background
  tft.fillScreen(tft.color565(15, 30, 60));

  // Title
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(30, 30);
  tft.println("PORTABLE MP3");

  // Separator
  tft.drawFastHLine(20, 65, 200, ILI9341_CYAN);

  // Menu options
  tft.setCursor(40, 110);
  tft.println("> Music");

  tft.setCursor(40, 150);
  tft.println("  Settings");

  tft.setCursor(40, 190);
  tft.println("  Clock");
}

void setup()
{
  Serial.begin(115200);

  tft.begin();
  tft.setRotation(0);
  Serial.printf("Display width: %d\n", tft.width());
  Serial.printf("Display height: %d\n", tft.height());

  drawHomeScreen();

  Serial.println("Home screen initialized!");
}

void loop()
{
  // Nothing to repeat yet
}
