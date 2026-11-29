
#ifndef __APP_H
#define __APP_H

#include "main.h"

typedef struct {
    IWDG_HandleTypeDef* Watch_Dog_Counter;
    TIM_HandleTypeDef* Watch_Dog_feed_htim;
    TIM_HandleTypeDef* Fan_htim;
} AppParams;


void App_Main(AppParams appParams);

#endif /* __APP_H */
