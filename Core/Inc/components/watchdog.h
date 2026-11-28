//
// Created by Denys Vovk on 28.11.2026.
//

#ifndef CLION_TEST_STM32_WATCHDOG_H
#define CLION_TEST_STM32_WATCHDOG_H

#include <stdbool.h>

void Watchdog_Init(IWDG_HandleTypeDef* iwdg, TIM_HandleTypeDef* htim);

void Watchdog_StartKicker(void);
void Watchdog_Kick(void);
void Watchdog_OnTick(void);

void Watchdog_CheckResetCause(void);
bool Watchdog_WasIwdgReset(void);

#endif //CLION_TEST_STM32_WATCHDOG_H
