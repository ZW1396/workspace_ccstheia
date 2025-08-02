#ifndef UART_H
#define UART_H
#include "ti_msp_dl_config.h"
#include <stdint.h>  // 定义uint8_t等标准类型
#include <stdbool.h> // 定义bool类型


#pragma pack(1)
typedef struct {
    uint8_t  Head;
    uint8_t  X_high;
    uint8_t  X_low;
    uint8_t  Y_high;
    uint8_t  Y_low;
    uint8_t  Checksum;
    uint8_t  End;
} TargetFrame;
#pragma pack()


typedef enum {
    TARGET_IDLE,      // 等待帧头
    TARGET_HEADER,    // 收到0xAA
    TARGET_RECEIVING, // 接收数据中
    TARGET_READY      // 帧接收完成
} TargetRxState;

// 全局变量声明
extern volatile TargetRxState rx_state;
extern volatile TargetFrame rx_frame;
extern volatile uint8_t rx_bytes_received;
extern uint16_t target_x;
extern uint16_t target_y;

// 函数声明
void UART_RxHandler();
bool ProcessTargetFrame(void);

#endif