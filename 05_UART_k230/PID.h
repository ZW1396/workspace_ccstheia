#ifndef	__PID_H__
#define __PID_H__
#include "ti_msp_dl_config.h"
typedef struct {
    double kp; // 比例增益
    double ki; // 积分增益
    double kd; // 微分增益
    double setpoint; // 设定点
    double integral; // 积分项
    double last_error; // 上一次的误差
    double last_input; // 上一次的输入
} PIDController;
double PID_Update(PIDController *pid, double target , double input);
void PID_Init(PIDController *pid, double kp, double ki, double kd);

#endif