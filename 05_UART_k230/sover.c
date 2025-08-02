
#include "ti_msp_dl_config.h"
uint32_t CompareValue0 = 0;
uint32_t CompareValue1 = 0;
// 修正后的set_duty函数
void set_duty(float duty, uint8_t channel) {   
   
    
    

    if(channel == 0) {
        CompareValue0 = 80000 * duty;
        DL_Timer_setCaptureCompareValue(PWM_0_INST, CompareValue0, DL_TIMER_CC_0_INDEX);
        CompareValue0 = 0;
    } 
    if(channel == 1) {
        CompareValue1 = 8000 * duty;
        DL_Timer_setCaptureCompareValue(PWM_1_INST, CompareValue1, DL_TIMER_CC_1_INDEX);
        CompareValue1 = 0;
    }
}

// //舵机角度转化为PWM函数
// int Angle_to_PWM_180(float Angle)
// {
// 	//PWM 500~2500 对应占空比 2.5%~12.5%，对应舵机 0-180度
	

// 	// 180度舵机角度转换
//     if (Angle < 0.0f) Angle = 0.0f;
//     if (Angle > 180.0f) Angle = 180.0f;
    
//     // 线性映射：PWM = 500 + (2500-500)*Angle/180
//     // 简化后：PWM = 500 + 2000*Angle/180
//     int PWM = (int)(500 + (2000.0f * Angle / 180.0f));
    
//     // 确保PWM值在有效范围内
//     if (PWM < 500) PWM = 500;
//     if (PWM > 2500) PWM = 2500;
    
//     return PWM;
// }
// int Angle_to_PWM_270(float Angle)	
// {//如果是270度舵机，则使用下面内容

// 	// 限制角度范围在0~270度
//     if (Angle < 0.0f) Angle = 0.0f;
//     if (Angle > 270.0f) Angle = 270.0f;
    
//     // 线性映射：PWM = 500 + (2500-500)*Angle/270
//     // 简化后：PWM = 500 + 2000*Angle/270
//     int PWM = (int)(500 + (2000.0f * Angle / 270.0f));
    
//     // 确保PWM值在有效范围内
//     if (PWM < 500) PWM = 500;
//     if (PWM > 2500) PWM = 2500;
    
//     return PWM;

// }

