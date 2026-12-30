#include "motor.h"
#include <string.h>

void Set_Motor_PWM(TIM_HandleTypeDef* htim, Motor* motor, float PWM_value)
{
    if (PWM_value > 100.0f) PWM_value = 100.0f;
    if (PWM_value < -100.0f) PWM_value = -100.0f;
    float magnitude;
    GPIO_TypeDef* in1_port;
    GPIO_TypeDef* in2_port;
    uint16_t in1_pin;
    uint16_t in2_pin;
    uint32_t period;
    uint32_t compare;

    switch (motor->PWMChannel_motor)
    {
        case TIM_CHANNEL_1:
            in1_port = MOTOR_IN1_GPIO_Port;
            in1_pin = MOTOR_IN1_Pin;
            in2_port = MOTOR_IN2_GPIO_Port;
            in2_pin = MOTOR_IN2_Pin;
            break;
        case TIM_CHANNEL_2:
            in1_port = MOTOR_IN3_GPIO_Port;
            in1_pin = MOTOR_IN3_Pin;
            in2_port = MOTOR_IN4_GPIO_Port;
            in2_pin = MOTOR_IN4_Pin;
            break;
        default:
            return;
    }

    motor->PWMValue_motor = PWM_value;
    HAL_GPIO_WritePin(in1_port, in1_pin, PWM_value < 0.0f ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(in2_port, in2_pin, PWM_value > 0.0f ? GPIO_PIN_SET : GPIO_PIN_RESET);

    /* Map command 0-100 to pwm_min-100, so both motors start at the same command.
       Command 0 must stay 0 (motor stopped). */
    magnitude = PWM_value < 0.0f ? -PWM_value : PWM_value;
    if (magnitude > 0.0f)
    {
        magnitude = motor->pwm_min + magnitude * (100.0f - motor->pwm_min) / 100.0f;
    }

    period = __HAL_TIM_GET_AUTORELOAD(htim);
    compare = (uint32_t)(magnitude * ((float)(period + 1U) / 100.0f));
    __HAL_TIM_SET_COMPARE(htim, motor->PWMChannel_motor, compare);
    motor->PWMvalue_motor_debug = (int16_t)__HAL_TIM_GET_COMPARE(htim, motor->PWMChannel_motor);
}

bool Parse_PWM(const char* text, MotorCommand* cmd)
{
    float a, b;
    char extra;

    if (sscanf(text, "PWM=%f,%f %c", &a, &b, &extra) == 2)
    {
        
    }
    else if (sscanf(text, "PWM=%f %c", &a, &extra) == 1)
    {
        b = a;
    }
    else
    {
        return false;
    }

    if (!(a >= -100.0f && a <= 100.0f)) return false;
    if (!(b >= -100.0f && b <= 100.0f)) return false;

    cmd->left = a;
    cmd->right = b;
    return true;
}

bool Parse_Mode(const char* text, DriveMode* mode)
{
    if (text == NULL || mode == NULL) return false;

    if (strcmp(text, "MODE=MANUAL") == 0)
    {
        *mode = MODE_MANUAL;
        return true;
    }
    if (strcmp(text, "MODE=AUTO") == 0)
    {
        *mode = MODE_AUTO;
        return true;
    }
    return false;
}
