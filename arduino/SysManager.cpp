#include "SysManager.h"

// HAL pins (bitmask)
static GPIO_TypeDef* const PWR_PORT = GPIOB;
static const uint16_t      PWR_PIN_HAL  = GPIO_PIN_15;

static GPIO_TypeDef* const EXT_PORT = GPIOA;
static const uint16_t      EXT_PIN_HAL  = GPIO_PIN_8;

volatile bool SysManager::validationAbortFlag = false;
volatile bool SysManager::killFlag = false;

SysManager::SysManager(uint32_t validationMs)
: _validationMs(validationMs), _alive(false)
{}

void SysManager::initGPIO() {
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // PWR output
    GPIO_InitStruct.Pin   = PWR_PIN_HAL;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(PWR_PORT, &GPIO_InitStruct);

    // EXT input with NO pull — because pull-up is external
    GPIO_InitStruct.Pin  = EXT_PIN_HAL;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;   // ← correto
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(EXT_PORT, &GPIO_InitStruct);
}

void SysManager::validationISR() {
    validationAbortFlag = true;
}

void SysManager::runtimeKillISR() {
    killFlag = true;
}

void SysManager::autoKill() {
    HAL_GPIO_WritePin(PWR_PORT, PWR_PIN_HAL, GPIO_PIN_RESET);
    _alive = false;
}

void SysManager::begin() {
    initGPIO();

    HAL_GPIO_WritePin(PWR_PORT, PWR_PIN_HAL, GPIO_PIN_SET);
    HAL_Delay(10);

    // falso start
    if (HAL_GPIO_ReadPin(EXT_PORT, EXT_PIN_HAL) == GPIO_PIN_SET) {
        autoKill();
        return;
    }

    validationAbortFlag = false;

    // INTERRUPÇÃO → Arduino usa pino lógico (PA8), não HAL
    attachInterrupt(PA8, validationISR, RISING);

    unsigned long t0 = millis();
    while (millis() - t0 < _validationMs) {
        if (validationAbortFlag) {
            detachInterrupt(PA8);
            autoKill();
            return;
        }
    }

    detachInterrupt(PA8);

    _alive = true;

    killFlag = false;
    attachInterrupt(PA8, runtimeKillISR, FALLING);
}

void SysManager::process() {
    if (!_alive) return;

    if (killFlag) {
        killFlag = false;
        autoKill();
    }
}

bool SysManager::isAlive() {
    return _alive;
}
