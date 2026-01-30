#include "Encoder.h"
#include "Board.h"

uint32_t gpio_interrup;
extern int32_t Get_Encoder_count1,Get_Encoder_count2,encoder1_cpv,encoder2_cpv,PWMA,PWMB;


/*******************************************************
函数功能：外部中断模拟编码器信号
入口函数：无
返回  值：无
***********************************************************/
void GROUP1_IRQHandler(void)
{
	//获取中断信号，二倍频
	gpio_interrup = DL_GPIO_getEnabledInterruptStatus(GPIOA,Encoder1_E1A_PIN|Encoder1_E1B_PIN|Encoder2_E2A_PIN|Encoder2_E2B_PIN);

    // encoder1
	if((gpio_interrup & Encoder1_E1A_PIN)==Encoder1_E1A_PIN)
	{
		if(!DL_GPIO_readPins(Encoder1_PORT,Encoder1_E1B_PIN)) //Encoder1_PORT 宏定义 GPIOA
		{
			Get_Encoder_count1--;
		}
		else
		{
			Get_Encoder_count1++;
		}
	}
	else if((gpio_interrup & Encoder1_E1B_PIN)==Encoder1_E1B_PIN)
	{
		if(!DL_GPIO_readPins(Encoder1_PORT,Encoder1_E1A_PIN))
		{
			Get_Encoder_count1++;
		}
		else
		{
			Get_Encoder_count1--;
		}
	}

	// encoder2
	if((gpio_interrup & Encoder2_E2A_PIN)==Encoder2_E2A_PIN)
	{
		if(!DL_GPIO_readPins(Encoder2_PORT,Encoder2_E2B_PIN))
		{
			Get_Encoder_count2--;
		}
		else
		{
			Get_Encoder_count2++;
		}
	}
	else if((gpio_interrup & Encoder2_E2B_PIN)==Encoder2_E2B_PIN)
	{
		if(!DL_GPIO_readPins(Encoder2_PORT,Encoder2_E2A_PIN))
		{
			Get_Encoder_count2++;
		}
		else
		{
			Get_Encoder_count2--;
		}
	}
	DL_GPIO_clearInterruptStatus(GPIOA,Encoder1_E1A_PIN|Encoder1_E1B_PIN|Encoder2_E2A_PIN|Encoder2_E2B_PIN);
}

