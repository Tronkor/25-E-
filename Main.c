/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "ti_msp_dl_config.h"
#include "stdio.h"
#include "Motor.h"
#include "Encoder.h"
#include "Board.h"
#include "Uart.h"
#include "Task.h"
#include "Grey.h"
#include "STEP_MOTOR.h"  
#include "K230.h"



int32_t Get_Encoder_count1,Get_Encoder_count2,encoder1_cpv,encoder2_cpv,PWMA,PWMB;

int16_t Receive_Buffer = 0, Center_X = 320;
uint32_t distance;
uint16_t counter;
float Canmv_Kp = 5.5;
char txBuf[100];

void TIMER_0_INST_IRQHandler(void);


int main(void)
{
    
    //开发板初始化
    SYSCFG_DL_init();

    DL_Timer_startCounter(PWM_0_INST);//开启PWM输出，如果sysconfig中勾选了Start Timer,就不用写这一句
 
    // //编码器串口中断
    // NVIC_ClearPendingIRQ(UART_Encoder_INST_INT_IRQN);//清楚中断标志位
    // NVIC_EnableIRQ(UART_Encoder_INST_INT_IRQN);//开启中断

    //K230摄像头串口中断
    NVIC_ClearPendingIRQ(UART_K230_INST_INT_IRQN);//清楚中断标志位
    NVIC_EnableIRQ(UART_K230_INST_INT_IRQN);//开启中断

    // //电机编码器引脚外部中断
    // NVIC_ClearPendingIRQ(GPIO_MULTIPLE_GPIOA_INT_IRQN);
    // NVIC_EnableIRQ(GPIO_MULTIPLE_GPIOA_INT_IRQN);

    // //90毫秒定时器中断
    // NVIC_ClearPendingIRQ(TIMER_0_INST_INT_IRQN);
    // NVIC_EnableIRQ(TIMER_0_INST_INT_IRQN);

    //10毫秒定时器中断
    NVIC_ClearPendingIRQ(TIMER_1_INST_INT_IRQN);
    NVIC_EnableIRQ(TIMER_1_INST_INT_IRQN);

    //先关闭蓝灯和红灯
    DL_GPIO_setPins(LED_PORT,LED_blue_PIN); 
    DL_GPIO_setPins(LED_PORT,LED_red_PIN); 
    //关闭蜂鸣器
    DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN); 

    //失能A、B
	DL_GPIO_clearPins(EN_PORT,EN_MA_PIN);
	DL_GPIO_clearPins(EN_PORT,EN_MB_PIN);
    
    // //DL_UART_transmitDataBlocking(UART_K230_INST, 'S');
    // //Delay_ms(1000);

    TB6612_Motor_Stop();

    while (1)
    {
        //基础1圈
        if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key1_PIN))
        {
            Delay_ms(20);  // 消抖
            task1();
        }
        //基础2圈
        if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key2_PIN))
        {
            Delay_ms(20);  // 消抖
            task2();
        }
        //基础3圈
        if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key3_PIN))
        {
            Delay_ms(20);  // 消抖
            task3();
        }
        //基础4圈
        if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key4_PIN))
        {
            Delay_ms(20);  // 消抖
            task4();
        }
        //基础5圈
        if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key5_PIN))
        {
            Delay_ms(20);  // 消抖
            task5();
        }
        //基础第二问，2秒回正
        if(0 == DL_GPIO_readPins(KEY_PORT, KEY_K0_PIN))
        {
            Delay_ms(10);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
            Trace_Rect_2();
        }

        //基础第3问
        //放C点朝左
        if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key6_PIN))
		{
            Delay_ms(10);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
			Trace_Rect_4_Right_90();
		}
		//放C点朝右
		if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key7_PIN))
		{
            Delay_ms(10);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
			Trace_Rect_4_Left_60();
		}

        //放D点朝左
		if(0 == DL_GPIO_readPins(KEY_YT_KEY_LEFT_PORT, KEY_YT_KEY_LEFT_PIN) )
		{
            Delay_ms(10);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
			Trace_Rect_4_Right_60();
		}

        //放D点朝右
		if(0 == DL_GPIO_readPins(KEY_YT_KEY_RIGHT_PORT, KEY_YT_KEY_RIGHT_PIN) )
		{
            Delay_ms(10);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
			Trace_Rect_4_Left_90();
		}

        
        //发挥1
        if(0 == DL_GPIO_readPins(KEY_YT_KEY_UP_PORT, KEY_YT_KEY_UP_PIN))
        {
            Delay_ms(10);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
            upper_task1();
        }
        //发挥2
        if(0 == DL_GPIO_readPins(KEY_YT_KEY_DOWN_PORT, KEY_YT_KEY_DOWN_PIN))
        {
            Delay_ms(10);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
            upper_task2();
        }

        // //发挥3
        // if(0 == DL_GPIO_readPins(KEY_PORT, KEY_Key8_PIN))
        // {
        // }

        //回正测试
        if(0 == DL_GPIO_readPins(KEY_YT_ADJUST_PORT, KEY_YT_ADJUST_PIN))
        {
            Delay_ms(20);  // 消抖
            //使能A、B
	        DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
	        DL_GPIO_setPins(EN_PORT,EN_MB_PIN);
            Adjust();
        }

	}
}







