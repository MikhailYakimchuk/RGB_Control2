#include "timebase.h"
#include "ti_msp_dl_config.h"

#define CPU_CLOCK_HZ 32000000U
#define MILLISECONDS_PER_SECOND 1000U

static volatile uint32_t milliseconds = 0;

void Timebase_Init(void)
{
    SysTick_Config(
        CPU_CLOCK_HZ / MILLISECONDS_PER_SECOND);
}

uint32_t Timebase_GetMillis(void)
{
    return milliseconds;
}

void SysTick_Handler(void)
{
    milliseconds++;
}