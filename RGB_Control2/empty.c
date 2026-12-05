#include "ti_msp_dl_config.h"

#include "hal/pwm.h"
#include "hal/uart.h"

#include "app/rgb_led.h"
#include "app/modes.h"
#include "app/cli.h"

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

static const RGB_LED_Driver rgbDriver =
{
    .setRed = SetRed,
    .setGreen = SetGreen,
    .setBlue = SetBlue
};

static const CLI_Driver cliDriver =
{
    .sendString = UART_SendString,
    .readByte = UART_ReadByte,

    .setMode = Modes_SetMode,
    .getMode = Modes_GetMode,

    .setRGB = RGB_LED_SetColor,
    .getRGB = RGB_LED_GetColor
};

int main(void)
{
    SYSCFG_DL_init();

    PWM_Init();
    UART_Init();

    RGB_LED_Init(&rgbDriver);
    Modes_Init();
    CLI_Init(&cliDriver);

    UART_SendString(
        "System ready. Type help\r\n");

    while (1)
    {
        CLI_Process();
        Modes_Process();
    }
}