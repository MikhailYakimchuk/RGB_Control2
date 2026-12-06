#ifndef TMP6131DECT_H
#define TMP6131DECT_H

#include <stdint.h>

typedef struct
{
    uint16_t (*getADCValue)(void);

} TMP6131DECT_Driver;

void TMP6131DECT_Init(
    const TMP6131DECT_Driver *driver);

uint16_t TMP6131DECT_GetRaw(void);

float TMP6131DECT_GetResistance(void);

float TMP6131DECT_GetTemperature(void);

#endif