#include "uart.h"
#include "ti_msp_dl_config.h"
#include "step_motor.h"
#include "pid_demo.h"



volatile uint8_t rx_order[9];
volatile uint8_t pt = 0;
volatile uint8_t frame_started = 0;
volatile UART_Data uart_data = {0};
uint8_t uart_test =0;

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

void UART0_rx_dataframe() {
    uint8_t rx_data = DL_UART_receiveData(UART_0_INST);
    
    // 直接按顺序填充到 rx_order，不跳过帧头
    if (pt < 9) {
        rx_order[pt] = rx_data;
        pt++;
    } else {
        pt = 0;  // 缓冲区满后重置
    }
    
    // 检查是否收到完整帧（0xAA 0xAA ... 0xFF 0xFF）
    if (pt == 9) {
        // 验证帧头和帧尾
        if (rx_order[0] == 0xAA && rx_order[1] == 0xAA && 
            rx_order[7] == 0xFF && rx_order[8] == 0xFF) {
            // 计算校验和（假设校验和是 rx_order[2]~rx_order[5] 的和）
            uint8_t checksum = (rx_order[2] + rx_order[3] + rx_order[4] + rx_order[5]) % 256;
            if (checksum == rx_order[6]) {
                // 解析数据（高位在前）
                uart_data.x = (rx_order[2] << 8) | rx_order[3];  // rx_order[2]是高位
                uart_data.y = (rx_order[4] << 8) | rx_order[5];  // rx_order[4]是高位
            }
        }
        pt = 0;  // 处理完成后重置指针
    }
}



void UART_0_INST_IRQHandler(void)
{
    //如果产生了串口中断
    switch( DL_UART_getPendingInterrupt(UART_0_INST) )
    {
        case DL_UART_IIDX_RX://如果是接收中断
            UART0_rx_dataframe();

            break;

        default://其他的串口中断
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
