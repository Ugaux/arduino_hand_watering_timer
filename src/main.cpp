#include <Arduino.h>
#include <RCSwitch.h>
#include <OneButton.h>

#define VERBOSE
#include "print_debug.h"
#include "led_blinker.h"

#define VALVE_PIN 4
#define LED_INDICATOR_PIN 3
#define RADIO_EMITTER_PIN 8
#define BUTTON_PIN A1

LedBlinker ledIndicator(LED_INDICATOR_PIN);
RCSwitch radioCmd;
OneButton button(BUTTON_PIN, false);

unsigned long lastPumpCmdSend = 0;

void updatePumpCmdSend()
{
  unsigned long now = millis();
  if (now - lastPumpCmdSend > 1000)
  {
    radioCmd.send("101000000110101010110100"); // 'C' remote button
    print_debug2ln("Pump command sent (ms)", millis() - now);
    lastPumpCmdSend = now;
  }
}

enum SystemState
{
  STATE_IDLE,
  STATE_1ST_PHASE,
  STATE_2ND_PHASE,
  STATE_LAST_PHASE,
};

SystemState state = STATE_IDLE;
unsigned long runStartTime = 0;

void turnOFF()
{
  ledIndicator.setState(false);
  digitalWrite(VALVE_PIN, LOW);
}

void onButtonPress()
{
  if (state == STATE_IDLE)
    print_debug("\n");

  print_debug("Button pressed, system turned ");

  if (state == STATE_IDLE)
  {
    digitalWrite(VALVE_PIN, HIGH);
    ledIndicator.setState(true);
    lastPumpCmdSend = 0;
    runStartTime = millis();
    print_debugln("ON");
    state = STATE_1ST_PHASE;
  }
  else
  {
    turnOFF();
    print_debugln("OFF");
    state = STATE_IDLE;
  }
}

void run()
{
  unsigned long now = millis();
  unsigned long elapsed = now - runStartTime;

  switch (state)
  {
  case STATE_IDLE:
    break;

  case STATE_1ST_PHASE:
    updatePumpCmdSend();
    if (elapsed >= 12UL * 1000UL)
    {
      state = STATE_2ND_PHASE;
      print_debugln("Entering second phase...");
    }
    break;

  case STATE_2ND_PHASE:
    updatePumpCmdSend();
    ledIndicator.blinkCustom(200, 800);
    if (elapsed >= 17UL * 1000UL)
    {
      state = STATE_LAST_PHASE;
      print_debugln("Entering last phase...");
    }
    break;

  case STATE_LAST_PHASE:
    updatePumpCmdSend();
    ledIndicator.blinkCustom(250, 250);
    if (elapsed >= 20UL * 1000UL)
    {
      turnOFF();
      state = STATE_IDLE;
      print_debugln("Timer finished, system turned OFF");
    }
    break;
  }
}

void setup()
{
  init_debug();

  radioCmd.enableTransmit(RADIO_EMITTER_PIN);
  radioCmd.setProtocol(1);
  radioCmd.setPulseLength(346);
  radioCmd.setRepeatTransmit(2);
  pinMode(VALVE_PIN, OUTPUT);
  button.attachPress(onButtonPress);

  print_debugln("\nSetup done!");
}

void loop()
{
  button.tick();

  run();

  delay(1);
}
