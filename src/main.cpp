#include <Arduino.h>
#include <ezButton.h>

// #define VERBOSE
#include "print_debug.h"
#include "led_blinker.h"
#include "pump_cmd.h"

#define SECONDS 1000UL
#define MINUTES 60 * SECONDS

#define LED_INDICATOR_PIN 3
#define RADIO_EMITTER_PIN 8
#define BUTTON_PIN A1
#define VALVE_PIN 4

LedBlinker ledBlinker(LED_INDICATOR_PIN);
PumpCommand pumpCommand(RADIO_EMITTER_PIN);
ezButton button(BUTTON_PIN, EXTERNAL_PULLDOWN);

enum class SystemState
{
  IDLE,
  FIRST_PHASE,
  SECOND_PHASE,
  LAST_PHASE,
};

SystemState state = SystemState::IDLE;
unsigned long startTime = 0;
unsigned long triggerTimes[3] = {17 * MINUTES + 30 * SECONDS, 19 * MINUTES + 30 * SECONDS, 20 * MINUTES};
// unsigned long triggerTimes[3] = {3 * SECONDS, 7 * SECONDS, 10 * SECONDS};

void turnAllOFF()
{
  ledBlinker.setState(false);
  digitalWrite(VALVE_PIN, LOW);
  state = SystemState::IDLE;
}

void setup()
{
  init_debug();

  button.setDebounceTime(50);
  pinMode(VALVE_PIN, OUTPUT);

  print_debugln("\nSetup done!");
}

void loop()
{
  unsigned long now = millis();

  button.loop();

  switch (state)
  {
  case SystemState::IDLE:
    if (button.isReleased())
    {
      ledBlinker.setState(true);
      digitalWrite(VALVE_PIN, HIGH);
      state = SystemState::FIRST_PHASE;
      print_debugln("\nButton pressed, system turned ON");
      startTime = millis();
      pumpCommand.updateSend(true);
    }
    break;

  case SystemState::FIRST_PHASE:
    pumpCommand.updateSend();
    if (button.isReleased())
    {
      turnAllOFF();
      print_debugln("Button pressed (during 1st phase), system turned OFF");
    }
    else if (now - startTime >= triggerTimes[0])
    {
      state = SystemState::SECOND_PHASE;
      print_debugln("Entering second phase...");
    }
    break;

  case SystemState::SECOND_PHASE:
    pumpCommand.updateSend();
    ledBlinker.blinkCustom(200, 800);
    if (button.isReleased())
    {
      turnAllOFF();
      print_debugln("Button pressed (during 2nd phase), system turned OFF");
    }
    else if (now - startTime >= triggerTimes[1])
    {
      state = SystemState::LAST_PHASE;
      print_debugln("Entering last phase...");
    }
    break;

  case SystemState::LAST_PHASE:
    pumpCommand.updateSend();
    ledBlinker.blinkCustom(250, 250);
    if (button.isReleased())
    {
      turnAllOFF();
      print_debugln("Button pressed (during last phase), system turned OFF");
    }
    else if (now - startTime >= triggerTimes[2])
    {
      turnAllOFF();
      print_debugln("Timer finished, system turned OFF");
    }
    break;
  }

  delay(1);
}