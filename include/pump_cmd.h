#ifndef PUMP_CMD
#define PUMP_CMD

#include <RCSwitch.h>

class PumpCommand
{
private:
    unsigned long _lastPumpCmdSend = 0;
    bool _sending = false;
    RCSwitch radioCmd;
    uint8_t _pin;
    uint16_t _loopDelay;

public:
    PumpCommand(uint8_t pin, uint16_t loopDelay = 1000) : _pin(pin), _loopDelay(loopDelay)
    {
        radioCmd.enableTransmit(pin);
        radioCmd.setProtocol(1);
        radioCmd.setPulseLength(346);
        radioCmd.setRepeatTransmit(2);
    };

    void sendNow()
    {
        unsigned long now = millis();
        radioCmd.send("101000000110101010110100"); // 'C' remote button
        print_debug2ln("Pump command sent (ms)", millis() - now);
        _lastPumpCmdSend = now;
    }

    void loop()
    {
        if (_sending and (millis() - _lastPumpCmdSend >= _loopDelay))
            sendNow();
    }

    void startSend()
    {
        _sending = true;
        sendNow();
    };

    void stopSend() { _sending = false; };
};

#endif // PUMP_CMD