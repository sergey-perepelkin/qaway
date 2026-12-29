#include <stdint.h>
#include "lwip/sys.h"
#include "stm32f4xx.h"

#define CORE_CLOCK_HZ 16000000U
#define SYSTICK_HZ    1000U

static volatile uint32_t system_time_ms;

void SysTick_Handler(void)
{
    system_time_ms++;
}

u32_t sys_now(void)
{
    return system_time_ms;
}

void systick_init(void)
{
    system_time_ms = 0;
    SysTick->CTRL = 0;
    SysTick->LOAD = (CORE_CLOCK_HZ / SYSTICK_HZ) - 1U;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_TICKINT_Msk |
                    SysTick_CTRL_ENABLE_Msk;

}