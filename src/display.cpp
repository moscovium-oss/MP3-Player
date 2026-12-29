#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "config.hpp"
#include <SPI.h>

// Create the display object
static Adafruit_ILI9341 tft = Adafruit_ILI9341(
    TFT_CS, TFT_DC, TFT_RST);

void initializeDisplay()
{
  SPI.begin(TFT_SCK, -1, TFT_MOSI, TFT_CS);
  tft.begin(10000000);
  tft.setRotation(0);
  Serial.printf("Display width: %d\n", tft.width());
  Serial.printf("Display height: %d\n", tft.height());
}
// We can use this to draw the screen and the title for anything we want (supports default theme only as of now)
void drawScreenTemplate(const char *title)
{
  tft.fillScreen(tft.color565(15, 30, 60));
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(30, 30);
  tft.println(title);
  tft.drawFastHLine(20, 65, 200, ILI9341_CYAN);
}

// Draws the menu options based on the array provided and the option count. We can use this for any array in the future
void drawMenuOptions(const char *options[], int optionCount, int selectedIndex)
{
  // When drawing text with the default built-in font, this makes the library overwrite the previous text's pixels with the background color
  tft.setTextColor(ILI9341_WHITE, tft.color565(15, 30, 60));
  for (int i = 0; i < optionCount; i++)
  {
    tft.setCursor(40, 110 + (40 * i));

    if (i == selectedIndex)
    {
      tft.print("> ");
    }
    else
    {
      tft.print("  ");
    }

    tft.println(options[i]);
  }
}
