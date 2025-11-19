/*
 * command_parser.c
 *
 *  Created on: Nov 4, 2025
 *      Author: NCPC
 */

#include "command_parser.h"

uint8_t command_flag = 0;
uint8_t command_data = 0;

void command_parser_fsm(void)
{
    static uint8_t state = 0;

    switch (state)
    {
        case 0:
            if (temp == '!') state = 1;
            break;

        case 1:
            if (temp == 'R') state = 2;
            else if (temp == 'O') state = 5;
            else state = 0;
            break;

        case 2:
            if (temp == 'S') state = 3;
            else state = 0;
            break;

        case 3:
            if (temp == 'T') state = 4;
            else state = 0;
            break;

        case 4:
            if (temp == '#')
            {
                command_flag = 1;
                command_data = 1;  // !RST#
            }
            state = 0;
            break;

        case 5:
            if (temp == 'K') state = 6;
            else state = 0;
            break;

        case 6:
            if (temp == '#')
            {
                command_flag = 1;
                command_data = 2;  // !OK#
            }
            state = 0;
            break;

        default:
            state = 0;
            break;
    }
}




