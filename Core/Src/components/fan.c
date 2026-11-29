//
// Created by Denys Vovk on 29.11.2026.
//

#include "main.h"
#include "components/fan.h"

#include <stdbool.h>

static volatile TIM_HandleTypeDef* fan_htim2;

static volatile FanState state = FAN_IDLE;
static volatile uint32_t cycleCount;
static volatile uint32_t offCount;

static uint32_t lastCnt;

void Fan_Init(TIM_HandleTypeDef* htim)
{
    fan_htim2 = htim;
}

bool Fan_Start()
{
    bool isFanOn = state != FAN_IDLE;
    bool isFanCounterEnabled = (fan_htim2->Instance->CR1 & TIM_CR1_CEN) != 0u; // checking Control Register
    if (isFanOn || isFanCounterEnabled)
    {
        return false;
    }

    // reset TIM2
    __HAL_TIM_SET_COUNTER(fan_htim2, 0u);
    __HAL_TIM_CLEAR_FLAG(fan_htim2, TIM_FLAG_UPDATE);
    __HAL_TIM_CLEAR_FLAG(fan_htim2, TIM_FLAG_CC1);

    state = FAN_ON;

    if (HAL_TIM_PWM_Start_IT(fan_htim2, TIM_CHANNEL_1) != HAL_OK)
    {
        state = FAN_IDLE;
        return false;
    }

    if (HAL_TIM_PWM_Start(fan_htim2, TIM_CHANNEL_2) != HAL_OK)
    {
        (void)HAL_TIM_PWM_Stop_IT(fan_htim2, TIM_CHANNEL_1);
        state = FAN_IDLE;
        return false;
    }

    __HAL_TIM_ENABLE_IT(fan_htim2, TIM_IT_UPDATE);

    return true;
}

void Fan_Stop(void)
{
    __HAL_TIM_DISABLE_IT(fan_htim2, TIM_IT_UPDATE);

    HAL_TIM_PWM_Stop_IT(fan_htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(fan_htim2, TIM_CHANNEL_2);

    state = FAN_IDLE;
}

void Fan_OnCompare(void)
{
    if (state == FAN_ON)
    {
        state = FAN_OFF;
        offCount++;
    }
}

void Fan_OnPeriod(void)
{
    if (state == FAN_OFF)
    {
        state = FAN_ON;
        cycleCount++;
    }
}

FanState Fan_GetState(void)
{
    return state;
}

uint32_t Fan_GetCycleCount(void)
{
    return cycleCount;
}

void Fan_SetFault(void)
{
    state = FAN_FAULT;
}

bool Fan_IsHealthy(void)
{
    uint32_t cnt = fan_htim2->Instance->CNT;
    bool running = (fan_htim2->Instance->CR1 & TIM_CR1_CEN) != 0u;
    bool counting = cnt != lastCnt;
    lastCnt = cnt;

    return state != FAN_FAULT && running && counting;
}
