#include "button.h"
#include "main.h"

#define SETTLE_US  20000   /* no edges time in microseconds */

extern TIM_HandleTypeDef htim2;

static volatile uint32_t first_edge_us;
static volatile uint32_t last_edge_us;
static volatile uint32_t edge_count;

static uint32_t micros(void)
{
  return __HAL_TIM_GET_COUNTER(&htim2);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  uint32_t now = micros();

  if (edge_count == 0)
  {
    first_edge_us = now;
  }

  last_edge_us = now;

  edge_count++;
}

void Button_Init(void)
{
  HAL_TIM_Base_Start(&htim2);
}

int ButtonPressed(void)
{
  return HAL_GPIO_ReadPin(BUTTON_GPIO_Port, BUTTON_Pin) == GPIO_PIN_RESET;
}

static Burst WaitForBurst(void)
{
  Burst burst;

  while (1)
  {
    HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, ButtonPressed() ? GPIO_PIN_RESET : GPIO_PIN_SET);

    __disable_irq();
    if (edge_count > 0 && micros() - last_edge_us >= SETTLE_US)
    {
      burst.start_us = first_edge_us;
      burst.bounce_us = last_edge_us - first_edge_us;
      burst.edges = edge_count;

      edge_count = 0;

      __enable_irq();

      return burst;
    }
    __enable_irq();
  }
}

Burst WaitForPress(void)
{
  Burst burst;
  do
  {
    burst = WaitForBurst();
  } while (!ButtonPressed());
  return burst;
}

Burst WaitForRelease(void)
{
  Burst burst;
  do
  {
    burst = WaitForBurst();
  } while (ButtonPressed());
  return burst;
}
