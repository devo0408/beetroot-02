//
// Created by Denys Vovk on 29.11.2026.
//

#ifndef CLION_TEST_STM32_FAN_H
#define CLION_TEST_STM32_FAN_H

#include <stdbool.h>

typedef enum {
    FAN_IDLE,
    FAN_ON,
    FAN_OFF,
    FAN_FAULT
} FanState;

void Fan_Init(TIM_HandleTypeDef* htim);

bool Fan_Start();
void Fan_Stop(void);
FanState Fan_GetState(void);
uint32_t Fan_GetCycleCount(void);
void Fan_SetFault(void);
bool Fan_IsHealthy(void);

void Fan_OnCompare(void);
void Fan_OnPeriod(void);

#endif //CLION_TEST_STM32_FAN_H
