#include "cli.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define CLI_BUFFER_SIZE 64U
#define RGB_MAX 255L
#define RGB_MIN 0L

static const CLI_Driver *cli;

static char command[CLI_BUFFER_SIZE];
static uint16_t position = 0;
static bool overflow = false;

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

    number = strtol(text, &end, 10);

    if (end == text || *end != '\0' ||
        number < RGB_MIN || number > RGB_MAX)
    {
        return false;
    }

    *value = (uint8_t)number;

    return true;
}

static void CLI_Execute(char *text)
{
    char response[CLI_BUFFER_SIZE];

    if (strcmp(text, "help") == 0)
    {
        CLI_Help();
    }
    else if (strcmp(text, "mode 1") == 0)
    {
        cli->setMode(MODE_LIGHT);
        cli->sendString("OK: Light mode\r\n");
    }
    else if (strcmp(text, "mode 2") == 0)
    {
        cli->setMode(MODE_TEMPERATURE);
        cli->sendString("OK: Temperature mode\r\n");
    }
    else if (strcmp(text, "mode 3") == 0)
    {
        cli->setMode(MODE_MANUAL);
        cli->sendString("OK: Manual mode\r\n");
    }
    else if (strcmp(text, "get mode") == 0)
    {
        snprintf(response, sizeof(response),
                 "Mode: %d\r\n",
                 (int)cli->getMode());

        cli->sendString(response);
    }
    else if (strcmp(text, "get rgb") == 0)
    {
        RGB_Color color = cli->getRGB();

        snprintf(response, sizeof(response),
                 "R: %u, G: %u, B: %u\r\n",
                 (unsigned)color.red,
                 (unsigned)color.green,
                 (unsigned)color.blue);

        cli->sendString(response);
    }
    else if (strncmp(text, "rgb ", 4) == 0)
    {
        uint8_t r, g, b;

        if (cli->getMode() != MODE_MANUAL)
        {
            cli->sendString(
                "ERROR: Enable mode 3 first\r\n");
            return;
        }

        char *red = strtok(text + 4, " ");
        char *green = strtok(NULL, " ");
        char *blue = strtok(NULL, " ");
        char *extra = strtok(NULL, " ");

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
    }
    else
    {
        cli->sendString(
            "ERROR: Unknown command. Type help\r\n");
    }
}

void CLI_Init(const CLI_Driver *driver)
{
    cli = driver;
    position = 0;
    overflow = false;
}

void CLI_Process(void)
{
    uint8_t data;

    while (cli->readByte(&data))
    {
        char echo[2] = {(char)data, '\0'};
        cli->sendString(echo);
        if (data == '\r' || data == '\n')
        {
            if (overflow)
            {
                cli->sendString(
                    "ERROR: Command too long\r\n");
            }
            else if (position > 0)
            {
                command[position] = '\0';
                CLI_Execute(command);
            }

            position = 0;
            overflow = false;
        }
        else if (!overflow)
        {
            if (position < CLI_BUFFER_SIZE - 1U)
            {
                command[position++] = (char)data;
            }
            else
            {
                overflow = true;
            }
        }
    }
}