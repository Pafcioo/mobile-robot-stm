#include "pid_controller.h"

float32_t calculate_discrete_pid(pid_controller* pid, float32_t setpoint, float32_t measured)
{
    float32_t u = 0, P, D, error, help_d;

    error = measured - setpoint;
    if(pid->first_meas)
    {
        pid->previous_error = error;
        pid->previous_derivative = 0;
        pid->first_meas = false;
    }

    P = pid->param.Kp * error;

    help_d = pid->param.N * pid->param.dt / 2;
    D = ((1 - help_d) * pid->previous_derivative + pid->param.Kd*pid->param.N*(error - pid->previous_error)) / (1+help_d);
    pid->previous_derivative = D;
    pid->previous_error = error;

    u = P + D;

    return u;
}

void pid_reset(pid_controller* pid)
{
    pid->first_meas = true;
}