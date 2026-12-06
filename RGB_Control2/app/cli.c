#include "cli.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define CLI_BUFFER_SIZE 64U

#define RGB_MAX 255L
#define RGB_MIN 0L
#define NUMBER_BASE 10

#define MONITOR_INTERVAL_MS 500U
#define TEMP_SCALE 100

#define CHAR_BACKSPACE 0x08U
#define CHAR_DELETE 0x7FU

typedef enum
{
    MONITOR_NONE,
    MONITOR_LIGHT,
    MONITOR_TEMPERATURE

} MonitorType;

static const CLI_Driver *cli;

static char command[CLI_BUFFER_SIZE];
static uint16_t position = 0;

static bool overflow = false;
static bool previousCR = false;
static bool discardInput = false;

static MonitorType monitor = MONITOR_NONE;

static uint32_t lastUpdate = 0;

static void CLI_Help(void)
{
    cli->sendString(
        "Available commands:\r\n"
        "help          - Show commands\r\n"
        "mode 1        - Light mode\r\n"
        "mode 2        - Temperature mode\r\n"
        "mode 3        - Manual mode\r\n"
        "get mode      - Current mode\r\n"
        "get rgb       - Current RGB color\r\n"
        "rgb R G B     - Set RGB color\r\n"
        "get light     - Live light level\r\n"
        "get temp      - Live temperature\r\n"
    );
}

static bool ParseColor(const char *text, uint8_t *value)
{
    char *end;
    long number;

    if (text == NULL)
    {
        return false;
    }

    number = strtol(text, &end, NUMBER_BASE);

    if (end == text || *end != '\0' ||
        number < RGB_MIN || number > RGB_MAX)
    {
        return false;
    }

    *value = (uint8_t)number;

    return true;
}

static void CLI_PrintLight(void)
{
    char response[CLI_BUFFER_SIZE];

    snprintf(response, sizeof(response),
             "\rLight: %3u%%",
             (unsigned)cli->getLight());

    cli->sendString(response);
}

static void CLI_PrintTemperature(void)
{
    char response[CLI_BUFFER_SIZE];

    float temperature = cli->getTemperature();

    if (!isfinite(temperature))
    {
        cli->sendString(
            "\rTemperature: Sensor error    ");

        return;
    }

    long scaled = (long)(
        temperature * TEMP_SCALE +
        (temperature >= 0.0f ? 0.5f : -0.5f));

    long absolute = labs(scaled);

    snprintf(response, sizeof(response),
             "\rTemperature: %s%ld.%02ld C    ",
             scaled < 0 ? "-" : "",
             absolute / TEMP_SCALE,
             absolute % TEMP_SCALE);

    cli->sendString(response);
}

static void CLI_PrintMonitor(void)
{
    switch (monitor)
    {
        case MONITOR_LIGHT:
            CLI_PrintLight();
            break;

        case MONITOR_TEMPERATURE:
            CLI_PrintTemperature();
            break;

        default:
            break;
    }
}

static void CLI_StartMonitor(
    MonitorType type, uint32_t now)
{
    monitor = type;
    lastUpdate = now;

    cli->sendString("Press Enter to stop\r\n");

    CLI_PrintMonitor();
}

