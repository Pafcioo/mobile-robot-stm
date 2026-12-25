#include "uart_msg.h"
#include <string.h>

HAL_StatusTypeDef UartMsg_Init(UartMsg *ctx, UART_HandleTypeDef *huart)
{
    memset(ctx, 0, sizeof(*ctx));
    ctx->huart = huart;
    return HAL_UART_Receive_IT(huart, &ctx->rx_byte, 1);
}

HAL_StatusTypeDef UartMsg_Send(UartMsg *ctx, const char *text)
{
    size_t len = strlen(text);
    if (len == 0 || len > UART_MSG_MAX_LEN) return HAL_ERROR;

    HAL_StatusTypeDef st = HAL_UART_Transmit(ctx->huart, (uint8_t *)text, (uint16_t)len, 100);
    if (st != HAL_OK) return st;
    return HAL_UART_Transmit(ctx->huart, (uint8_t *)"\n", 1, 100);
}

bool UartMsg_Read(UartMsg *ctx, char *out, size_t out_size)
{
    if (!ctx->ready || out_size == 0) return false;
    strncpy(out, ctx->msg, out_size - 1);
    out[out_size - 1] = '\0';
    ctx->ready = false;
    return true;
}

void UartMsg_RxCpltCallback(UartMsg *ctx, UART_HandleTypeDef *huart)
{
    if (huart != ctx->huart) return;
    char c = (char)ctx->rx_byte;

    if (c == '\n') 
    {
        /* a new message is dropped if the previous one was not read yet */
        if (!ctx->ready && !ctx->overflow && ctx->rx_len > 0) {
            memcpy(ctx->msg, ctx->rx_buffer, ctx->rx_len);
            ctx->msg[ctx->rx_len] = '\0';
            ctx->ready = true;
        }
        ctx->rx_len = 0;
        ctx->overflow = false;
    } 
    else if (c != '\r') 
    {
        if (ctx->rx_len < UART_MSG_MAX_LEN)
        {
            ctx->rx_buffer[ctx->rx_len++] = c;
        } 
        else ctx->overflow = true;
    }
    HAL_UART_Receive_IT(ctx->huart, &ctx->rx_byte, 1);
}

void UartMsg_ErrorCallback(UartMsg *ctx, UART_HandleTypeDef *huart)
{
    if (huart == ctx->huart)
        HAL_UART_Receive_IT(ctx->huart, &ctx->rx_byte, 1);
}
