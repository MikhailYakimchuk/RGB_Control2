#include "pwm.h"
#include "ti_msp_dl_config.h"
#include <stdbool.h>

#define PWM_PERIOD 1000U
#define RGB_MAX UINT8_MAX
#define PWM_MIN 0U
#define PWM_OFF_STATE DL_TIMER_FORCE_OUT_LOW
#define PWM_FULL_STATE DL_TIMER_FORCE_OUT_HIGH

static GPTIMER_Regs *const timers[PWM_CHANNEL_COUNT] = {
    [PWM_RED]   = PWM_RB_INST,
    [PWM_GREEN] = PWM_G_INST,
    [PWM_BLUE]  = PWM_RB_INST
};

static const DL_TIMER_CC_INDEX channels[PWM_CHANNEL_COUNT] = {
    [PWM_RED]   = DL_TIMER_CC_0_INDEX,
    [PWM_GREEN] = DL_TIMER_CC_1_INDEX,
    [PWM_BLUE]  = DL_TIMER_CC_1_INDEX
};

static uint8_t dutyCycles[PWM_CHANNEL_COUNT];
static bool enabled[PWM_CHANNEL_COUNT];

static uint32_t brightnessToCompare(uint8_t brightness)
{
    return (PWM_PERIOD - 1U) -
           ((uint32_t)brightness *
           (PWM_PERIOD - 2U) / RGB_MAX);
}

static void ApplyChannel(PWM_Channel_t channel)
{
    uint8_t dutyCycle = dutyCycles[channel];
    DL_TIMER_FORCE_OUT output = PWM_OFF_STATE;

    if (enabled[channel])
    {
        if (dutyCycle == RGB_MAX)
        {
            output = PWM_FULL_STATE;
        }
        else if (dutyCycle != PWM_MIN)
        {
            DL_Timer_setCaptureCompareValue(
                timers[channel],
                brightnessToCompare(dutyCycle),
                channels[channel]);

            output = DL_TIMER_FORCE_OUT_DISABLED;
        }
    }

    DL_Timer_overrideCCPOut(
        timers[channel],
        output,
        DL_TIMER_FORCE_CMPL_OUT_DISABLED,
        channels[channel]);
}

void PWM_Init(void)
{
    for (uint8_t i = 0; i < PWM_CHANNEL_COUNT; i++)
    {
        dutyCycles[i] = PWM_MIN;
        PWM_EnableChannel((PWM_Channel_t)i);
    }
}

void PWM_SetDutyCycle(PWM_Channel_t channel,
                      uint8_t dutyCycle)
{
    if ((unsigned int)channel >= PWM_CHANNEL_COUNT)
        return;

    if (dutyCycles[channel] != dutyCycle)
    {
        dutyCycles[channel] = dutyCycle;
        ApplyChannel(channel);
    }
}

void PWM_EnableChannel(PWM_Channel_t channel)
{
    if ((unsigned int)channel >= PWM_CHANNEL_COUNT)
        return;

    enabled[channel] = true;
    ApplyChannel(channel);
}

void PWM_DisableChannel(PWM_Channel_t channel)
{
    if ((unsigned int)channel >= PWM_CHANNEL_COUNT)
        return;

    enabled[channel] = false;
    ApplyChannel(channel);
}
