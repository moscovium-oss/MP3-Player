#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// ESP32-S3 display pin assignments
#define TFT_CS 8
#define TFT_DC 9
#define TFT_RST 10
#define TFT_MOSI 11
#define TFT_SCK 12
#define BTN_DOWN 4

// Create the display object
Adafruit_ILI9341 tft = Adafruit_ILI9341(
    TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);

// Button variables
int previousButtonState{HIGH};
int selectedMenuItem{0};

void drawMenuOptions()
{
  // When drawing text with the default built-in font, this makes the library overwrite the previous text's pixels with the background color
  tft.setTextColor(ILI9341_WHITE, tft.color565(15, 30, 60));
  // Menu options
  tft.setCursor(40, 110);
  if (selectedMenuItem == 0)
  {
    tft.println("> Music");
  }
  else
  {
    tft.println("  Music");
  }

  tft.setCursor(40, 150);
  if (selectedMenuItem == 1)
  {
    tft.println("> Settings");
  }
  else
  {
    tft.println("  Settings");
  }

  tft.setCursor(40, 190);
  if (selectedMenuItem == 2)
  {
    tft.println("> Clock");
  }
  else
  {
    tft.println("  Clock");
  }
}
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
  drawMenuOptions();
}

void setup()
{
  Serial.begin(115200);

  pinMode(BTN_DOWN, INPUT_PULLUP);

  tft.begin();
  tft.setRotation(0);
  Serial.printf("Display width: %d\n", tft.width());
  Serial.printf("Display height: %d\n", tft.height());

  drawHomeScreen();

  Serial.println("Home screen initialized!");
}

void loop()
{
  int currentButtonState = digitalRead(BTN_DOWN);
  if (previousButtonState == HIGH && currentButtonState == LOW)
  {
    Serial.println("Button press detected!"); // Remove after debug
    selectedMenuItem++;
    Serial.printf("Selected menu item: %d\n", selectedMenuItem); // Remove after debug
    if (selectedMenuItem > 2)
    {
      selectedMenuItem = 0;
    }
    else if (selectedMenuItem < 0)
    {
      selectedMenuItem = 2;
    }
    drawMenuOptions();
  }
  previousButtonState = currentButtonState;
}
