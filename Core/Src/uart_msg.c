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
    if (ctx->tx_busy) return HAL_BUSY;

    memcpy(ctx->tx_buffer, text, len);
    ctx->tx_buffer[len] = '\n';
    ctx->tx_busy = true;

    HAL_StatusTypeDef st = HAL_UART_Transmit_IT(
        ctx->huart,
        (uint8_t *)ctx->tx_buffer,
        (uint16_t)(len + 1)
    );
    if (st != HAL_OK) ctx->tx_busy = false;
    return st;
}

bool UartMsg_Read(UartMsg *ctx, char *out, size_t out_size)
{
    if (ctx->queue_count == 0 || out_size == 0) return false;

    strncpy(out, ctx->msg_queue[ctx->queue_head], out_size - 1);
    out[out_size - 1] = '\0';
    ctx->queue_head = (ctx->queue_head + 1) % UART_MSG_QUEUE_LEN;
    ctx->queue_count--;
    ctx->ready = ctx->queue_count != 0;
    return true;
}

void UartMsg_RxCpltCallback(UartMsg *ctx, UART_HandleTypeDef *huart)
{
    if (huart != ctx->huart) return;
    char c = (char)ctx->rx_byte;

    if (c == '\n') 
    {
        if (!ctx->overflow && ctx->rx_len > 0 && ctx->queue_count < UART_MSG_QUEUE_LEN) {
            memcpy(ctx->msg_queue[ctx->queue_tail], ctx->rx_buffer, ctx->rx_len);
            ctx->msg_queue[ctx->queue_tail][ctx->rx_len] = '\0';
            ctx->queue_tail = (ctx->queue_tail + 1) % UART_MSG_QUEUE_LEN;
            ctx->queue_count++;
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
    if (huart != ctx->huart) return;

    ctx->tx_busy = false;
    if (ctx->huart->RxState == HAL_UART_STATE_READY)
        HAL_UART_Receive_IT(ctx->huart, &ctx->rx_byte, 1);
}

void UartMsg_TxCpltCallback(UartMsg *ctx, UART_HandleTypeDef *huart)
{
    if (huart == ctx->huart)
        ctx->tx_busy = false;
}
