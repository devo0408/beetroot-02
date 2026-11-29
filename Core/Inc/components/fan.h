//
// Created by Denys Vovk on 29.11.2026.
//

#ifndef CLION_TEST_STM32_FAN_H
#define CLION_TEST_STM32_FAN_H

#include <stdbool.h>

void Fan_Init(TIM_HandleTypeDef* htim);
bool Fan_Start();

#endif //CLION_TEST_STM32_FAN_H
