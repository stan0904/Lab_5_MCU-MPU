/*
 * command_parser.h
 *
 *  Created on: Nov 5, 2025
 *      Author: NCPC
 */

#ifndef INC_COMMAND_PARSER_H_
#define INC_COMMAND_PARSER_H_

#include "main.h"

//#define MAX_BUFFER_SIZE 30

extern uint8_t temp;
//extern uint8_t buffer[];
//extern uint8_t index_buffer;
//extern uint8_t buffer_flag;
extern uint8_t command_flag;
extern uint8_t command_data;

void command_parser_fsm(void);


#endif /* INC_COMMAND_PARSER_H_ */
