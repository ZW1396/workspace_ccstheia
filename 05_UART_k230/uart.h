#ifndef UART_H_
#define UART_H_

#include "ti_msp_dl_config.h"

//发送字符
void send_char(UART_Regs *uart, uint8_t data);

//发送字符串
void send_str(UART_Regs *uart, uint8_t * data);

typedef struct {
    uint8_t x;
    uint8_t y;
} UART_RxData;

// uint8_t uart_get_x(void);
// uint8_t uart_get_y(void);

extern volatile UART_RxData uart_rx_data;
#endif
