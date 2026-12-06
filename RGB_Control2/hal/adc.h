#ifndef ADC_H
#define ADC_H

#include <stdint.h>

typedef enum
{
    ADC_LIGHT = 0,
    ADC_TEMPERATURE,
    ADC_CHANNEL_COUNT
} ADC_Channel;

void ADC_Init(void);
void ADC_Process(uint32_t now);
uint16_t ADC_GetResult(uint8_t channel);

#endif