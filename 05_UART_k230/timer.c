#include "ti_msp_dl_config.h"
#include "step_motor.h"
#include "pid_demo.h"
#include "uart.h"
extern struct STEP_MOTOR step_motor_lr;
extern struct STEP_MOTOR step_motor_ud;
extern volatile UART_Data uart_data; 
PID_T g_tXPID = {-0.07, 0,0,160,0,0,100,0,0,0,0,0,0}; // x轴PID
PID_T g_tYPID = {0.05, 0,0,120,0,0,100,0,0,0,0,0,0}; // y轴PID
char buf[35] = {'\0'};
int count = 0;
void pid_out_limit(PID_T * _tpPID);

void pid_closeloop_motor(float _left_target, float _right_target);
void TIMG0_IRQHandler()
{
    switch (DL_TimerG_getPendingInterrupt(TIMER_0_INST)) {
        case DL_TIMER_IIDX_ZERO:
        // count--;
        // if(count<0)
        // {
        // sprintf(buf,"%.2f,%.2f\r\n",
        // g_tXPID.out,g_tYPID.out);
        // uart0_send_string(buf);
        // count = 500;
        // }
        count++;
        if(count % 50 == 0){
        g_tXPID.current = uart_data.x;
        g_tYPID.current = uart_data.y;
        pid_closeloop_motor(g_tXPID.current, g_tYPID.current);
        step_motor_lr.remain_steps=g_tXPID.out;
        step_motor_ud.remain_steps=g_tYPID.out;
        count = 0;
        }

        if(step_motor_lr.remain_steps > 0)
        {
            step(&step_motor_lr, 1);
            step_motor_lr.remain_steps --;
        }
        else if(step_motor_lr.remain_steps < 0)
        {
            step(&step_motor_lr, -1);
            step_motor_lr.remain_steps ++;
        }
        if(step_motor_ud.remain_steps > 0)
        {
            step(&step_motor_ud, 1);
            step_motor_ud.remain_steps --;
        }
        else if(step_motor_ud.remain_steps < 0)
        {
            step(&step_motor_ud, -1);
            step_motor_ud.remain_steps ++;
        }
        break;
        default:break;
    
    }
}
