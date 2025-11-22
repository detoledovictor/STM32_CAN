#ifndef CHANNELMANAGER_H
#define CHANNELMANAGER_H

#include <Arduino.h>

enum Cmd_t   { RST_CH, SET_CH };
enum State_t { OFF, ON };

class ChannelManager {
public:
    ChannelManager();

    void control(Cmd_t cmd, State_t st, uint8_t ch, uint32_t timeoutMs = 0);
    void set(uint8_t ch, State_t st, uint32_t timeoutMs = 0);
    void reset(uint8_t ch);
    void process();
    bool isActive(uint8_t ch);

private:
    void initGPIO();    // <-- HAL init

    static GPIO_TypeDef* const ledPorts[6];
    static const uint16_t      ledPins[6];

    static GPIO_TypeDef* const pwrPorts[6];
    static const uint16_t      pwrPins[6];

    uint32_t timeoutStart[6];
    uint32_t timeoutDuration[6];
    bool timeoutActive[6];
};

#endif
