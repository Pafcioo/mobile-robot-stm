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
    float pwm_min;
} Motor;

typedef enum {
    MODE_MANUAL = 0,
    MODE_AUTO
} DriveMode;

typedef struct {
    float left;
    float right;
    DriveMode mode;
} MotorCommand;

void set_motor_pwm(TIM_HandleTypeDef* htim, Motor* motor, float PWM_value);
bool parse_pwm(const char* text, MotorCommand* cmd);
bool parse_mode(const char* text, DriveMode* mode);

#endif