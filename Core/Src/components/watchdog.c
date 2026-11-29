//
// Created by Denys Vovk on 28.11.2026.
//

#include <stdbool.h>
#include "main.h"

static IWDG_HandleTypeDef* iwdg;
static TIM_HandleTypeDef* htim3;

static volatile bool wasIwdgReset;

void Watchdog_Init(IWDG_HandleTypeDef* iwdgValue, TIM_HandleTypeDef* htim) {
    iwdg = iwdgValue;
    htim3 = htim;

    __HAL_DBGMCU_FREEZE_IWDG();
    __HAL_DBGMCU_FREEZE_TIM2();
    __HAL_DBGMCU_FREEZE_TIM3();

    HAL_DBGMCU_EnableDBGSleepMode();
}

void Watchdog_CheckResetCause(void)
{
    wasIwdgReset = (__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) != RESET);
    __HAL_RCC_CLEAR_RESET_FLAGS();
}

void Watchdog_Kick(void)
{
    HAL_IWDG_Refresh(iwdg);
}

bool Watchdog_WasIwdgReset(void)
{
    return wasIwdgReset;
}

void Watchdog_StartKicker(void)
{
    HAL_TIM_Base_Start_IT(htim3);
}

void Watchdog_OnTick(void)
{
    HAL_IWDG_Refresh(iwdg);
    HAL_GPIO_TogglePin(LED_HEARTBEAT_GPIO_Port, LED_HEARTBEAT_Pin);
}