/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ti_msp_dl_config.h"
#include "step_motor.h"
#include "delay.h"
#include "pid_demo.h"
#include "uart.h"
#include "uart_vofa.h"

extern struct STEP_MOTOR step_motor_lr;
extern struct STEP_MOTOR step_motor_ud;
extern volatile UART_RxData uart_rx_data;

void pid_formula_positional(PID_T *pid);
void vofa_draw_graphical(uint8_t _dataflag);
void pid_out_limit(PID_T * _tpPID);

#define PID_X  1
#define PID_Y  2

PID_T g_tXPID = {0.2, 0.1,0.1,160,0,0,1000,0,0,0,0,0,0}; // x轴PID
PID_T g_tYPID = {-0.2, -0.1,-0.1,120,0,0,1000,0,0,0,0,0,0}; // y轴PID
int main(void)
{
    SYSCFG_DL_init();
    //清除定时器中断标志
    NVIC_ClearPendingIRQ(TIMER_0_INST_INT_IRQN);
    //使能定时器中断
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    //清除定时器中断标志
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    //使能定时器中断
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);


    pid_Init(); // 初始化PID参数
    
    while (1) {
        // if(DL_GPIO_readPins(KEY_PORT, KEY_R_PIN) == 0)
        // step_motor_lr.remain_steps = 10;
        // else if(DL_GPIO_readPins(KEY_PORT, KEY_L_PIN) == 0)
        //     step_motor_lr.remain_steps = -10;
        // if(DL_GPIO_readPins(KEY_PORT, KEY_U_PIN) == 0)
        // step_motor_ud.remain_steps = 10;
        // else if(DL_GPIO_readPins(KEY_PORT, KEY_D_PIN) == 0)
        //     step_motor_ud.remain_steps = -10;
        // step_motor_lr.remain_steps = 500;
        // delay_ms(2000);
        // step_motor_lr.remain_steps = -500;
        // delay_ms(2000);
        
        g_tXPID.current = uart_rx_data.x;
        g_tYPID.current = uart_rx_data.y;
        pid_formula_positional(&g_tXPID);
        pid_formula_positional(&g_tYPID);
        pid_out_limit(&g_tYPID);
        pid_out_limit(&g_tXPID);
        step_motor_lr.remain_steps = (int)(g_tXPID.out);
        step_motor_ud.remain_steps = (int)(g_tYPID.out);
        vofa_draw_graphical(PID_X);
        vofa_draw_graphical(PID_Y);
        // 可适当延时
        delay_ms(50);

    }
}
