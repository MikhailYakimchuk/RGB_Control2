#include "adc.h"
#include "ti_msp_dl_config.h"
#include <stdbool.h>

#define ADC_INTERVAL_MS 100U

static volatile uint16_t results[ADC_CHANNEL_COUNT];
static volatile bool busy = false;

static uint32_t lastMeasurement = 0;

void ADC_Init(void)
{
    DL_ADC12_enableInterrupt(
        ADC12_0_INST,
        DL_ADC12_INTERRUPT_MEM0_RESULT_LOADED |
        DL_ADC12_INTERRUPT_MEM1_RESULT_LOADED);

    NVIC_EnableIRQ(ADC12_0_INST_INT_IRQN);
}

void ADC_Process(uint32_t now)
{
    if (busy ||
        (now - lastMeasurement < ADC_INTERVAL_MS))
    {
        return;
    }

    lastMeasurement = now;
    busy = true;

    DL_ADC12_enableConversions(ADC12_0_INST);
    DL_ADC12_startConversion(ADC12_0_INST);
}

uint16_t ADC_GetResult(uint8_t channel)
{
    if (channel >= ADC_CHANNEL_COUNT)
    {
        return 0;
    }

    return results[channel];
}

void ADC12_0_INST_IRQHandler(void)
{
    switch (DL_ADC12_getPendingInterrupt(ADC12_0_INST))
    {
        case DL_ADC12_IIDX_MEM0_RESULT_LOADED:

            results[ADC_LIGHT] = DL_ADC12_getMemResult(
                ADC12_0_INST,
                DL_ADC12_MEM_IDX_0);

            break;

        case DL_ADC12_IIDX_MEM1_RESULT_LOADED:

            results[ADC_TEMPERATURE] = DL_ADC12_getMemResult(
                ADC12_0_INST,
                DL_ADC12_MEM_IDX_1);

            busy = false;

            break;

        default:
            break;
    }
}