#ifndef MOTOR
#define MOTOR

#include "main.h"      /* brings in the HAL */
#include <stdio.h>

typedef struct {
    int16_t PWMvalue_motor_debug;
    float PWMValue_motor;
    uint32_t PWMChannel_motor;
    uint16_t PWM_timeout;
} Motor;

void Set_Motor_Speed(TIM_HandleTypeDef* htim, Motor* motor, const char* text);

#endif