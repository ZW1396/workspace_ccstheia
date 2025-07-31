#include "ti_msp_dl_config.h"
#include "step_motor.h"

extern struct STEP_MOTOR step_motor_lr;
extern struct STEP_MOTOR step_motor_ud;

void TIMG0_IRQHandler()
{
    switch (DL_TimerG_getPendingInterrupt(TIMER_0_INST)) {
        case DL_TIMER_IIDX_ZERO:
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
