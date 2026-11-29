/**
  ******************************************************************************
  * @file           : app.c
  * @brief          : Application implementation
  ******************************************************************************
  */
#include "app.h"
#include "main.h"
#include "components/fan.h"
#include "components/watchdog.h"

static void App_Init(AppParams appParams)
{
  Watchdog_CheckResetCause();
  Watchdog_Init(appParams.Watch_Dog_Counter, appParams.Watch_Dog_feed_htim);

  Fan_Init(appParams.Fan_htim);
  Fan_Start();

  Watchdog_StartKicker();
}

static void App_Superloop(void)
{
  while (1)
  {
    __WFI(); // to reduce battery consuming
  }
}

void App_Main(AppParams appParams)
{
  App_Init(appParams);
  App_Superloop();
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2)
  {
    Fan_OnPeriod();
  }
  else if (htim->Instance == TIM3)
  {
    Watchdog_OnTick();
  }
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
  if (htim->Instance == TIM2 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
  {
    Fan_OnCompare();
  }
}
