#include "rgb_led.h"

void RGB_LED_Init(RGB_LED_t *driver)
{
    RGB_LED_SetColor(driver, 0, 0, 0);
}

void RGB_LED_SetColor(RGB_LED_t *driver,
                      uint8_t red,
                      uint8_t green,
                      uint8_t blue)
{
    driver->setRed(red);
    driver->setGreen(green);
    driver->setBlue(blue);
}