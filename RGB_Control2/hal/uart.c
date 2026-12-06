#include "uart.h"
#include "ti_msp_dl_config.h"

#define UART_BUFFER_SIZE 128U

static volatile uint8_t rxBuffer[UART_BUFFER_SIZE];
static volatile uint16_t head = 0;
static volatile uint16_t tail = 0;
static volatile bool rxOverflow = false;

void UART_Init(void)
{
    head = 0;
    tail = 0;
    rxOverflow = false;

    DL_UART_Main_enableInterrupt(
        UART_0_INST,
        DL_UART_MAIN_INTERRUPT_RX);

    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
}

void UART_SendByte(uint8_t data)
{
    DL_UART_Main_transmitDataBlocking(
        UART_0_INST, data);
}

void UART_SendString(const char *text)
{
    while (*text != '\0')
    {
        UART_SendByte((uint8_t)*text);
        text++;
    }
}

bool UART_ReadByte(uint8_t *data)
{
    if (head == tail)
    {
        return false;
    }

    *data = rxBuffer[tail];
    tail = (tail + 1U) % UART_BUFFER_SIZE;

    return true;
}

bool UART_TakeRxOverflow(void)
{
    if (!rxOverflow)
    {
        return false;
    }

    NVIC_DisableIRQ(UART_0_INST_INT_IRQN);

    bool overflow = rxOverflow;

    if (overflow)
    {
        tail = head;
        rxOverflow = false;
    }

    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);

    return overflow;
}

void UART_0_INST_IRQHandler(void)
{
    switch (DL_UART_Main_getPendingInterrupt(UART_0_INST))
    {
        case DL_UART_MAIN_IIDX_RX:

            while (!DL_UART_Main_isRXFIFOEmpty(UART_0_INST))
            {
                uint8_t data =
                    DL_UART_Main_receiveData(UART_0_INST);

                uint16_t next =
                    (head + 1U) % UART_BUFFER_SIZE;

                if (rxOverflow)
                {
                    continue;
                }

                if (next != tail)
                {
                    rxBuffer[head] = data;
                    head = next;
                }
                else
                {
                    rxOverflow = true;
                }
            }
            break;

        default:
            break;
    }
}
