#ifndef PUMP_CMD
#define PUMP_CMD

#include <RCSwitch.h>

class PumpCommand
{
private:
    unsigned long _lastPumpCmdSend = 0;
    RCSwitch radioCmd;
    uint8_t _pin;

public:
    PumpCommand(uint8_t pin) : _lastPumpCmdSend(0), _pin(pin)
    {
        radioCmd.enableTransmit(pin);
        radioCmd.setProtocol(1);
        radioCmd.setPulseLength(346);
        radioCmd.setRepeatTransmit(2);
    };

    void updateSend(bool force = false)
    {
        unsigned long now = millis();
        if (force or now - _lastPumpCmdSend >= 1000)
        {
            radioCmd.send("101000000110101010110100"); // 'C' remote button
            if (force)
                print_debug("(forced) ");
            print_debug2ln("Pump command sent (ms)", millis() - now);
            _lastPumpCmdSend = now;
        }
    }
};

#endif // PUMP_CMD