static void CLI_Execute(char *text, uint32_t now)
{
    char response[CLI_BUFFER_SIZE];

    char *action = strtok(text, " \t");
    char *argument = strtok(NULL, " \t");

    if (action == NULL)
    {
        return;
    }

    if (strcmp(action, "help") == 0 &&
        argument == NULL)
    {
        CLI_Help();
        return;
    }

    if (strcmp(action, "mode") == 0 &&
        argument != NULL &&
        strtok(NULL, " \t") == NULL)
    {
        if (strcmp(argument, "1") == 0)
        {
            cli->setMode(MODE_LIGHT);
            cli->sendString("OK: Light mode\r\n");
            return;
        }

        if (strcmp(argument, "2") == 0)
        {
            cli->setMode(MODE_TEMPERATURE);
            cli->sendString("OK: Temperature mode\r\n");
            return;
        }

        if (strcmp(argument, "3") == 0)
        {
            cli->setMode(MODE_MANUAL);
            cli->sendString("OK: Manual mode\r\n");
            return;
        }
    }

    if (strcmp(action, "get") == 0 &&
        argument != NULL &&
        strtok(NULL, " \t") == NULL)
    {
        if (strcmp(argument, "mode") == 0)
        {
            snprintf(response, sizeof(response),
                     "Mode: %d\r\n",
                     (int)cli->getMode());

            cli->sendString(response);
            return;
        }

        if (strcmp(argument, "rgb") == 0)
        {
            RGB_Color color = cli->getRGB();

            snprintf(response, sizeof(response),
                     "R: %u, G: %u, B: %u\r\n",
                     (unsigned)color.red,
                     (unsigned)color.green,
                     (unsigned)color.blue);

            cli->sendString(response);
            return;
        }

        if (strcmp(argument, "light") == 0)
        {
            CLI_StartMonitor(MONITOR_LIGHT, now);
            return;
        }

        if (strcmp(argument, "temp") == 0)
        {
            CLI_StartMonitor(MONITOR_TEMPERATURE, now);
            return;
        }
    }

    if (strcmp(action, "rgb") == 0)
    {
        uint8_t r, g, b;

        if (cli->getMode() != MODE_MANUAL)
        {
            cli->sendString(
                "ERROR: Enable mode 3 first\r\n");

            return;
        }

        char *red = argument;
        char *green = strtok(NULL, " \t");
        char *blue = strtok(NULL, " \t");
        char *extra = strtok(NULL, " \t");

        if (!ParseColor(red, &r) ||
            !ParseColor(green, &g) ||
            !ParseColor(blue, &b) ||
            extra != NULL)
        {
            cli->sendString(
                "ERROR: Use rgb R G B (0-255)\r\n");

            return;
        }

        cli->setRGB(r, g, b);
        cli->sendString("OK: RGB updated\r\n");

        return;
    }

    cli->sendString(
        "ERROR: Unknown command. Type help\r\n");
}

void CLI_Init(const CLI_Driver *driver)
{
    cli = driver;

    position = 0;
    overflow = false;
    previousCR = false;
    discardInput = false;
    monitor = MONITOR_NONE;
    lastUpdate = 0;
}

void CLI_Process(uint32_t now)
{
    uint8_t data;

    while (1)
    {
        if (cli->takeRxOverflow())
        {
            position = 0;
            overflow = false;
            previousCR = false;
            discardInput = true;
            monitor = MONITOR_NONE;

            cli->sendString(
                "\r\nERROR: UART RX overflow. Press Enter to resync\r\n");
        }

        if (!cli->readByte(&data))
        {
            break;
        }

        if (data == '\n' && previousCR)
        {
            previousCR = false;
            continue;
        }

        previousCR = (data == '\r');

        if (discardInput)
        {
            if (data == '\r' || data == '\n')
            {
                discardInput = false;
                cli->sendString("\r\nOK: Ready\r\n");
            }

            continue;
        }

        if (monitor != MONITOR_NONE)
        {
            if (data == '\r' || data == '\n')
            {
                monitor = MONITOR_NONE;

                cli->sendString(
                    "\r\nOK: Monitoring stopped\r\n");
            }

            continue;
        }

        if (data == '\r' || data == '\n')
        {
            cli->sendString("\r\n");

            if (overflow)
            {
                cli->sendString(
                    "ERROR: Command too long\r\n");
            }
            else if (position > 0)
            {
                command[position] = '\0';

                CLI_Execute(command, now);
            }

            position = 0;
            overflow = false;

            continue;
        }

        if (data == CHAR_BACKSPACE ||
            data == CHAR_DELETE)
        {
            if (!overflow && position > 0)
            {
                position--;

                cli->sendString("\b \b");
            }

            continue;
        }

        if (!isprint((unsigned char)data) &&
            data != '\t')
        {
            continue;
        }

        if (!overflow)
        {
            if (position < CLI_BUFFER_SIZE - 1U)
            {
                command[position++] = (char)data;

                char echo[] = {(char)data, '\0'};

                cli->sendString(echo);
            }
            else
            {
                overflow = true;
            }
        }
    }

    if (monitor != MONITOR_NONE &&
        now - lastUpdate >= MONITOR_INTERVAL_MS)
    {
        lastUpdate = now;

        CLI_PrintMonitor();
    }
}
