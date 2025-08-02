#include "PID.h"

double error,integral,derivative = 0;
void PID_Init(PIDController *pid, double kp, double ki, double kd) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->setpoint = 0;
    pid->integral = 0.0;
    pid->last_error = 0.0;
    pid->last_input = 0.0;
}

double PID_Update(PIDController *pid, double target, double input) {
    pid->setpoint = target;
    double error = pid->setpoint - input;



    double derivative = input - pid->last_input;
    pid->integral += error;

    // 积分限幅（防止windup）
    if (pid->integral > 10.0) pid->integral = 10.0;
    else if (pid->integral < -10.0) pid->integral = -10.0;
    pid->integral = 0;
    double output = pid->kp * error + pid->ki * pid->integral - pid->kd * derivative;
    pid->last_error = error;
    pid->last_input = input;

    return output;
}