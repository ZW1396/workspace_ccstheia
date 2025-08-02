#include "uart.h"
#include "ti_msp_dl_config.h"
#include "sover.h"
// 全局变量定义
double x = 0, y = 0;  // 初始化目标坐标
double aa = 0;
int main(void) {
    SYSCFG_DL_init();
    
    NVIC_ClearPendingIRQ(TIMER_0_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);
    NVIC_ClearPendingIRQ(UART_0_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_0_INST_INT_IRQN);
    NVIC_ClearPendingIRQ(UART_1_INST_INT_IRQN);
    NVIC_EnableIRQ(UART_1_INST_INT_IRQN);


    DL_Timer_startCounter(PWM_0_INST);
    DL_Timer_startCounter(PWM_1_INST);

    set_duty(0.075, 1);
    set_duty(0.075, 0);

    // set_duty(0.075,0);
    while(1) {    
        if(ProcessTargetFrame()) {
            x = target_x;;
            y = target_y;
        }
        if((x == 160) && (y == 120)){
            DL_GPIO_setPins(key_PORT,key_PIN_0_PIN);
        }
    }
}