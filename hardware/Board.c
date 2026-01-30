#include "Board.h"
#include "Motor.h"
#include "Encoder.h"
#include "Uart.h"
#include "Task.h"
#include "Grey.h"
#include "stdio.h"

void Delay_ms(uint32_t ms)
{
    while(ms--)//执行ms次1毫秒延时
        delay_cycles(CPUCLK_FREQ/1000);//延时1毫秒
}

void Delay_us(uint32_t us)
{
    while(us--)//执行us次1微秒延时
        delay_cycles(80);//延时1微秒
}




