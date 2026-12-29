/* Line-based ('\n') UART messaging for STM32 HAL */
#ifndef UART_MSG_H
#define UART_MSG_H

#include "main.h"      /* brings in the HAL */
#include <stdbool.h>
#include <stddef.h>

#define UART_MSG_MAX_LEN 200   /* must not exceed MAX_LEN on the sender ESP */
#define UART_MSG_QUEUE_LEN 4

typedef struct {
    UART_HandleTypeDef *huart;
    uint8_t  rx_byte;
    char     rx_buffer[UART_MSG_MAX_LEN];
    char     msg[UART_MSG_MAX_LEN + 1];
    char     tx_buffer[UART_MSG_MAX_LEN + 1];
    char     msg_queue[UART_MSG_QUEUE_LEN][UART_MSG_MAX_LEN + 1];
    uint8_t  queue_head;
    uint8_t  queue_tail;
    volatile uint8_t queue_count;
    uint16_t rx_len;
    bool     overflow;
    volatile bool ready;
    volatile bool tx_busy;
} UartMsg;

/* Start interrupt-driven reception */
HAL_StatusTypeDef UartMsg_Init(UartMsg *ctx, UART_HandleTypeDef *huart);

/* Queue text for interrupt-driven transmission, '\n' is appended automatically */
HAL_StatusTypeDef UartMsg_Send(UartMsg *ctx, const char *text);

/* Copy the received message to out; returns false if there is none */
bool UartMsg_Read(UartMsg *ctx, char *out, size_t out_size);

/* Call these from the matching HAL callbacks */
void UartMsg_RxCpltCallback(UartMsg *ctx, UART_HandleTypeDef *huart);
void UartMsg_TxCpltCallback(UartMsg *ctx, UART_HandleTypeDef *huart);
void UartMsg_ErrorCallback(UartMsg *ctx, UART_HandleTypeDef *huart);

#endif
