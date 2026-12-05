#include "rgb_led.h"

static const RGB_LED_Driver *ledDriver;
static RGB_Color currentColor;

void RGB_LED_Init(const RGB_LED_Driver *driver)
{
    ledDriver = driver;

    RGB_LED_SetColor(0, 0, 0);
}

void RGB_LED_SetColor(
    uint8_t red,
    uint8_t green,
    uint8_t blue)
{
    currentColor.red = red;
    currentColor.green = green;
    currentColor.blue = blue;

    ledDriver->setRed(red);
    ledDriver->setGreen(green);
    ledDriver->setBlue(blue);
}

RGB_Color RGB_LED_GetColor(void)
{
    return currentColor;
}