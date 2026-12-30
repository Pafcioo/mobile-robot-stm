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

/** @brief Who decides about the motors. */
typedef enum {
    MODE_MANUAL = 0,   /* motors follow the PWM command directly */
    MODE_AUTO          /* P controller keeps the distance, PWM command is its limit */
} DriveMode;

/** @brief Complete drive command: mode and PWM [%] of each motor. */
typedef struct {
    float left;
    float right;
    DriveMode mode;
} MotorCommand;

void Set_Motor_PWM(TIM_HandleTypeDef* htim, Motor* motor, float PWM_value);

/** @brief Reads "PWM=x" or "PWM=left,right" (-100..100). Does not change cmd->mode. */
bool Parse_PWM(const char* text, MotorCommand* cmd);

/**
 * @brief  Reads "MODE=MANUAL" or "MODE=AUTO".
 * @retval false if the text is anything else, *mode is then left unchanged
 */
bool Parse_Mode(const char* text, DriveMode* mode);

#endif