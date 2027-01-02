#include "main.h"      /* brings in the HAL */
#include <stdio.h>
#include <stdbool.h>

typedef float float32_t;

typedef struct {
    float32_t Kp;
    float32_t Ki;
    float32_t Kd;
    float32_t N;
    float32_t dt;
}pid_parameters;

typedef struct{
    pid_parameters param;
    float32_t previous_error, previous_derivative;
    bool first_meas;
}pid_controller;

float32_t calculate_discrete_pid(pid_controller* pid, float32_t setpoint, float32_t measured);

void pid_reset(pid_controller* pid);