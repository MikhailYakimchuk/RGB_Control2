#ifndef RGB_LED_H
#define RGB_LED_H

#include <stdint.h>

typedef struct
{
    void (*setRed)(uint8_t dutyCycle);
    void (*setGreen)(uint8_t dutyCycle);
    void (*setBlue)(uint8_t dutyCycle);
} RGB_LED_Driver;

typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} RGB_Color;

void RGB_LED_Init(const RGB_LED_Driver *driver);

void RGB_LED_SetColor(
    uint8_t red,
    uint8_t green,
    uint8_t blue);

RGB_Color RGB_LED_GetColor(void);

#endif