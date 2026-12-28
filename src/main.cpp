#include <Arduino.h>
#include "display.hpp"
#include "navigation.hpp"
#include "buttons.hpp"

void setup()
{
  Serial.begin(115200);

  initializeDisplay();
  initializeButtons();

  drawHomeScreen();

  Serial.println("Home screen initialized!");
}

void loop()
{
  handleButtons();
}