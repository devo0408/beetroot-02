//
// Created by Denys Vovk on 29.11.2026.
//

#include "main.h"
#include "components/fan.h"

#include <stdbool.h>

static  TIM_HandleTypeDef* fan_htim2;

void Fan_Init(TIM_HandleTypeDef* htim)
{
    fan_htim2 = htim;
}

bool Fan_Start()
{
    __HAL_TIM_SET_COUNTER(fan_htim2, 0u);

    if (HAL_TIM_PWM_Start(fan_htim2, TIM_CHANNEL_1) != HAL_OK)
    {
        return false;
    }

    if (HAL_TIM_PWM_Start(fan_htim2, TIM_CHANNEL_2) != HAL_OK)
    {
        (void)HAL_TIM_PWM_Stop(fan_htim2, TIM_CHANNEL_1);
        return false;
    }

    return true;
}
