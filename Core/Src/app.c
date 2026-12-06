#include "app.h"
#include "button.h"
#include "log.h"

#define PRESSES 10

static void PrintStats(const char *name, const Burst *bursts)
{
  uint32_t sum = 0, min = UINT32_MAX, max = 0;

  for (int i = 0; i < PRESSES; i++)
  {
    uint32_t us = bursts[i].bounce_us;

    sum += us;
    if (us < min) min = us;
    if (us > max) max = us;
  }

  Print("%-7s: avg %lu us, min %lu us, max %lu us\r\n", name, sum / PRESSES, min, max);
}

static void App_Init(void)
{
  Button_Init();
}

static void App_Superloop(void)
{
  Burst presses[PRESSES];
  Burst releases[PRESSES];

  while (1)
  {
    Print("\r\nPress the button %d times...\r\n", PRESSES);

    for (int i = 0; i < PRESSES; i++)
    {
      presses[i]  = WaitForPress();
      releases[i] = WaitForRelease();

      Print("#%02d  PRESS: %5lu us (%lu edges)   RELEASE: %5lu us (%lu edges)   hold %lu ms\r\n",
            i + 1,
            presses[i].bounce_us, presses[i].edges,
            releases[i].bounce_us, releases[i].edges,
            (releases[i].start_us - presses[i].start_us) / 1000);
    }

    Print("\r\n==== RESULTS (%d presses) ====\r\n", PRESSES);
    PrintStats("PRESS", presses);
    PrintStats("RELEASE", releases);
  }
}

void App_Main(void)
{
  App_Init();
  App_Superloop();
}
