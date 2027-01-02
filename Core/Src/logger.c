#include "logger.h"
#include <stdint.h>

void logger_init(Logger *self, UART_HandleTypeDef *huart) {
    if (self == NULL) {
        return;
    }
    self->huart = huart;
    self->is_ready = false;
    self->enabled = false;
}

void logger_set_enabled(Logger *self, bool enabled) {
    if (self == NULL) {
        return;
    }
    self->enabled = enabled;
}

bool parse_log(const char *text, bool *enabled) {
    if (text == NULL || enabled == NULL) {
        return false;
    }

    if (strcmp(text, "LOG=1") == 0) {
        *enabled = true;
        return true;
    }
    if (strcmp(text, "LOG=0") == 0) {
        *enabled = false;
        return true;
    }
    return false;
}

bool logger_send_value(Logger *self, uint32_t value) {
    if (self == NULL || self->huart == NULL) {
        return false;
    }

    if (!self->enabled) {
        return false;
    }

    if (self->huart->gState != HAL_UART_STATE_READY) {
        return false;
    }

    int len = snprintf(self->tx_buf, sizeof(self->tx_buf), "%lu,%lu\r\n",
                       (unsigned long)HAL_GetTick(),
                       (unsigned long)value);

    if (len < 0 || (size_t)len >= sizeof(self->tx_buf)) {
        return false;
    }

    return HAL_UART_Transmit_IT(self->huart, (uint8_t *)self->tx_buf, (uint16_t)len) == HAL_OK;
}