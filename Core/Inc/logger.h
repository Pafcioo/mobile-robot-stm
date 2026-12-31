#pragma once

#include "stdio.h"
#include "string.h"
#include "stdint.h"
#include "stdlib.h"
#include "stdbool.h"
#include "main.h"
#include <stdint.h>

#define LOGGER_SIZE 1000 // Changeable

typedef struct Logger {
    UART_HandleTypeDef *huart;
    volatile bool is_ready;
    volatile bool enabled;   /* false: logger_send_value sends nothing */
    char tx_buf[32];
} Logger;

void logger_init(Logger *self, UART_HandleTypeDef *huart);
bool logger_send_value(Logger *self, uint32_t value);
void logger_set_enabled(Logger *self, bool enabled);

/**
 * @brief  Reads "LOG=1" or "LOG=0".
 * @retval false if the text is anything else, *enabled is then left unchanged
 */
bool Parse_Log(const char *text, bool *enabled);