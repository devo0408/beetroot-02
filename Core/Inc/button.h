#ifndef __BUTTON_H
#define __BUTTON_H

#include <stdint.h>

typedef struct
{
  uint32_t start_us;
  uint32_t bounce_us;
  uint32_t edges;
} Burst;

void  Button_Init(void);
int   ButtonPressed(void);
Burst WaitForPress(void);
Burst WaitForRelease(void);

#endif /* __BUTTON_H */
