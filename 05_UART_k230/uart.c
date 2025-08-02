#include "uart.h"
#include "ti_msp_dl_config.h"


//串口发送单个字符
void uart0_send_char(char ch)
{
    //当串口0忙的时候等待，不忙的时候再发送传进来的字符
    while( DL_UART_isBusy(UART_1_INST) == true );
    //发送单个字符
    DL_UART_Main_transmitData(UART_1_INST, ch);
}
//串口发送字符串
void uart0_send_string(char* str)
{
    //当前字符串地址不在结尾 并且 字符串首地址不为空
    while(*str!=0&&str!=0)
    {
        //发送字符串首地址中的字符，并且在发送完成之后首地址自增
        uart0_send_char(*str++);
    }
}


void send_char(UART_Regs *uart, uint8_t data)
{
    while (DL_UART_isBusy(uart) == true) {
    
    }
    DL_UART_transmitData(uart, data);
}

void send_str(UART_Regs *uart, uint8_t * data)
{
    while (*data!=0 && data!=0) 
    {
        send_char(uart, *data);
        data ++;
    }
}

// 全局变量
volatile TargetRxState rx_state = TARGET_IDLE;
volatile TargetFrame rx_frame;
volatile uint8_t rx_bytes_received = 0;
uint16_t target_x = 0;
uint16_t target_y = 0;
uint8_t byte = 0;
int a = 0;
/**
 * @brief UART接收中断服务函数（目标值专用）
 * @param uart UART外设指针
 * 
 * 状态转移逻辑：
 * IDLE → HEADER (0xAA) → RECEIVING (收6字节) → READY
 * 任何错误都会复位到IDLE状态
 */

void UART_RxHandler() {
    uint8_t byte = DL_UART_Main_receiveData(UART_0_INST);
    a += 1;
    switch(rx_state) {
        case TARGET_IDLE:
            if(byte == 0xAA) {
                rx_state = TARGET_HEADER;
                rx_bytes_received = 0;
                ((uint8_t*)&rx_frame)[rx_bytes_received++] = byte;
            }
            break;
            
        case TARGET_HEADER:
        case TARGET_RECEIVING:
            ((uint8_t*)&rx_frame)[rx_bytes_received++] = byte;
            if(rx_bytes_received >= sizeof(TargetFrame)) {
                rx_state = TARGET_READY;
            } else {
                rx_state = TARGET_RECEIVING;
            }
            break;
            
        default:
            rx_state = TARGET_IDLE;
            break;
    }
}

/**
 * @brief 处理目标值帧
 * @return bool  true:有效目标值 false:无效帧
 * 
 * 校验流程：
 * 1. 检查帧尾(0xFF)
 * 2. 验证校验和(X^Y)
 */
bool ProcessTargetFrame(void) {
    if(rx_state != TARGET_READY) return false;
    
    /* 帧尾验证 */
    if(rx_frame.End != 0xFF) {
        rx_state = TARGET_IDLE;
        return false;
    }
    
    /* 校验和验证（与Python发送端完全一致） */
    uint8_t calc_checksum = (rx_frame.X_high ^ rx_frame.X_low) ^ 
                           (rx_frame.Y_high ^ rx_frame.Y_low);
    
    if(calc_checksum != rx_frame.Checksum) {
        rx_state = TARGET_IDLE;
        return false;
    }
    
    /* 组合成16位坐标（大端序转主机序） */
    target_x = (rx_frame.X_high << 8) | rx_frame.X_low;
    target_y = (rx_frame.Y_high << 8) | rx_frame.Y_low;
    

    
    rx_state = TARGET_IDLE;
    return true;
}



void UART_0_INST_IRQHandler(void) {
    switch(DL_UART_getPendingInterrupt(UART_0_INST)) {
        case DL_UART_IIDX_RX:
            UART_RxHandler();
          
            break;
        default:
            break;
    }
}
// void UART_1_INST_IRQHandler(void)
// {
//     //如果产生了串口中断
//     switch( DL_UART_getPendingInterrupt(UART_1_INST) )
//     {
//         case DL_UART_IIDX_RX://如果是接收中断
//              //UART0_rx_dataframe();
//              uart_test = DL_UART_Main_receiveData(UART_1_INST);
//             // //将保存的数据再发送出去
//              uart0_send_char(uart_test);
//             break;

//         default://其他的串口中断
//             break;
//     }
// }
