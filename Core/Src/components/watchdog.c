//
// Created by Denys Vovk on 28.11.2026.
//

#include <stdbool.h>
#include "main.h"
#include "components/fan.h"

#define RESET_INDICATION_TICKS 6u // 6 x 500 ms = 3 s

static IWDG_HandleTypeDef* iwdg;
static TIM_HandleTypeDef* htim3;

static volatile bool wasIwdgReset;
static volatile uint32_t resetIndicationTicks;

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

    resetIndicationTicks = wasIwdgReset ? RESET_INDICATION_TICKS : 0u;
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

static void UpdateHeartbeatLed(void)
{
    if (Fan_GetState() == FAN_FAULT || resetIndicationTicks > 0u)
    {
        HAL_GPIO_WritePin(LED_HEARTBEAT_GPIO_Port, LED_HEARTBEAT_Pin, GPIO_PIN_RESET);
        if (resetIndicationTicks > 0u)
        {
            resetIndicationTicks--;
        }
    }
    else
    {
        HAL_GPIO_TogglePin(LED_HEARTBEAT_GPIO_Port, LED_HEARTBEAT_Pin);
    }
}

void Watchdog_OnTick(void)
{
    if (Fan_IsHealthy())
    {
        HAL_IWDG_Refresh(iwdg);
    }
    else
    {
        Fan_SetFault();
    }

    UpdateHeartbeatLed();
}