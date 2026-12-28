#include <Arduino.h>
#include "config.hpp"
#include "navigation.hpp"

// Button helpers
static int previousButtonStateDown{HIGH};
static int previousButtonStateUp{HIGH};
static int previousButtonStateSelect{HIGH};
static int previousButtonStateBack{HIGH};

void initializeButtons()
{
// Define behavior of the buttons. This allows the system to actually recognize what the button is doing
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_SELECT, INPUT_PULLUP);
  pinMode(BTN_BACK, INPUT_PULLUP);
}

void handleButtons()
{
  // Setup down button
  int currentButtonStateDown = digitalRead(BTN_DOWN);
  if (previousButtonStateDown == HIGH && currentButtonStateDown == LOW) // If you press the button, execute the code.
  {
    navigateDown();
  }
  previousButtonStateDown = currentButtonStateDown;

  // Setup up button
  int currentButtonStateUp = digitalRead(BTN_UP);
  if (previousButtonStateUp == HIGH && currentButtonStateUp == LOW)
  {
    navigateUp();
  }
  previousButtonStateUp = currentButtonStateUp;

  // Setup select button
  int currentButtonStateSelect = digitalRead(BTN_SELECT);
  if (previousButtonStateSelect == HIGH && currentButtonStateSelect == LOW)
  {
    buttonSelect();
  }
  previousButtonStateSelect = currentButtonStateSelect;

  // Setup back button
  int currentButtonStateBack = digitalRead(BTN_BACK);
  if (previousButtonStateBack == HIGH && currentButtonStateBack == LOW)
  {
    buttonBack();
  }
  previousButtonStateBack = currentButtonStateBack;
}