#include "Task.h"
#include "Motor.h"
#include "Board.h"
#include "Encoder.h"
#include "Uart.h"
#include "Grey.h"
#include "STEP_MOTOR.h"  


extern int32_t Get_Encoder_count1,Get_Encoder_count2,encoder1_cpv,encoder2_cpv,PWMA,PWMB;
extern uint32_t distance;
extern uint16_t counter;


void task1(void)
{
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN);
    Delay_ms(500); //延时0.5秒

    //1圈
    for (int i = 1; i <= 1; i++) 
    {
        //4个角
        for (int j = 1; j <= 4; j++)  
        {
            //计时间器重新开始计时间
            counter = 0;
            //不用循迹感光灯，左转1秒
            while(counter <= 1000)
            {
                Set_PWM(10,500);
                //打开蜂鸣器
                DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
                Delay_ms(200);
                DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
            }

            //右边有一个变为1时，相或后为1，跳出循环
            while(0 == (P6 || P5 || P4 || P3 || P2 || P1))
            {
                // //拐角左转
                // Set_PWM(10,500);
            }

            //循迹，在拐角前，一直循迹
            //左边都变为1时，相与后为1，跳出循环
            while(0 == (P11 && P10 && P9))
            {
                Grey_Control(1000);
            }
        }
    }
    //到达起始点
    TB6612_Motor_Stop();
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 
    
}


void task2(void)
{
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN);
    Delay_ms(500); //延时0.5秒

    //2圈
    for (int i = 1; i <= 2; i++) 
    {
        //4个角
        for (int j = 1; j <= 4; j++)  
        {
            //计时间器重新开始计时间
            counter = 0;
            //不用循迹感光灯，左转1秒
            while(counter <= 1000)
            {
                Set_PWM(10,500);
                //打开蜂鸣器
                DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
                Delay_ms(200);
                DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
            }

            //右边有一个变为1时，相或后为1，跳出循环
            while(0 == (P6 || P5 || P4 || P3 || P2 || P1))
            {
                // //拐角左转
                // Set_PWM(10,500);
            }

            //循迹，在拐角前，一直循迹
            //左边都变为1时，相与后为1，跳出循环
            while(0 == (P11 && P10 && P9))
            {
                Grey_Control(1000);
            }
        }
    }
    
    //到达起始点
    TB6612_Motor_Stop();
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN);  
}


void task3(void)
{
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN);
    Delay_ms(500); //延时0.5秒

    //3圈
    for (int i = 1; i <= 3; i++) 
    {
        //4个角
        for (int j = 1; j <= 4; j++) 
        {
            //计时间器重新开始计时间
            counter = 0;
            //不用循迹感光灯，左转1秒
            while(counter <= 1000)
            {
                Set_PWM(10,500);
                //打开蜂鸣器
                DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
                Delay_ms(200);
                DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
            }

            //右边有一个变为1时，相或后为1，跳出循环
            while(0 == (P6 || P5 || P4 || P3 || P2 || P1))
            {
                // //拐角左转
                // Set_PWM(10,500);
            }

            //循迹，在拐角前，一直循迹
            //左边都变为1时，相与后为1，跳出循环
            while(0 == (P11 && P10 && P9))
            {
                Grey_Control(1000);
            }
            
        }
    }

    //到达起始点
    TB6612_Motor_Stop();
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 
}


void task4(void)
{
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN);
    Delay_ms(500); //延时0.5秒

    //4圈
    for (int i = 1; i <= 4; i++) 
    {
        //4个角
        for (int j = 1; j <= 4; j++) 
        {
            //计时间器重新开始计时间
            counter = 0;
            //不用循迹感光灯，左转1秒
            while(counter <= 1000)
            {
                Set_PWM(10,500);
                //打开蜂鸣器
                DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
                Delay_ms(200);
                DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
            }

            //右边有一个变为1时，相或后为1，跳出循环
            while(0 == (P6 || P5 || P4 || P3 || P2 || P1))
            {
                // //拐角左转
                // Set_PWM(10,500);
            }

            //循迹，在拐角前，一直循迹
            //左边都变为1时，相与后为1，跳出循环
            while(0 == (P11 && P10 && P9))
            {
                Grey_Control(1000);
            }
        }
    }
    
    //到达起始点
    TB6612_Motor_Stop();
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 
}


