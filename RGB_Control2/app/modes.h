#ifndef MODES_H
#define MODES_H

typedef enum
{
    MODE_LIGHT = 1,
    MODE_TEMPERATURE = 2,
    MODE_MANUAL = 3
} Mode;

void Modes_Init(void);
void Modes_SetMode(Mode mode);
Mode Modes_GetMode(void);
void Modes_Process(void);

#endif