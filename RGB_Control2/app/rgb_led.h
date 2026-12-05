#ifndef RGB_LED_H
#define RGB_LED_H

#include <stdint.h>

typedef struct {
    void (*setRed)(uint8_t dutyCycle);
    void (*setGreen)(uint8_t dutyCycle);
    void (*setBlue)(uint8_t dutyCycle);
} RGB_LED_t;

void RGB_LED_Init(RGB_LED_t *driver);

void RGB_LED_SetColor(RGB_LED_t *driver,
                      uint8_t red,
                      uint8_t green,
                      uint8_t blue);

#endif 