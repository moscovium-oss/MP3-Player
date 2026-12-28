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
#define BTN_UP 5
#define BTN_SELECT 6
#define BTN_BACK 7

// Create the display object
Adafruit_ILI9341 tft = Adafruit_ILI9341(
    TFT_CS, TFT_DC, TFT_MOSI, TFT_SCK, TFT_RST);

// For context, we're using enum (enumeration) here since it'll make code easier to read. You can assign names to integers and such, which prevents "magic numbers" and makes the code easier overall to read.
enum class Screen
{
  HOME,
  MUSIC,
  SETTINGS
};
Screen currentScreen{Screen::HOME};
// Button variables
int previousButtonStateDown{HIGH};
int previousButtonStateUp{HIGH};
int previousButtonStateSelect{HIGH};
int previousButtonStateBack{HIGH};
int selectedMenuItem{0};

// Home options array
const char *homeOptions[] =
    {
        "Music",
        "Settings"};

// Music options array
const char *musicOptions[] =
    {
        "All songs",
        "Playlists",
        "Now playing:"};

// Settings options array
const char *settingsOptions[] =
    {
        "Theme",
        "Brightness",
        "Wi-Fi transfer",
        "Device Info"};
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
void drawMenuOptions(const char *options[], int optionCount)
{
  // When drawing text with the default built-in font, this makes the library overwrite the previous text's pixels with the background color
  tft.setTextColor(ILI9341_WHITE, tft.color565(15, 30, 60));
  for (int i = 0; i < optionCount; i++)
  {
    tft.setCursor(40, 110 + (40 * i));

    if (i == selectedMenuItem)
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

// Get the number of current options depending on the array needed. Not hardcoded, so the menu options will always "update" when we update the original array
int getCurrentOptionCount()
{
  if (currentScreen == Screen::HOME)
  {
    return sizeof(homeOptions) / sizeof(homeOptions[0]);
  }
  else if (currentScreen == Screen::MUSIC)
  {
    return sizeof(musicOptions) / sizeof(musicOptions[0]);
  }
  else if (currentScreen == Screen::SETTINGS)
  {
    return sizeof(settingsOptions) / sizeof(settingsOptions[0]);
  }
  else
  {
    return 0;
  }
}

// Draw the home screen.
void drawHomeScreen()
{
  drawScreenTemplate("PORTABLE MP3");
  drawMenuOptions(homeOptions, getCurrentOptionCount());
}

// Draw the music screen.
void drawMusicScreen()
{
  drawScreenTemplate("MUSIC");
  drawMenuOptions(musicOptions, getCurrentOptionCount());
}
// Draw the settings screen.
void drawSettingsScreen()
{
  drawScreenTemplate("SETTINGS");
  drawMenuOptions(settingsOptions, getCurrentOptionCount());
}
// Draw the current menu options. (helper function)
void drawCurrentMenuOptions()
{
  if (currentScreen == Screen::HOME)
  {
    drawMenuOptions(homeOptions, getCurrentOptionCount());
  }
  else if (currentScreen == Screen::MUSIC)
  {
    drawMenuOptions(musicOptions, getCurrentOptionCount());
  }
  else if (currentScreen == Screen::SETTINGS)
  {
    drawMenuOptions(settingsOptions, getCurrentOptionCount());
  }
}


void setup()
{
  Serial.begin(115200);

  // Define behavior of the buttons. This allows the system to actually recognize what the button is doing
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);

  tft.begin();
  tft.setRotation(0);
  Serial.printf("Display width: %d\n", tft.width());
  Serial.printf("Display height: %d\n", tft.height());

  drawHomeScreen();

  Serial.println("Home screen initialized!");
}

void loop()
{
  // Setup down button
  int currentButtonStateDown = digitalRead(BTN_DOWN);
  if (previousButtonStateDown == HIGH && currentButtonStateDown == LOW) // If you press the button, execute the code.
  {
    Serial.println("Button press detected!"); // Remove after debug
    selectedMenuItem++;
    Serial.printf("Selected menu item: %d\n", selectedMenuItem); // Remove after debug
    if (selectedMenuItem >= getCurrentOptionCount())
    {
      selectedMenuItem = 0;
    }
    drawCurrentMenuOptions();
  }
  previousButtonStateDown = currentButtonStateDown;

  // Setup up button
  int currentButtonStateUp = digitalRead(BTN_UP);
  if (previousButtonStateUp == HIGH && currentButtonStateUp == LOW)
  {
    Serial.println("Button press detected!");
    selectedMenuItem--;
    if (selectedMenuItem < 0)
    {
      selectedMenuItem = getCurrentOptionCount() - 1;
    }
    drawCurrentMenuOptions();
  }
  previousButtonStateUp = currentButtonStateUp;

  // Setup select button
  int currentButtonStateSelect = digitalRead(BTN_SELECT);
  if (previousButtonStateSelect == HIGH && currentButtonStateSelect == LOW)
  {
    Serial.printf("Selected menu item: %d\n", selectedMenuItem);
    if (currentScreen == Screen::HOME && selectedMenuItem == 0)
    {
      currentScreen = Screen::MUSIC;
      selectedMenuItem = 0;
      drawMusicScreen();
    }
    else if (currentScreen == Screen::HOME && selectedMenuItem == 1)
    {
      currentScreen = Screen::SETTINGS;
      selectedMenuItem = 0;
      drawSettingsScreen();
    }
  }
  previousButtonStateSelect = currentButtonStateSelect;

  // Setup back button
  int currentButtonStateBack = digitalRead(BTN_BACK);
  if (previousButtonStateBack == HIGH && currentButtonStateBack == LOW)
  {
    if (currentScreen == Screen::MUSIC)
    {
      currentScreen = Screen::HOME;
      drawHomeScreen();
    }
    else if (currentScreen == Screen::SETTINGS)
    {
      currentScreen = Screen::HOME;
      drawHomeScreen();
    }
  }
  previousButtonStateBack = currentButtonStateBack;
}