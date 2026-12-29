#include "motor.h"

void Set_Motor_Speed(TIM_HandleTypeDef* htim, Motor* motor, const char* text)
{
    float pwm_value;
    char trailing_char;
    GPIO_TypeDef* in1_port;
    GPIO_TypeDef* in2_port;
    uint16_t in1_pin;
    uint16_t in2_pin;
    uint32_t period;
    uint32_t compare;

    if (htim == NULL || motor == NULL || text == NULL ||
        sscanf(text, "PWM=%f %c", &pwm_value, &trailing_char) != 1 ||
        pwm_value < -100.0f || pwm_value > 100.0f)
    {
        return;
    }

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

    motor->PWMValue_motor = pwm_value;
    HAL_GPIO_WritePin(in1_port, in1_pin, pwm_value < 0.0f ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(in2_port, in2_pin, pwm_value > 0.0f ? GPIO_PIN_SET : GPIO_PIN_RESET);

    period = __HAL_TIM_GET_AUTORELOAD(htim);
    compare = (uint32_t)((pwm_value < 0.0f ? -pwm_value : pwm_value) *
                         ((float)(period + 1U) / 100.0f));
    __HAL_TIM_SET_COMPARE(htim, motor->PWMChannel_motor, compare);
    motor->PWMvalue_motor_debug = (int16_t)__HAL_TIM_GET_COMPARE(htim, motor->PWMChannel_motor);
}