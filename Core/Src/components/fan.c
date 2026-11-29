//
// Created by Denys Vovk on 29.11.2026.
//

#include "main.h"
#include "components/fan.h"

#include <stdbool.h>

extern TIM_HandleTypeDef htim2;

bool Fan_Start(void)
{
    __HAL_TIM_SET_COUNTER(&htim2, 0u);

    if (HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1) != HAL_OK)
    {
        return false;
    }

    if (HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2) != HAL_OK)
    {
        (void)HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_1);
        return false;
    }

    return true;
}
