#include "ti_msp_dl_config.h"

#include "hal/pwm.h"
#include "hal/uart.h"
#include "hal/adc.h"

#include "app/rgb_led.h"
#include "app/modes.h"
#include "app/cli.h"
#include "app/light_sensor.h"
#include "hal/timebase.h"

static void SetRed(uint8_t value)
{
    PWM_SetDutyCycle(PWM_RED, value);
}

static void SetGreen(uint8_t value)
{
    PWM_SetDutyCycle(PWM_GREEN, value);
}

static void SetBlue(uint8_t value)
{
    PWM_SetDutyCycle(PWM_BLUE, value);
}

static uint16_t GetLightADC(void)
{
    return ADC_GetResult(ADC_LIGHT);
}

static const RGB_LED_Driver rgbDriver =
{
    .setRed = SetRed,
    .setGreen = SetGreen,
    .setBlue = SetBlue
};

static const LightSensor_Driver lightDriver =
{
    .getADCValue = GetLightADC
};

static const CLI_Driver cliDriver =
{
    .sendString = UART_SendString,
    .readByte = UART_ReadByte,

    .setMode = Modes_SetMode,
    .getMode = Modes_GetMode,

    .setRGB = RGB_LED_SetColor,
    .getRGB = RGB_LED_GetColor,

    .getLight = LightSensor_GetPercent
};

int main(void)
{
    SYSCFG_DL_init();
    Timebase_Init();

    PWM_Init();
    UART_Init();
    ADC_Init();

    RGB_LED_Init(&rgbDriver);
    LightSensor_Init(&lightDriver);
    Modes_Init();
    CLI_Init(&cliDriver);

    UART_SendString(
        "System ready. Type help\r\n");

    while (1)
    {
       uint32_t now = Timebase_GetMillis();

        ADC_Process(now);
        CLI_Process(now);
        Modes_Process();
    }
}