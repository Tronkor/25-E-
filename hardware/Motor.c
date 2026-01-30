#include "Motor.h"
#include "Board.h"
float Motor_Kp=0.70,  Motor_Ki=0,  Motor_Kd=0.4; //相关速度PID参数
//Kp比例系数，Ki积分系数，用来抵消静态误差，Kd微分系数，用来消抖
/******************************************************************
 * 函 数 名 称：TB6612_Motor_Stop
 * 函 数 说 明：A端和B端电机停止
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 备       注：无
******************************************************************/
void TB6612_Motor_Stop(void)
{
    AIN1_OUT(1);
    AIN2_OUT(1);
    BIN1_OUT(1);
    BIN2_OUT(1);
}


/******************************************************************
 * 函 数 名 称：Motor_Set_PWM
 * 函 数 说 明：左右开环电机速度控制
 * 函 数 形 参：pwma左电机PWM值	pwmb右电机PWM值
 * 函 数 返 回：无
 * 备       注：PWM值范围1-3199
******************************************************************/
void Set_PWM(int pwma,int pwmb)
{
	//所有的pwm波都已经invert,比较值直接输入目标值就行
	//还有一个方法就是改成Edge-aligned Up Counting
	if(pwma>0)
	{
		AIN1_OUT(1);
        AIN2_OUT(0);
        DL_Timer_setCaptureCompareValue(PWM_0_INST, ABS(pwma), GPIO_PWM_0_C0_IDX);
	}
	else
	{
		AIN1_OUT(0);
        AIN2_OUT(1);
		DL_Timer_setCaptureCompareValue(PWM_0_INST, ABS(pwma), GPIO_PWM_0_C0_IDX);
	}

	if(pwmb>0)
	{
		BIN1_OUT(1);
        BIN2_OUT(0);
		DL_Timer_setCaptureCompareValue(PWM_0_INST, ABS(pwmb), GPIO_PWM_0_C1_IDX);
	}
    else
	{
		BIN1_OUT(0);
        BIN2_OUT(1);
		DL_Timer_setCaptureCompareValue(PWM_0_INST, ABS(pwmb), GPIO_PWM_0_C1_IDX);
	}		

}


/***************************************************************************
函数功能：电机的PID闭环控制，增量式PID控制设计,因为每次都是算的ControlVelocityA +
入口参数：左右电机的编码器值
返回值  ：电机的PWM
***************************************************************************/
//左A轮PID
int Velocity_A(int TargetVelocity, int CurrentVelocity)
{
	int Bias;  //定义相关变量
		//静态变量，函数调用结束后其值依然存在
		static int ControlVelocityA, Last_biasA, Last2_biasA; 
		//更新速度偏差
		Bias=TargetVelocity-CurrentVelocity; 

		ControlVelocityA += Motor_Kp * (Bias - Last_biasA) + Motor_Ki * Bias + Motor_Kd * (Bias - 2 * Last_biasA + Last2_biasA);  //增量式PD控制器
		
		//先赋值t-2时刻的偏差，再赋值t-1时刻的偏差
		Last2_biasA = Last_biasA;
		Last_biasA = Bias;

		if(ControlVelocityA > 3199) ControlVelocityA = 3199;
	    else if(ControlVelocityA < -3199) ControlVelocityA = -3199;
		return ControlVelocityA; //返回速度控制值
}


/***************************************************************************
函数功能：电机的PID闭环控制
入口参数：左右电机的编码器值
返回值  ：电机的PWM
***************************************************************************/
int Velocity_B(int TargetVelocity, int CurrentVelocity)
{  
    int Bias;  //定义相关变量
		static int ControlVelocityB, Last_biasB; //静态变量，函数调用结束后其值依然存在
		
		Bias=TargetVelocity-CurrentVelocity; //求速度偏差
		
		ControlVelocityB += Motor_Kp*Bias + Motor_Kd*(Bias-Last_biasB);  //增量式PD控制器

		Last_biasB=Bias;	
	    if(ControlVelocityB > 3199) ControlVelocityB = 3199;
	    else if(ControlVelocityB < -3199) ControlVelocityB = -3199;
		return ControlVelocityB; //返回速度控制值
}


//自做
