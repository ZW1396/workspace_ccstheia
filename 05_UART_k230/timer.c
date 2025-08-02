#include "uart.h"
#include "ti_msp_dl_config.h"
#include "PID.h"
#include "sover.h"
// 全局变量定义
double duty_x = 0, duty_y = 0;
PIDController FollowPID_X = {0.0001,0.0001,0.0001,160,0,0,0};
PIDController FollowPID_Y = {-0.0001,-0.0001,-0.0001,120,0,0,0};

void TIMG0_IRQHandler(void) {
    if(DL_TimerG_getPendingInterrupt(TIMER_0_INST) == DL_TIMER_IIDX_ZERO) {
        extern double x, y;  // 声明外部变量
        
        duty_x = PID_Update(&FollowPID_X, FollowPID_X.setpoint, x);
        duty_y = PID_Update(&FollowPID_Y, FollowPID_Y.setpoint, y);

     

        duty_y=duty_y+0.075;
        duty_x=duty_x+0.075;
        duty_x = (duty_x > 0.125) ? 0.125 : (duty_x < 0.025) ? 0.025 : duty_x;
        duty_y = (duty_y > 0.125) ? 0.125 : (duty_y < 0.025) ? 0.025 : duty_y;
        // set_duty(duty_y, 1);
        // set_duty(duty_x, 0);

    }
}