// /******************************************************************
//  * 函 数 名 称：UART_K230_INST_IRQHandler
//  * 函 数 说 明：k230信号串口中断服务函数,识别红线位置
//  * 函 数 形 参：无
//  * 函 数 返 回：无
//  * 备       注：波特率9600  
// ******************************************************************/
// void UART_K230_INST_IRQHandler(void)
// {
//     uint8_t GetData;
//     //如果产生了串口中断
//     switch(DL_UART_getPendingInterrupt(UART_K230_INST))
//     {
//         //如果是接收中断
//         case DL_UART_IIDX_RX:
//             GetData = DL_UART_receiveData(UART_K230_INST);
//             if(GetData == 'P')
//             {
//                 TB6612_Motor_Stop();
//             }
//             else if(GetData == '#')
//                 Receive_Buffer = 0;  
//             else if(GetData == '$')
//                 Center_X = Receive_Buffer;
//             else
//                 Receive_Buffer = Receive_Buffer*10 + (GetData - '0');
//             break;
//         default://其他的定时器中断
//             break;
//     }
// }


// /******************************************************************
//  * 函 数 名 称：TIMER_0_INST_IRQHandler
//  * 函 数 说 明：定时器中断服务函数,电机编码器脉冲计数
//  * 函 数 形 参：无
//  * 函 数 返 回：无
//  * 备       注：已配置为90ms的周期，满转时编码器计数最高320次/90ms
//                 3200/320=10   
// ******************************************************************/
// void TIMER_0_INST_IRQHandler(void)
// {
//     //如果产生了定时器中断
//     //读取Group1的中断寄存器并清除中断标志位
//     switch(DL_Timer_getPendingInterrupt(TIMER_0_INST))
//     {
//         //如果是0溢出中断
//         case DL_TIMER_IIDX_ZERO:
//             distance += 1;
//             // 两个电机安装相反，所以编码器值也要相反 
//             encoder1_cpv = Get_Encoder_count1 * 10;
//             encoder2_cpv = -Get_Encoder_count2 * 10;
//             //串口发送编码器所测的轮速1~3199
//             // sprintf(txBuf, "Enco1:%d Enco2:%d\r\n", encoder1_cpv,encoder2_cpv);
//             // Ecd_SendString(txBuf);

//             // 编码器计数值清零 
//             Get_Encoder_count1 = 0;
//             Get_Encoder_count2 = 0;

//             //LED_Flash(100);//LED1闪烁

//             // PWMA = Velocity_A(500,encoder1_cpv);
//             // PWMB = Velocity_B(500,encoder2_cpv);

            
//             break;

//         default://其他的定时器中断
//             break;
//     }
// }


/******************************************************************
 * 函 数 名 称：TIMER_0_INST_IRQHandler
 * 函 数 说 明：定时器中断服务函数,给基础2和基础3的2秒和4秒计时
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 备       注：已配置为10ms的周期
******************************************************************/
void TIMER_1_INST_IRQHandler(void)
{
    //如果产生了定时器中断
    //读取Group1的中断寄存器并清除中断标志位
    switch(DL_Timer_getPendingInterrupt(TIMER_1_INST))
    {
        //如果是0溢出中断
        case DL_TIMER_IIDX_ZERO:
            counter += 1;
            if(counter >= 4000)
            {
                counter = counter % 4000;  
            }

            break;

        default://其他的定时器中断
            break;
    }
}

