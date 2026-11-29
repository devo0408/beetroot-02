# Fan Control — STM32F411CEU6 (Black Pill)

## Task

The fan is a motor or a relay. It turns on periodically for a fixed time.

Requirements:

- Timers must run independently of the code in the main loop.
- Do not use `delay()` to implement the task.
- The cycle repeats without `loop()` / task involvement.
- On-time and period are set by variables or macros.

For debugging you may:

- replace 1 hour with a few seconds;
- replace 15 minutes with a proportionally shorter interval.

Optional:

- Watchdog
- State logging
- Protection against repeated start
- LED indicators that mirror the current state

## Algorithm

1. **Startup:** HAL, HSI 16 MHz clock, GPIO, IWDG (~2 s), TIM2, TIM3.
2. **`Fan_Start()`** starts TIM2 in PWM mode (1 ms tick, 60 s period):
   - 0–15 s: PA0 = HIGH → **relay ON**, LED on PA1 is lit;
   - 15–60 s: PA0 = LOW → **relay OFF**;
   - the cycle then repeats in hardware, with no code involved.

   A repeated `Fan_Start()` call does nothing.
3. **TIM3, every 500 ms**, checks TIM2: is the counter enabled and has `CNT` changed.
   - TIM2 healthy → IWDG refresh, PC13 blinks at 1 Hz.
   - Failure → `FAN_FAULT` state, PC13 stays lit, refresh stops → IWDG reset in ~2 s.
   - After an IWDG reset PC13 stays lit for 3 s, then blinks again.
4. **Main loop:** only `__WFI()` (CPU sleeps).

Debugging: 1 h → 60 s, 15 min → 15 s (4:1 ratio). For other timings change TIM2 `Period` and `Pulse` in CubeMX.

## Schematic

```
                         Relay module (active-LOW)
                        ┌─────────────┐
 Black Pill 5V  ────────┤ VCC         │
                  ┌─────┤ IN          │      COM ──┐
                  │    ┌┤ GND         │            ├── fan power line
                  │    │└─────────────┘      NO  ──┘
                C │    │
               ┌──┴──┐ │      R1 = 2.2 kΩ
 PA0 ──[ R1 ]─┬┤B NPN│ │      R2 = 10 kΩ (base → GND)
              │└──┬──┘ │      NPN = BC547 / 2N2222 / S8050
              │   │ E  │
            [ R2 ]│    │
              │   │    │
 GND ─────────┴───┴────┘

 PA1 ──[ 470 Ω ]──▶|── GND       "fan" LED
 PC13                            on-board LED (heartbeat)
```

- PA0 = HIGH → transistor on → IN = GND → **relay ON**.
- PA0 = LOW → transistor off → **relay OFF**.
- R2 keeps the transistor off during startup.
- TO-92 pinout depends on the manufacturer: BC547 — C-B-E, 2N2222A — E-B-C.
- If the module has an **H/L** jumper, set it to **H** and connect IN directly to PA0, no transistor needed.

## Build

```sh
cmake --preset Debug
cmake --build build/Debug
```
