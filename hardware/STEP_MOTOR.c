#include "STEP_MOTOR.h"    
#include "Board.h"
#include <math.h>     
#include <stdlib.h>   
#include "Uart.h"

//学不会电磁场的代码：
//0号电机左右转动
// volatile struct STEP_MOTOR step_motor_0 = {0, 0, 0};
// volatile struct STEP_MOTOR step_motor_1 = {0, 0, 1};

volatile int32_t A_remain_step;
volatile int32_t B_remain_step;

volatile int16_t roi = 30;


//周期单位：微秒
//自动回正的速度super
volatile uint16_t Super_Fast_Perieod = 80;
volatile uint16_t Fast_Perieod = 100;

//周期单位：微秒
//自动回正的速度
volatile uint16_t Super_Perieod = 180;
volatile uint16_t Perieod = 300;

volatile uint16_t Fast = 300;
volatile uint16_t Slow = 500;

volatile uint16_t AB = 700;
volatile uint16_t CD = 150;


//遥控的速度
//周期单位：微秒
volatile uint16_t Adjust_Half_Perieod = 450;

//我自己的代码

void Fast_StepA(void)
{
    //偏离严重区域
    if(A_remain_step > roi)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
        //转更快
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Fast_Perieod);

        A_remain_step--;
    }
    else if(A_remain_step < -roi)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_A_PIN);
        //转更快
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Fast_Perieod);

        A_remain_step++;
    }

    //中心附近区域
    else if(A_remain_step <=roi && A_remain_step > 0)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Fast_Perieod);

        A_remain_step--;
    }
    else if(A_remain_step >=-roi && A_remain_step < 0)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_A_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Fast_Perieod);

        A_remain_step++;
    }
    // else if(0 == A_remain_step)
    // {
    //     //失能ENA
    //     DL_GPIO_clearPins(EN_PORT,EN_MA_PIN);
    // }
}

void Fast_StepB(void)
{
    //偏离严重区域
    if(B_remain_step > roi)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_B_PIN);
        //转更快
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Fast_Perieod);

        B_remain_step--;
    }
    else if(B_remain_step < -roi)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_B_PIN);
        //转更快 
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Fast_Perieod);

        B_remain_step++;
    }

    //中心附近区域
    else if(B_remain_step <= roi && B_remain_step > 0)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_B_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Fast_Perieod);

        B_remain_step--;
    }
    else if(B_remain_step >= -roi && B_remain_step < 0)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_B_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Fast_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Fast_Perieod);

        B_remain_step++;
    }

    //中心附近区域
    // else if(0 == B_remain_step)
    // {
    //     //失能ENA
    //     DL_GPIO_clearPins(EN_PORT,EN_MB_PIN);
    // }
}


void stepA(void)
{
    //偏离严重区域
    if(A_remain_step > roi)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
        //转个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Perieod);

        A_remain_step--;
    }
    else if(A_remain_step < -roi)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_A_PIN);
        //转个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Super_Perieod);

        A_remain_step++;
    }

    //中心附近区域
    else if(A_remain_step <=roi && A_remain_step > 0)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Perieod);

        A_remain_step--;
    }
    else if(A_remain_step >=-roi && A_remain_step < 0)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_A_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
        Delay_us(Perieod);

        A_remain_step++;
    }
}

void stepB(void)
{
    //偏离严重区域
    if(B_remain_step > roi)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_B_PIN);
        //转2个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Perieod);


        B_remain_step--;
    }
    else if(B_remain_step < -roi)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_B_PIN);
        //转2个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Super_Perieod);


        B_remain_step++;
    }

    //中心附近区域
    else if(B_remain_step <= roi && B_remain_step > 0)
    {
        //dir=1,顺时针转
        DL_GPIO_setPins(DIR_PORT,DIR_B_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Perieod);

        B_remain_step--;
    }
    else if(B_remain_step >= -roi && B_remain_step < 0)
    {
        //dir=0,逆时针转
        DL_GPIO_clearPins(DIR_PORT,DIR_B_PIN);
        //转1个步进角
        DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Perieod);
        DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorB_PIN);
        Delay_us(Perieod);

        B_remain_step++;
    }
}


/******************************************************************
 * 函 数 名 称：Left
 * 函 数 说 明：驱动电机A左转一个步进角
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 备      注：无
******************************************************************/
void Left_fast(void)
{
	//dir == 0逆时针
	DL_GPIO_clearPins(DIR_PORT,DIR_A_PIN);
    //使能ENA
    // DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
			
    DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Fast);
    DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Fast);
}


void Left_slow(void)
{
	//dir == 0逆时针
	DL_GPIO_clearPins(DIR_PORT,DIR_A_PIN);
    //使能ENA
    // DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
			
    DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Slow);
    DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Slow);
}


/******************************************************************
 * 函 数 名 称：Right
 * 函 数 说 明：驱动电机A右转一个步进角
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 备      注：无
******************************************************************/
void Right_fast(void)
{
    //dir == 1顺时针
	DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
    //使能ENA
    // DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
			
    DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Fast);
    DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Fast);
}

void Right_slow(void)
{
    //dir == 1顺时针
	DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
    //使能ENA
    // DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
			
    DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Slow);
    DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(Slow);
}

void Right_AB(void)
{
    //dir == 1顺时针
	DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
    //使能ENA
    // DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
			
    DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(AB);
    DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(AB);
}

void Right_CD(void)
{
    //dir == 1顺时针
	DL_GPIO_setPins(DIR_PORT,DIR_A_PIN);
    //使能ENA
    // DL_GPIO_setPins(EN_PORT,EN_MA_PIN);
			
    DL_GPIO_setPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(CD);
    DL_GPIO_clearPins(STEP_MOTOR_PORT, STEP_MOTOR_motorA_PIN);
    Delay_us(CD);
}








