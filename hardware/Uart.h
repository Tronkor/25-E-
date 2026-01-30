#ifndef	_UART_H
#define _UART_H

#include "ti_msp_dl_config.h"

void Ecd_SendString(char *str);
void Uart_SendString_1(char *str);
void Uart_SendString_2(char *str);
// void I2C_Uart_SendString(char *str);

void send_char(UART_Regs *uart, uint8_t data);
void send_str(UART_Regs *uart, uint8_t * data);
void UART_rx_dataframe(void);

#endif
