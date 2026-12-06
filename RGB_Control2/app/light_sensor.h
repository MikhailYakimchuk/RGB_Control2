#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include <stdint.h>

typedef struct
{
    uint16_t (*getADCValue)(void);
} LightSensor_Driver;

void LightSensor_Init(const LightSensor_Driver *driver);

uint16_t LightSensor_GetRaw(void);
uint8_t LightSensor_GetPercent(void);

#endif