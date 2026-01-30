#include "Uart.h"
#include "Board.h"
#include "STEP_MOTOR.h"   

extern char txBuf[100];

volatile uint8_t rx_data;
//                             帧头                 编号      方向       转动的步(2)        校验      帧尾(2)       
volatile uint8_t rx_order[] = {0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x02, 0xFF, 0xFA};
volatile uint8_t last_data = 0x00;
volatile uint8_t pt = 0x00;

// extern struct STEP_MOTOR step_motor_0;
// extern struct STEP_MOTOR step_motor_1;

extern int32_t A_remain_step;
extern int32_t B_remain_step;
extern uint16_t Half_Perieod;

/******************************************************************
 * 函 数 名 称：send_char
 * 函 数 说 明：
 * 函 数 形 参：1.串口端口 2.需发送的字符
 * 函 数 返 回：无
 * 备       注：
******************************************************************/
void send_char(UART_Regs *uart, uint8_t data)
{
    //当串口忙的时候等待，不忙的时候再发送传进来的字符(其实也可以用blocking阻塞式)
    while(DL_UART_isBusy(uart) == true);
    DL_UART_transmitData(uart, data);
}


/******************************************************************
 * 函 数 名 称：send_str
 * 函 数 说 明：
 * 函 数 形 参：1.串口端口  2.str指针的值，也就是一段字符串
 * 函 数 返 回：无
 * 备       注：
******************************************************************/
void send_str(UART_Regs *uart, uint8_t * data)
{
    //1.先检查指针是否为空，当前字符串首地址不为空
    //2.再检查字符串是否结束，当前字符串地址不在结尾
    while(data != NULL && *data != '\0')
    {
        //发送字符串首地址中的字符，并且在发送完成之后首地址自增
        send_char(uart, *data);
        data ++;
    }
}


//按照协议翻译接收到的数据信息
void UART_rx_dataframe(void)
{
    rx_data = DL_UART_receiveDataBlocking(UART_K230_INST);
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
            //电机A(0)
            if(rx_order[2] == 0)
            {
                if(rx_order[3] == 0)
                {
                    //A电机逆时针转
                    //motorA_go_steps(rx_order[4]*256 + rx_order[5], 0);
                    A_remain_step = -(uint32_t) rx_order[4] * 256 - (uint32_t) rx_order[5];
                }
                if(rx_order[3] == 1)
                {
                    //A电机顺时针转
                    A_remain_step = (uint32_t) rx_order[4] * 256 + (uint32_t) rx_order[5];
                }

            }
            //电机B(1)
            else if(rx_order[2] == 1)
            {
                if(rx_order[3] == 0)
                {
                    //B电机逆时针转
                    B_remain_step = -(uint32_t) rx_order[4] * 256 - (uint32_t) rx_order[5];
                }
                if(rx_order[3] == 1)
                {
                    //B电机顺时针转
                    B_remain_step = (uint32_t) rx_order[4] * 256 + (uint32_t) rx_order[5];
                }

            }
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


//接收来自k230的串口信息
void UART_K230_INST_IRQHandler(void)
{
    switch(DL_UART_getPendingInterrupt(UART_K230_INST))
    {
        //如果是接收中断
        case DL_UART_IIDX_RX:
            
            UART_rx_dataframe();
            break;
            
        default://其他的定时器中断
            break;
    }
}




/******************************************************************
 * 函 数 名 称：Ecd_SendString（编码器发送字符串）
 * 函 数 说 明：串口发送
 * 函 数 形 参：str指针的值，也就是一段字符串
 * 函 数 返 回：无
 * 备       注：等价写法：
                char* a;     常见写法，强调 "char*" 是一种指针类型
                char *b;     等价写法，强调 "*b" 是一个指针变量
******************************************************************/
void Ecd_SendString(char *str)
{
    //1.先检查指针是否为空，当前字符串首地址不为空
    //2.再检查字符串是否结束，当前字符串地址不在结尾
    while(str != NULL && *str != '\0')
    {
        DL_UART_Main_transmitDataBlocking(UART_Encoder_INST, *str++);
    }
}

/******************************************************************
 * 函 数 名 称：Uart_SendString_1
 * 函 数 说 明：阻塞的串口发送，阻塞（等待传输完成），数据完全发送到 UART 硬件后返回
 * 函 数 形 参：str指针的值，也就是一段字符串
 * 函 数 返 回：无
 * 备       注：不需要忙检测
******************************************************************/
void Uart_SendString_1(char *str)
{
    //1.先检查指针是否为空，当前字符串首地址不为空
    //2.再检查字符串是否结束，当前字符串地址不在结尾
    while(str != NULL && *str != '\0')
    {
        DL_UART_transmitDataBlocking(UART_Encoder_INST, *str);
        str++;
    }
}


/******************************************************************
 * 函 数 名 称：Uart_SendString_2
 * 函 数 说 明：非阻塞的串口发送，非阻塞（立即返回），数据放入发送缓冲区后立即返回
 * 函 数 形 参：str指针的值，也就是一段字符串
 * 函 数 返 回：无
 * 备       注：需要忙检测
******************************************************************/
void Uart_SendString_2(char *str)
{
    //1.先检查指针是否为空，当前字符串首地址不为空
    //2.再检查字符串是否结束，当前字符串地址不在结尾
    while(str != NULL && *str != '\0')
    {
        //当串口0忙的时候等待，不忙的时候再发送传进来的字符
        while(DL_UART_isBusy(UART_Encoder_INST) == true);
        //发送字符串首地址中的字符，并且在发送完成之后首地址自增
        DL_UART_Main_transmitData(UART_Encoder_INST, *str);
        str++;
        //DL_UART_Main_transmitData(UART_0_INST, *str++);
    }
}


/*
1.串口接收：

1.1需要忙检测
DL_UART_receiveData()

1.2不需要忙检测
uint8_t DL_UART_receiveDataBlocking(const UART_Regs *uart)
{
    while (DL_UART_isRXFIFOEmpty(uart)) {
    };

    return DL_UART_receiveData(uart);
}

2.串口接受中断：

2.1实现串口的实时接收和发送
void UART0_IRQHandler(void)
{
    if(DL_UART_getPendingInterrupt(UART0) == DL_UART_IIDX_RX)
    {
        ch = DL_UART_receiveDataBlocking(UART0);
        DL_UART_transmitDataBlocking(UART0, ch);
    }
}

*/


// /******************************************************************
//  * 函 数 名 称：I2C_Uart_SendString
//  * 函 数 说 明：非阻塞的串口发送，非阻塞（立即返回），数据放入发送缓冲区后立即返回
//  * 函 数 形 参：str指针的值，也就是一段字符串
//  * 函 数 返 回：无
//  * 备       注：需要忙检测
// ******************************************************************/
// void I2C_Uart_SendString(char *str)
// {
//     //1.先检查指针是否为空，当前字符串首地址不为空
//     //2.再检查字符串是否结束，当前字符串地址不在结尾
//     while(str != NULL && *str != '\0')
//     {
//         //当串口0忙的时候等待，不忙的时候再发送传进来的字符
//         while(DL_UART_isBusy(UART_I2C_INST) == true);
//         //发送字符串首地址中的字符，并且在发送完成之后首地址自增
//         DL_UART_Main_transmitData(UART_I2C_INST, *str);
//         str++;
//         //DL_UART_Main_transmitData(UART_0_INST, *str++);
//     }
// }