void task5(void)
{
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN);
    Delay_ms(500); //延时0.5秒
   
    //5圈
    for (int i = 1; i <= 5; i++) 
    {
        //4个角
        for (int j = 1; j <= 4; j++) 
        {
            //计时间器重新开始计时间
            counter = 0;
            //不用循迹感光灯，左转1秒
            while(counter <= 1000)
            {
                Set_PWM(10,500);
                //打开蜂鸣器
                DL_GPIO_clearPins(BELL_PORT,BELL_RING_PIN);
                Delay_ms(200);
                DL_GPIO_setPins(BELL_PORT,BELL_RING_PIN);
            }

            //右边有一个变为1时，相或后为1，跳出循环
            while(0 == (P6 || P5 || P4 || P3 || P2 || P1))
            {
                // //拐角左转
                // Set_PWM(10,500);
            }

            //循迹，在拐角前，一直循迹
            //左边都变为1时，相与后为1，跳出循环
            while(0 == (P11 && P10 && P9))
            {
                Grey_Control(1000);
            }
        }
    }
    
    //到达起始点
    TB6612_Motor_Stop();
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 
}



void upper_task1(void)
{
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN);
    counter = 0;
    //当接收到串口信息，需要转角度时，不停转动
    while(counter <= 500)
    {
        //执行串口发送过来的待转动角度
		Fast_StepA();
		Fast_StepB();
    }

    //1圈
    for (int i = 1; i <= 1; i++) 
    {
        //4个角
        for (int j = 1; j <= 4; j++)  
        {
            //计时间器重新开始计时间
            counter = 0;
            //不用循迹感光灯，左转秒
            while(counter <= 1200)
            {
                Set_PWM(10,430);
                Fast_StepA();
		        Fast_StepB();
            }

            //右边有一个变为1时，相或后为1，跳出循环
            while(0 == (P6 || P5 || P4 || P3 || P2 || P1))
            {
                // //拐角左转
                // Set_PWM(10,500);
                Fast_StepA();
		        Fast_StepB();
            }

            //循迹，在拐角前，一直循迹
            //左边都变为1时，相与后为1，跳出循环
            while(0 == (P11 && P10 && P9))
            {
                Grey_Control(1000);
                Fast_StepA();
		        Fast_StepB();
            }
        }
    }
    
    //到达起始点
    TB6612_Motor_Stop();
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN); 
    
}


void upper_task2(void)
{
    DL_GPIO_clearPins(LED_PORT,LED_blue_PIN);
    counter = 0;
    //当接收到串口信息，需要转角度时，不停转动
    while(counter <= 500)
    {
        //执行串口发送过来的待转动角度
		Fast_StepA();
		Fast_StepB();
    }

    //2圈
    for (int i = 1; i <= 2; i++) 
    {
        //4个角
        for (int j = 1; j <= 4; j++)  
        {
            //计时间器重新开始计时间
            counter = 0;
            //不用循迹感光灯，左转秒
            while(counter <= 1200)
            {
                Set_PWM(10,430);
                Fast_StepA();
		        Fast_StepB();
            }

            //右边有一个变为1时，相或后为1，跳出循环
            while(0 == (P6 || P5 || P4 || P3 || P2 || P1))
            {
                // //拐角左转
                // Set_PWM(10,500);
                Fast_StepA();
		        Fast_StepB();
            }

            //循迹，在拐角前，一直循迹
            //左边都变为1时，相与后为1，跳出循环
            while(0 == (P11 && P10 && P9))
            {
                Grey_Control(1000);
                Fast_StepA();
		        Fast_StepB();
            }
            
        }
    }
    
    //到达起始点
    TB6612_Motor_Stop();
    DL_GPIO_clearPins(LED_PORT,LED_red_PIN);  
}




// //扫描到十字路口后，再直行的函数
// void Go_Straight(int speed)
// {
//     Set_PWM(speed,speed);
//     Delay_ms(500);
// }


// //左转函数
// void Turn_Left(void)
// {
//     Set_PWM(200, 700);
//     Delay_ms(1000);
// }

// //右转函数
// void Turn_Right(void)
// {
//    Set_PWM(600,1500);
//     Delay_ms(700);
// }


// //Task2左转回家函数
// void Turn_Left1(void)
// {
//     Set_PWM(1600,700);
//     Delay_ms(550);
// }

// //Task1右转回家函数
// void Turn_Right1(void)
// {
//    Set_PWM(700,1600);
//     Delay_ms(550);
// }

// //顺时针掉头函数
// void Turn_Around1(void)
// {
//     Set_PWM(-550,550);
//     Delay_ms(1100);
// }

// //逆时针掉头函数
// void Turn_Around2(void)
// {
//     Set_PWM(550,-550);
//     Delay_ms(1100);
// }

   