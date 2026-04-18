#include <Arduino.h>
#include <OneButton.h>

#define VERBOSE
#include "print_debug.h"
#include "led_blinker.h"
#include "pump_cmd.h"

#define LED_INDICATOR_PIN 3
#define RADIO_EMITTER_PIN 8
#define BUTTON_PIN A1
#define VALVE_PIN 4

LedBlinker ledBlinker(LED_INDICATOR_PIN);
PumpCommand pumpCommand(RADIO_EMITTER_PIN);
OneButton button(BUTTON_PIN, false);

enum class SystemState
{
  IDLE,
  FIRST_PHASE,
  SECOND_PHASE,
  LAST_PHASE,
};

SystemState state = SystemState::IDLE;
unsigned long runStartTime = 0;
// unsigned long triggerTimes[3] = {27 * 60 * 1000UL, 2 * 60 * 1000UL, 1 * 60 * 1000UL};
unsigned long triggerTimes[3] = {12 * 1000UL, 17 * 1000UL, 20 * 1000UL};

void onButtonPress()
{
  if (state == SystemState::IDLE)
    print_debug("\n");

  print_debug("Button pressed, system turned ");

  if (state == SystemState::IDLE)
  {
    ledBlinker.setState(true);
    digitalWrite(VALVE_PIN, HIGH);
    pumpCommand.reset();
    runStartTime = millis();
    print_debugln("ON");
    state = SystemState::FIRST_PHASE;
  }
  else
  {
    ledBlinker.setState(false);
    digitalWrite(VALVE_PIN, LOW);
    print_debugln("OFF");
    state = SystemState::IDLE;
  }
}

void setup()
{
  init_debug();

  button.attachPress(onButtonPress);
  pinMode(VALVE_PIN, OUTPUT);

  print_debugln("\nSetup done!");
}

void loop()
{
  unsigned long now = millis();

  button.tick();

  switch (state)
  {
  case SystemState::IDLE:
    break;

  case SystemState::FIRST_PHASE:
    pumpCommand.updateSend();
    if (now - runStartTime >= triggerTimes[0])
    {
      state = SystemState::SECOND_PHASE;
      print_debugln("Entering second phase...");
    }
    break;

  case SystemState::SECOND_PHASE:
    pumpCommand.updateSend();
    ledBlinker.blinkCustom(200, 800);
    if (now - runStartTime >= triggerTimes[1])
    {
      state = SystemState::LAST_PHASE;
      print_debugln("Entering last phase...");
    }
    break;

  case SystemState::LAST_PHASE:
    pumpCommand.updateSend();
    ledBlinker.blinkCustom(250, 250);
    if (now - runStartTime >= triggerTimes[2])
    {
      ledBlinker.setState(false);
      digitalWrite(VALVE_PIN, LOW);
      state = SystemState::IDLE;
      print_debugln("Timer finished, system turned OFF");
    }
    break;
  }

  delay(1);
}
