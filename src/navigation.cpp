#include "display.hpp"

// For context, we're using enum (enumeration) here since it'll make code easier to read. You can assign names to integers and such, which prevents "magic numbers" and makes the code easier overall to read.
enum class Screen
{
    HOME,
    MUSIC,
    SETTINGS
};

static Screen currentScreen{Screen::HOME};

static int selectedMenuItem{0};

// Home options array
static const char *homeOptions[] =
    {
        "Music",
        "Settings"};

// Music options array
static const char *musicOptions[] =
    {
        "All songs",
        "Playlists",
        "Now playing:"};

// Settings options array
static const char *settingsOptions[] =
    {
        "Theme",
        "Brightness",
        "Wi-Fi transfer",
        "Device Info"};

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
    drawMenuOptions(homeOptions, getCurrentOptionCount(), selectedMenuItem);
}

// Draw the music screen.
void drawMusicScreen()
{
    drawScreenTemplate("MUSIC");
    drawMenuOptions(musicOptions, getCurrentOptionCount(), selectedMenuItem);
}
// Draw the settings screen.
void drawSettingsScreen()
{
    drawScreenTemplate("SETTINGS");
    drawMenuOptions(settingsOptions, getCurrentOptionCount(), selectedMenuItem);
}
// Draw the current menu options. (helper function)
void drawCurrentMenuOptions()
{
    if (currentScreen == Screen::HOME)
    {
        drawMenuOptions(homeOptions, getCurrentOptionCount(), selectedMenuItem);
    }
    else if (currentScreen == Screen::MUSIC)
    {
        drawMenuOptions(musicOptions, getCurrentOptionCount(), selectedMenuItem);
    }
    else if (currentScreen == Screen::SETTINGS)
    {
        drawMenuOptions(settingsOptions, getCurrentOptionCount(), selectedMenuItem);
    }
}

void navigateDown()
{
    selectedMenuItem++;

    if (selectedMenuItem >= getCurrentOptionCount())
    {
        selectedMenuItem = 0;
    }

    drawCurrentMenuOptions();
}

void navigateUp()
{
    selectedMenuItem--;
    if (selectedMenuItem < 0)
    {
        selectedMenuItem = getCurrentOptionCount() - 1;
    }
    drawCurrentMenuOptions();
}

void buttonSelect()
{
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

void buttonBack()
{
    if (currentScreen == Screen::MUSIC)
    {
        currentScreen = Screen::HOME;
        selectedMenuItem = 0;
        drawHomeScreen();
    }
    else if (currentScreen == Screen::SETTINGS)
    {
        currentScreen = Screen::HOME;
        selectedMenuItem = 0;
        drawHomeScreen();
    }
}