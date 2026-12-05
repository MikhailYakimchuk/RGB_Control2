#ifndef PWM_H
#define PWM_H

#include <stdint.h>

typedef enum {
    PWM_RED,
    PWM_GREEN,
    PWM_BLUE,
    PWM_CHANNEL_COUNT
} PWM_Channel_t;

void PWM_Init(void);

void PWM_SetDutyCycle(PWM_Channel_t channel,
                      uint8_t dutyCycle);

void PWM_EnableChannel(PWM_Channel_t channel);

void PWM_DisableChannel(PWM_Channel_t channel);

#endif