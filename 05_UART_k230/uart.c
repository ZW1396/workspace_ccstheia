#include "uart.h"
#include "ti_msp_dl_config.h"
#include "step_motor.h"

volatile UART_RxData uart_rx_data;
uint8_t rx_data;
//                                帧头(2)            x(2)                 y(x)       校验     帧尾(2)
volatile uint8_t rx_order[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0xFF, 0xFA};

volatile  uint8_t last_data = 0x00;
volatile uint8_t pt = 0x00;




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

void UART0_rx_dataframe()
{
    rx_data = DL_UART_receiveData(UART_0_INST);
    if(last_data == rx_data && rx_data == 0xAA)
    {
        pt = 2;
        rx_order[0] = 0xAA;
        rx_order[1] = 0xAA;
    }
    else if(last_data == rx_data && rx_data == 0xFF)
    {
        if(rx_order[2] + rx_order[3] + rx_order[4] + rx_order[5] == rx_order[6])
        {
            uart_rx_data.x = (rx_order[2] << 8) | rx_order[3];
            uart_rx_data.y = (rx_order[4] << 8) | rx_order[5];      
        }
    }
    else 
    {
        rx_order[pt] = rx_data;
        pt ++;
        pt %= 9;
    }
    last_data = rx_data;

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

