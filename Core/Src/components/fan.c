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

void Fan_Stop()
{
    __HAL_TIM_DISABLE_IT(UPDATE);
    HAL_TIM_PWM_Stop_IT(TIM_IT_CC1);
    HAL_TIM_PWM_Stop(TIM_IT_CC2);

    state = FAN_IDLE;
}
