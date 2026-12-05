#include "pwm.h"
#include "ti_msp_dl_config.h"

#define PWM_PERIOD 1000U
#define RGB_MAX 255U
#define PWM_MIN 0U
#define PWM_OFF_STATE DL_TIMER_FORCE_OUT_LOW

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

static uint32_t brightnessToCompare(uint8_t brightness)
{
    return (PWM_PERIOD - 1U) -
           ((uint32_t)brightness *
           (PWM_PERIOD - 2U) / RGB_MAX);
}

void PWM_Init(void)
{
    for (uint8_t i = 0; i < PWM_CHANNEL_COUNT; i++)
    {
        PWM_SetDutyCycle(i, PWM_MIN);
        PWM_EnableChannel(i);
    }
}

void PWM_SetDutyCycle(PWM_Channel_t channel,
                      uint8_t dutyCycle)
{
    if ((unsigned int)channel >= PWM_CHANNEL_COUNT)
        return;

    uint32_t compare = brightnessToCompare(dutyCycle);

    DL_Timer_setCaptureCompareValue(
        timers[channel],
        compare,
        channels[channel]
    );
}

void PWM_EnableChannel(PWM_Channel_t channel)
{
    if ((unsigned int)channel >= PWM_CHANNEL_COUNT)
        return;

    DL_Timer_overrideCCPOut(
        timers[channel],
        DL_TIMER_FORCE_OUT_DISABLED,
        DL_TIMER_FORCE_CMPL_OUT_DISABLED,
        channels[channel]
    );
}

void PWM_DisableChannel(PWM_Channel_t channel)
{
    if ((unsigned int)channel >= PWM_CHANNEL_COUNT)
        return;

    DL_Timer_overrideCCPOut(
        timers[channel],
        PWM_OFF_STATE,
        DL_TIMER_FORCE_CMPL_OUT_DISABLED,
        channels[channel]
    );
}