#ifndef CLI_H
#define CLI_H

#include <stdint.h>
#include <stdbool.h>
#include "modes.h"
#include "rgb_led.h"

typedef struct
{
    void (*sendString)(const char *text);
    bool (*readByte)(uint8_t *data);
    bool (*takeRxOverflow)(void);

    void (*setMode)(Mode mode);
    Mode (*getMode)(void);

    void (*setRGB)(uint8_t r, uint8_t g, uint8_t b);
    RGB_Color (*getRGB)(void);

    uint8_t (*getLight)(void);
    float (*getTemperature)(void);

} CLI_Driver;

void CLI_Init(const CLI_Driver *driver);
void CLI_Process(uint32_t now);

#endif
