
// #include "ti_msp_dl_config.h"
// #include "hal/pwm.h"
// #include "app/rgb_led.h"

// #define CPU_CYCLES_PER_MS 32000U
// #define TEST_DELAY_MS 1000U
// #define COLOR_MAX 255U

// void delay(uint32_t ms)
// {
//     DL_Common_delayCycles(CPU_CYCLES_PER_MS * ms);
// }

// static void SetRed(uint8_t dutyCycle)
// {
//     PWM_SetDutyCycle(PWM_RED, dutyCycle);
// }

// static void SetGreen(uint8_t dutyCycle)
// {
//     PWM_SetDutyCycle(PWM_GREEN, dutyCycle);
// }

// static void SetBlue(uint8_t dutyCycle)
// {
//     PWM_SetDutyCycle(PWM_BLUE, dutyCycle);
// }

// int main(void)
// {
//     SYSCFG_DL_init();

//     PWM_Init();

//     RGB_LED_t rgb = {
//         .setRed = SetRed,
//         .setGreen = SetGreen,
//         .setBlue = SetBlue
//     };

//     RGB_LED_Init(&rgb);
// while (1)
// {
//     RGB_LED_SetColor(&rgb, COLOR_MAX, 0, COLOR_MAX);
//     delay(TEST_DELAY_MS);

//     PWM_DisableChannel(PWM_RED);
//     delay(TEST_DELAY_MS);

//     PWM_EnableChannel(PWM_RED);
//     delay(TEST_DELAY_MS);
// }
//     // while (1)
//     // {
//     //     RGB_LED_SetColor(&rgb, COLOR_MAX, 0, 0);
//     //     delay(TEST_DELAY_MS);

//     //     RGB_LED_SetColor(&rgb, 0, COLOR_MAX, 0);
//     //     delay(TEST_DELAY_MS);

//     //     RGB_LED_SetColor(&rgb, 0, 0, COLOR_MAX);
//     //     delay(TEST_DELAY_MS);

//     //     RGB_LED_SetColor(&rgb, 0, 0, 0);
//     //     delay(TEST_DELAY_MS);
//     // }
// }