#include <Arduino.h>
#include <RCSwitch.h>
#include <OneButton.h>

// #define VERBOSE

#ifdef VERBOSE
#define init_debug() Serial.begin(115200);
#define print_debug(x) Serial.print(x)
#define print_debugln(x) Serial.println(x)
#define print_debug2(x, y) \
  print_debug(x);          \
  Serial.print(": ");      \
  print_debug(y);          \
  Serial.print(", ")
#define print_debug2ln(x, y) \
  print_debug(x);            \
  Serial.print(": ");        \
  print_debugln(y)
#else
#define init_debug()
#define print_debug(x)
#define print_debugln(x)
#define print_debug2(x, y)
#define print_debug2ln(x, y)
#endif

#define VALVE_PIN 4
#define LED_INDICATOR_PIN 3
#define RADIO_EMITTER_PIN 8
#define BUTTON_PIN A1

RCSwitch radioCmd = RCSwitch();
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

unsigned long lastLedToggle = 0;
bool ledState = false;

void blinkLed(unsigned long onTime, unsigned long offTime)
{
  unsigned long now = millis();

  if (ledState && now - lastLedToggle >= onTime)
  {
    ledState = false;
    lastLedToggle = now;
    digitalWrite(LED_INDICATOR_PIN, LOW);
  }
  else if (!ledState && now - lastLedToggle >= offTime)
  {
    ledState = true;
    lastLedToggle = now;
    digitalWrite(LED_INDICATOR_PIN, HIGH);
  }
}

void blinkLedOld(unsigned long interval)
{
  if (millis() - lastLedToggle >= interval)
  {
    lastLedToggle = millis();
    ledState = !ledState;
    digitalWrite(LED_INDICATOR_PIN, ledState);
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
  digitalWrite(LED_INDICATOR_PIN, LOW);
  digitalWrite(VALVE_PIN, LOW);
}

void onButtonPress()
{
  if (state == STATE_IDLE)
    print_debug("\n");

  print_debug("Button pressed, system turned ");

  if (state == STATE_IDLE)
  {
    ledState = true;
    digitalWrite(LED_INDICATOR_PIN, ledState);
    digitalWrite(VALVE_PIN, HIGH);
    lastPumpCmdSend = 0;
    lastLedToggle = 0;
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
    blinkLed(200, 800);
    if (elapsed >= 17UL * 1000UL)
    {
      state = STATE_LAST_PHASE;
      print_debugln("Entering last phase...");
    }
    break;

  case STATE_LAST_PHASE:
    updatePumpCmdSend();
    blinkLed(250, 250);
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
  pinMode(LED_INDICATOR_PIN, OUTPUT);
  button.attachPress(onButtonPress);

  print_debugln("\nSetup done!");
}

void loop()
{
  button.tick();

  run();

  delay(1);
}
