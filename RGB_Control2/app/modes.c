#include "modes.h"

static Mode currentMode;

static void ProcessLightMode(void)
{
    // TODO: Light sensor
}

static void ProcessTemperatureMode(void)
{
    // TODO: Temperature sensor
}

static void ProcessManualMode(void)
{
    // RGB is controlled through CLI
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