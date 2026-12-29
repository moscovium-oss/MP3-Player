#include <Arduino.h>
#include "config.hpp"
#include "navigation.hpp"

struct Button
{
  int pin;
  int previousReading;
  int stableState;
  unsigned long lastDebounceTime;
};

static constexpr unsigned long DEBOUNCE_DELAY{30};

// Create instance using aggregate initialization. The order of the variables corresponds to the struct order (BTN_DOWN is int pin, HIGH is int previousReading, etc.)
static Button downButton{BTN_DOWN, HIGH, HIGH, 0};
static Button upButton{BTN_UP, HIGH, HIGH, 0};
static Button selectButton{BTN_SELECT, HIGH, HIGH, 0};
static Button backButton{BTN_BACK, HIGH, HIGH, 0};

void initializeButtons()
{
  // Define behavior of the buttons. This allows the system to actually recognize what the button is doing
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
}

// Check whether the button is pressed
static bool isButtonPressed(Button &button)
{
  int currentReading = digitalRead(button.pin);
  if (currentReading != button.previousReading)
  {
    button.lastDebounceTime = millis();
    button.previousReading = currentReading;
  }

  if (millis() - button.lastDebounceTime >= DEBOUNCE_DELAY)
  {
    if (currentReading != button.stableState)
    {
      button.stableState = currentReading;
      return button.stableState == LOW;
    }
  }
  return false;
}

void handleButtons()
{
  // Down button
  if (isButtonPressed(downButton))
  {
    navigateDown();
  }

  // Up button
  if (isButtonPressed(upButton))
  {
    navigateUp();
  }

  // Select button
  if (isButtonPressed(selectButton))
  {
    buttonSelect();
  }

  // Back button
  if (isButtonPressed(backButton))
  {
    buttonBack();
  }
}