#include "Grey.h"
#include "Board.h"
#include "Motor.h"


/******************************************************************
 * 函 数 名 称：Center
 * 函 数 说 明：根据检测到黑线的灯管位置返回不同的参数
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 备       注：无
******************************************************************/
int Center(void)
{
    //一定要先判断中间区域，
    // 中间区域
    if (P7)   return   0;
    if (P6)   return   0;

    //偏离区域
    if (P8)   return  -50;
    if (P5)   return   50;

    if (P9)   return  -100;
    if (P4)   return   100;   
    
    if (P10)  return  -150;
    if (P3)   return   150;
    
    if (P11)  return  -200;
    if (P2)   return   200;

    //两端
    if (P12)  return  -350;
    if (P1)   return   350;
    
    //没有线循迹时，返回零
    return 0;
}



/******************************************************************
 * 函 数 名 称：Grey_Control
 * 函 数 说 明：灰度巡线控制两轮速度
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 备       注：无
******************************************************************/
void Grey_Control(int32_t BaseSpeed)
{
    int32_t LeftSpeed, RightSpeed;

    LeftSpeed  = BaseSpeed + Center();
    RightSpeed = BaseSpeed - Center();
    
    if(LeftSpeed > 3199) 
        LeftSpeed = 3199;
	else if(LeftSpeed < -3199) 
        LeftSpeed = -3199;

    if(RightSpeed > 3199) 
        RightSpeed = 3199;
	else if(RightSpeed < -3199) 
        RightSpeed = -3199;

    Set_PWM(LeftSpeed, RightSpeed);
}




