#include "ChannelManager.h"

// =====================================
// PORTA E PINOS LED
// =====================================
GPIO_TypeDef* const ChannelManager::ledPorts[6] = {
    GPIOA, GPIOB, GPIOB, GPIOB, GPIOB, GPIOB
};

const uint16_t ChannelManager::ledPins[6] = {
    GPIO_PIN_15, GPIO_PIN_3, GPIO_PIN_4,
    GPIO_PIN_5, GPIO_PIN_6, GPIO_PIN_7
};

// =====================================
// PORTA E PINOS PWR
// =====================================
GPIO_TypeDef* const ChannelManager::pwrPorts[6] = {
    GPIOB, GPIOB, GPIOB, GPIOA, GPIOF, GPIOC
};

const uint16_t ChannelManager::pwrPins[6] = {
    GPIO_PIN_13, GPIO_PIN_1, GPIO_PIN_11,
    GPIO_PIN_0, GPIO_PIN_0, GPIO_PIN_14
};


// =====================================
// GPIO INIT — HAL
// =====================================
void ChannelManager::initGPIO() {

    // Habilitar clocks
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();

    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // LEDs
    for (int i = 0; i < 6; i++) {
        GPIO_InitStruct.Pin   = ledPins[i];
        GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull  = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(ledPorts[i], &GPIO_InitStruct);
    }

    // PWR
    for (int i = 0; i < 6; i++) {
        GPIO_InitStruct.Pin   = pwrPins[i];
        GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull  = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(pwrPorts[i], &GPIO_InitStruct);
    }
}


// =====================================
ChannelManager::ChannelManager() {
    initGPIO();

    for (int i = 0; i < 6; i++) {
        HAL_GPIO_WritePin(ledPorts[i], ledPins[i], GPIO_PIN_RESET);
        HAL_GPIO_WritePin(pwrPorts[i], pwrPins[i], GPIO_PIN_RESET);
        timeoutActive[i] = false;
    }
}


// =====================================
void ChannelManager::control(Cmd_t cmd, State_t st, uint8_t ch, uint32_t timeoutMs) {
    if (ch < 1 || ch > 6) return;
    uint8_t i = ch - 1;

    timeoutActive[i] = false;

    if (cmd == RST_CH) {
        HAL_GPIO_WritePin(ledPorts[i], ledPins[i], GPIO_PIN_RESET);
        HAL_GPIO_WritePin(pwrPorts[i], pwrPins[i], GPIO_PIN_RESET);
        return;
    }

    if (cmd == SET_CH) {
        if (st == ON) {
            HAL_GPIO_WritePin(pwrPorts[i], pwrPins[i], GPIO_PIN_SET);
            HAL_GPIO_WritePin(ledPorts[i], ledPins[i], GPIO_PIN_RESET);
        } else {
            HAL_GPIO_WritePin(pwrPorts[i], pwrPins[i], GPIO_PIN_RESET);
            HAL_GPIO_WritePin(ledPorts[i], ledPins[i], GPIO_PIN_SET);
        }
    }

    if (timeoutMs > 0) {
        timeoutActive[i] = true;
        timeoutDuration[i] = timeoutMs;
        timeoutStart[i] = millis();
    }
}


// =====================================
void ChannelManager::set(uint8_t ch, State_t st, uint32_t timeoutMs) {
    control(SET_CH, st, ch, timeoutMs);
}

void ChannelManager::reset(uint8_t ch) {
    control(RST_CH, OFF, ch);
}


// =====================================
void ChannelManager::process() {
    uint32_t now = millis();

    for (int i = 0; i < 6; i++) {
        if (timeoutActive[i] && (now - timeoutStart[i] >= timeoutDuration[i])) {
            HAL_GPIO_WritePin(ledPorts[i], ledPins[i], GPIO_PIN_RESET);
            HAL_GPIO_WritePin(pwrPorts[i], pwrPins[i], GPIO_PIN_RESET);
            timeoutActive[i] = false;
        }
    }
}


// =====================================
bool ChannelManager::isActive(uint8_t ch) {
    if (ch < 1 || ch > 6) return false;
    return timeoutActive[ch - 1];
}
