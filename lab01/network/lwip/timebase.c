#include <stdint.h>
#include "lwip/sys.h"

#define SYST_CSR (*(volatile uint32_t *)0xE000E010U)
#define SYST_RVR (*(volatile uint32_t *)0xE000E014U)
#define SYST_CVR (*(volatile uint32_t *)0xE000E018U)

#define SYST_CSR_ENABLE    (1U << 0)
#define SYST_CSR_TICKINT   (1U << 1)
#define SYST_CSR_CLKSOURCE (1U << 2)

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

    SYST_CSR = 0;
    SYST_RVR = (CORE_CLOCK_HZ / SYSTICK_HZ) - 1U;
    SYST_CVR = 0;

    SYST_CSR = SYST_CSR_CLKSOURCE |
               SYST_CSR_TICKINT |
               SYST_CSR_ENABLE;
}