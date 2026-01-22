#include "stm32f10x.h"                  // Device header
#include "All_Define.h"

void ALL_Init(void)
{
	LED_Init();
	OLED_Init();
	Character_String_Show();
	//Key_Init();
	//Timer_Init(10000-1,36-1);
	PWM_Init(7200-1,1-1);
	Motor_Init();
	Encoder_Init_TIM2(65536-1,1-1);
	Encoder_Init_TIM3(65536-1,1-1);
	AD_Init();
	MPU6050_IIC_IO_Init();
	MPU6050_DMP_Init();
	MPU6050_Exti_Init();
	Set_PWM(5000,5000);
}
