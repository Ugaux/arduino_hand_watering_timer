#ifndef LED_BLINKER
#define LED_BLINKER

#include <Arduino.h>

class LedBlinker
{
private:
    unsigned long _lastLedToggle;
    bool _ledState;
    uint8_t _pin;

public:
    LedBlinker(uint8_t pin) : _lastLedToggle(0), _ledState(false), _pin(pin)
    {
        pinMode(_pin, OUTPUT);
    };

    void blink(unsigned long interval)
    {
        unsigned long now = millis();
        if (now - _lastLedToggle >= interval)
        {
            _ledState = !_ledState;
            _lastLedToggle = now;
            digitalWrite(_pin, _ledState);
        }
    }

    void blinkCustom(unsigned long onTime, unsigned long offTime)
    {
        unsigned long now = millis();

        if (_ledState && now - _lastLedToggle >= onTime)
        {
            _ledState = false;
            _lastLedToggle = now;
            digitalWrite(_pin, LOW);
        }
        else if (!_ledState && now - _lastLedToggle >= offTime)
        {
            _ledState = true;
            _lastLedToggle = now;
            digitalWrite(_pin, HIGH);
        }
    }

    void setState(bool state)
    {
        _ledState = state;
        _lastLedToggle = millis();
        digitalWrite(_pin, _ledState ? HIGH : LOW);
    }
};

#endif // LED_BLINKER