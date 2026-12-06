#include "tmp6131dect.h"
#include <math.h>

#define ADC_LEVELS 4096.0f
#define BIAS_RESISTANCE 10000.0f

#define TEMP_MIN (-40.0f)
#define TEMP_MAX 125.0f
#define ITERATIONS 20U

#define A0 8494.749815f
#define A1 54.748495f
#define A2 0.150929981f
#define A3 0.000059112587f
#define A4 0.000000251992f

static const TMP6131DECT_Driver *sensor;

void TMP6131DECT_Init(
    const TMP6131DECT_Driver *driver)
{
    sensor = driver;
}

uint16_t TMP6131DECT_GetRaw(void)
{
    return sensor->getADCValue();
}

float TMP6131DECT_GetResistance(void)
{
    float adc = TMP6131DECT_GetRaw();

    return BIAS_RESISTANCE * adc /
           (ADC_LEVELS - adc);
}

static float ResistanceAtTemperature(float t)
{
    return ((((A4 * t + A3) * t + A2)
              * t + A1) * t + A0);
}

float TMP6131DECT_GetTemperature(void)
{
    float resistance = TMP6131DECT_GetResistance();

    if (resistance < ResistanceAtTemperature(TEMP_MIN) ||
        resistance > ResistanceAtTemperature(TEMP_MAX))
    {
        return NAN;
    }

    float low = TEMP_MIN;
    float high = TEMP_MAX;

    for (uint8_t i = 0; i < ITERATIONS; i++)
    {
        float middle = (low + high) / 2.0f;

        if (ResistanceAtTemperature(middle) < resistance)
        {
            low = middle;
        }
        else
        {
            high = middle;
        }
    }

    return (low + high) / 2.0f;
}