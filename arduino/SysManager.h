#ifndef SYSMANAGER_H
#define SYSMANAGER_H

#include <Arduino.h>

class SysManager {
public:
    SysManager(uint32_t validationMs);

    void begin();
    void process();
    void autoKill();
    bool isAlive();

private:
    static void validationISR();
    static void runtimeKillISR();

    static volatile bool validationAbortFlag;
    static volatile bool killFlag;

    void initGPIO();

    uint32_t _validationMs;
    bool _alive;
};

#endif
