#include "timebase.h"
#include "ti_msp_dl_config.h"

#define MILLISECONDS_PER_SECOND 1000U

static volatile uint32_t milliseconds = 0;

void Timebase_Init(void)
{
    SysTick_Config(
        CPUCLK_FREQ / MILLISECONDS_PER_SECOND);
}

uint32_t Timebase_GetMillis(void)
{
    return milliseconds;
}

void SysTick_Handler(void)
{
    milliseconds++;
}
