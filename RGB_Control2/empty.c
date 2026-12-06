#include "ti_msp_dl_config.h"

#include "hal/pwm.h"
#include "hal/uart.h"
#include "hal/adc.h"
#include "hal/timebase.h"

#include "app/rgb_led.h"
#include "app/modes.h"
#include "app/cli.h"
#include "app/light_sensor.h"
#include "app/tmp6131dect.h"

#define MODE_UPDATE_INTERVAL_MS 100U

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

static uint16_t GetTemperatureADC(void)
{
    return ADC_GetResult(ADC_TEMPERATURE);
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

static const TMP6131DECT_Driver temperatureDriver =
{
    .getADCValue = GetTemperatureADC
};

static const CLI_Driver cliDriver =
{
    .sendString = UART_SendString,
    .readByte = UART_ReadByte,
    .takeRxOverflow = UART_TakeRxOverflow,

    .setMode = Modes_SetMode,
    .getMode = Modes_GetMode,

    .setRGB = RGB_LED_SetColor,
    .getRGB = RGB_LED_GetColor,

    .getLight = LightSensor_GetPercent,
    .getTemperature = TMP6131DECT_GetTemperature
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
    TMP6131DECT_Init(&temperatureDriver);

    Modes_Init();
    CLI_Init(&cliDriver);

    UART_SendString(
        "System ready. Type help\r\n");

    uint32_t lastModeUpdate = Timebase_GetMillis();

    while (1)
    {
        uint32_t now = Timebase_GetMillis();

        ADC_Process(now);
        CLI_Process(now);
        if (now - lastModeUpdate >= MODE_UPDATE_INTERVAL_MS)
        {
            lastModeUpdate = now;
            Modes_Process();
        }
    }
}
