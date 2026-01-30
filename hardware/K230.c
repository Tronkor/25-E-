#include "K230.h"
#include "stdio.h"
#include "string.h"
#include "STEP_MOTOR.h"    
#include "Board.h"
#include <math.h>     
#include <stdlib.h>   
#include "Uart.h"

extern uint16_t counter;
extern int32_t A_remain_step;
extern int32_t B_remain_step;

void Trace_Rect_2(void)
{
    //先开蓝灯
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN); 
    
    counter = 0;

    //在1.8秒前，一直回正
    while(counter <= 1700)
    {
        //执行串口发送过来的待转动角度
		stepA();
		stepB();
    }
    DL_GPIO_setPins(LASER_PORT,LASER_ON_PIN); 

    //关蓝灯，开红灯
    DL_GPIO_setPins(LED_PORT,LED_blue_PIN); 
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 
    //打开蜂鸣器
    DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
    Delay_ms(200);
    DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);

}


void Trace_Rect_4_Right_90(void)
{
    //计时间器重新开始计时间
    counter = 0;

    //先开蓝灯
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN); 

    //先右转90度
    for (int i = 1; i <= 1600; i++) 
    {
        Right_fast();
    }

    while(0 == (A_remain_step || B_remain_step))
    {
        //顺时针转动，寻找目标
        Right_slow();

        if(A_remain_step || B_remain_step)
        {
            break;
        }
    }

    //在3.8秒前，一直回正
    while(counter <= 3700)
    {
        //执行串口发送过来的待转动角度
		stepA();
		stepB();

    }

    //关蓝灯
    DL_GPIO_setPins(LED_PORT,LED_blue_PIN); 
    //开红灯
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 
    //打开蜂鸣器
    DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
    Delay_ms(200);
    DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
    //发射激光
    DL_GPIO_setPins(LASER_PORT,LASER_ON_PIN); 

    
}


void Trace_Rect_4_Right_60(void)
{
    //计时间器重新开始计时间
    counter = 0;

    //先开蓝灯
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN); 

    //先右转45度
    for (int i = 1; i <= 1066; i++) 
    {
        Right_fast();
    }

    while(0 == (A_remain_step || B_remain_step))
    {
        //顺时针转动，寻找目标
        Right_slow();

        if(A_remain_step || B_remain_step)
        {
            break;
        }
    }

    //在3.8秒前，一直回正
    while(counter <= 3700)
    {
        //执行串口发送过来的待转动角度
		stepA();
		stepB();

    }

    //关蓝灯
    DL_GPIO_setPins(LED_PORT,LED_blue_PIN); 
    //开红灯
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 

    //打开蜂鸣器
    DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
    Delay_ms(200);
    DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
    //发射激光
    DL_GPIO_setPins(LASER_PORT,LASER_ON_PIN); 
}


void Trace_Rect_4_Left_90(void)
{
    //计时间器重新开始计时间
    counter = 0;

    //先开蓝灯
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN); 

    //先左转90度
    for (int i = 1; i <= 1600; i++) 
    {
        Left_fast();
    }

    while(0 == (A_remain_step || B_remain_step))
    {
        //顺时针转动，寻找目标
        Left_slow();

        if(A_remain_step || B_remain_step)
        {
            break;
        }
    }

    //在3.8秒前，一直回正
    while(counter <= 3700)
    {
        //执行串口发送过来的待转动角度
		stepA();
		stepB();

    }

    //关蓝灯，开红灯
    DL_GPIO_setPins(LED_PORT,LED_blue_PIN); 
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 

    //打开蜂鸣器
    DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
    Delay_ms(200);
    DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
    //发射激光
    DL_GPIO_setPins(LASER_PORT,LASER_ON_PIN); 
}


void Trace_Rect_4_Left_60(void)
{
    //计时间器重新开始计时间
    counter = 0;

    //先开蓝灯
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN); 

    //先左转45度
    for (int i = 1; i <= 1066; i++) 
    {
        Left_fast();
    }

    while(0 == (A_remain_step || B_remain_step))
    {
        //顺时针转动，寻找目标
        Left_slow();

        if(A_remain_step || B_remain_step)
        {
            break;
        }
    }

    //在3.8秒前，一直回正
    while(counter <= 3700)
    {
        //执行串口发送过来的待转动角度
		stepA();
		stepB();

    }

    //关蓝灯，开红灯
    DL_GPIO_setPins(LED_PORT,LED_blue_PIN); 
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 

    //打开蜂鸣器
    DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
    Delay_ms(200);
    DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
    //发射激光
    DL_GPIO_setPins(LASER_PORT,LASER_ON_PIN);  
}


void Adjust(void)
{
    while(1)
    {
        Fast_StepA();
		Fast_StepB();
    }
}


