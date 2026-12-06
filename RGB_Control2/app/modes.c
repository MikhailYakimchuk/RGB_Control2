#include "modes.h"
#include "light_sensor.h"
#include "rgb_led.h"

#define RGB_MAX 255U
#define LIGHT_MAX 100U
#define LIGHT_MIDDLE 50U

static Mode currentMode;

static void ProcessLightMode(void)
{
    uint8_t light = LightSensor_GetPercent();

    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;

    if (light <= LIGHT_MIDDLE)
    {
        green = light * RGB_MAX / LIGHT_MIDDLE;
        blue = RGB_MAX - green;
    }
    else
    {
        red = (light - LIGHT_MIDDLE) *
              RGB_MAX / LIGHT_MIDDLE;

        green = RGB_MAX - red;
    }

    RGB_LED_SetColor(red, green, blue);
}

static void ProcessTemperatureMode(void)
{
    
}

static void ProcessManualMode(void)
{
    
}

void Modes_Init(void)
{
    currentMode = MODE_LIGHT;
}

void Modes_SetMode(Mode mode)
{
    currentMode = mode;
}

Mode Modes_GetMode(void)
{
    return currentMode;
}

void Modes_Process(void)
{
    switch (currentMode)
    {
        case MODE_LIGHT:
            ProcessLightMode();
            break;

        case MODE_TEMPERATURE:
            ProcessTemperatureMode();
            break;

        case MODE_MANUAL:
            ProcessManualMode();
            break;

        default:
            break;
    }
}