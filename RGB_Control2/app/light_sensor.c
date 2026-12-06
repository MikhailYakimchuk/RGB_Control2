#include "light_sensor.h"

#define LIGHT_ADC_MIN 10U
#define LIGHT_ADC_MAX 1000U
#define PERCENT_MAX 100U

static const LightSensor_Driver *sensor;

void LightSensor_Init(const LightSensor_Driver *driver)
{
    sensor = driver;
}

uint16_t LightSensor_GetRaw(void)
{
    return sensor->getADCValue();
}

uint8_t LightSensor_GetPercent(void)
{
    uint16_t raw = LightSensor_GetRaw();

    if (raw <= LIGHT_ADC_MIN)
    {
        return 0;
    }

    if (raw >= LIGHT_ADC_MAX)
    {
        return PERCENT_MAX;
    }

    return (uint8_t)(
        (uint32_t)(raw - LIGHT_ADC_MIN) * PERCENT_MAX /
        (LIGHT_ADC_MAX - LIGHT_ADC_MIN));
}