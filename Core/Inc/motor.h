#ifndef MOTOR
#define MOTOR

#include "main.h"      /* brings in the HAL */
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int16_t PWMvalue_motor_debug;
    float PWMValue_motor;
    uint32_t PWMChannel_motor;
    uint16_t PWM_timeout;
    float pwm_min;     /* PWM [%] at which this motor starts to turn */
} Motor;

typedef struct {
    float left;
    float right;
} MotorCommand;

void Set_Motor_PWM(TIM_HandleTypeDef* htim, Motor* motor, float PWM_value);

bool Parse_PWM(const char* text, MotorCommand* cmd);

#endif