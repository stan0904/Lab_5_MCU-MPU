/*
 * uart_communication.c
 *
 *  Created on: Nov 4, 2025
 *      Author: NCPC
 */

#include "uart_communication.h"
#include "command_parser.h"
#include <stdio.h>
#include <string.h>

extern ADC_HandleTypeDef hadc1;
extern UART_HandleTypeDef huart2;

/*
 * ``ADC_value`` stores the most recent ADC conversion returned to the host.
 * ``str`` is a temporary buffer used to format the outgoing message.
 * ``last_tick`` records the time (in ms since startup) when the last packet
 * was sent.  It is initialised in ``main.c`` when the program starts.
 */
uint32_t ADC_value = 0;
char str[50];
uint32_t last_tick = 0;

/*
 * UART communication state machine.  This FSM coordinates the response
 * sequence to the commands parsed by ``command_parser_fsm``.  There are two
 * commands in this lab:
 *  - ``!RST#``: request to read the ADC value.  Upon receiving this command
 *    the STM32 reads the current ADC conversion value, transmits it back
 *    to the host in the form ``!ADC=xxxx#`` and transitions to waiting for
 *    an ACK.
 *  - ``!OK#``: acknowledgement from the host.  On receipt of this command
 *    the FSM returns to the idle state and stops re‑transmitting the ADC
 *    packet.
 *
 * While waiting for the ACK, the FSM will re‑send the same packet every
 * three seconds if no ``!OK#`` command is received.  If another ``!RST#`` is
 * received during the wait, the ADC is sampled again and a new packet
 * transmitted.
 */
void uart_communication_fsm(void)
{
    /* Define the FSM states */
    typedef enum {
        UART_IDLE = 0,
        UART_WAITING_ACK
    } UartState;
    static UartState state = UART_IDLE;

    /* Handle a new command if present */
    if (command_flag == 1)
    {
        if (command_data == 1)
        {
            /* ``!RST#`` command: read the ADC and transmit the value */
            ADC_value = HAL_ADC_GetValue(&hadc1);
            sprintf(str, "!ADC=%lu#\r\n", (unsigned long)ADC_value);
            HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
            last_tick = HAL_GetTick();
            state = UART_WAITING_ACK;
        }
        else if (command_data == 2)
        {
            /* ``!OK#`` command: acknowledge packet reception */
            if (state == UART_WAITING_ACK)
            {
                /* Transition back to idle.  The next packet will be sent
                 * only after another ``!RST#`` command.  ``last_tick`` is
                 * reset so that the timeout logic does not trigger. */
                state = UART_IDLE;
                last_tick = HAL_GetTick();
            }
            /* If ``!OK#`` is received when idle, ignore it. */
        }
        /* Clear the command flag after handling */
        command_flag = 0;
    }

    /* Timeout logic: while waiting for an ACK, resend every 3 seconds */
    if (state == UART_WAITING_ACK)
    {
        uint32_t current_tick = HAL_GetTick();
        if (current_tick - last_tick > 3000)
        {
            sprintf(str, "!ADC=%lu#\r\n", (unsigned long)ADC_value);
            HAL_UART_Transmit(&huart2, (uint8_t *)str, strlen(str), 1000);
            last_tick = current_tick;
        }
    }
}
