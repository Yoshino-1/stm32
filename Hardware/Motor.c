#include "stm32f10x.h"                  // Device header
#include "ALL_Define.h"

int16_t Motor1,Motor4;

void Motor_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	AIN1=0,AIN2=0;
	BIN1=0,BIN2=0;
}

int16_t myabs(int16_t a)
{ 		   
	  int16_t temp;
		if(a<0)  temp=-a;  
	  else temp=a;
	  return temp;
}

void Xianfu_Pwm(void)
{
    if(Motor1<-7200 ) Motor1=-7200 ;
		if(Motor1>7200 )  Motor1=7200 ;
	  if(Motor4<-7200 ) Motor4=-7200 ;
		if(Motor4>7200 )  Motor4=7200 ;
}

void Set_PWM(int16_t Motor1,int16_t Motor4)
{
	if(Motor1<0)			AIN2=1,			AIN1=0;
	else 	            AIN2=0,			AIN1=1;
	Set_PWM1(myabs(Motor1));
	if(Motor4<0)	BIN1=1,			BIN2=0;
	else          BIN1=0,			BIN2=1;
	Set_PWM4(myabs(Motor4));

}

void Turn_Off(float Angle, float Voltage)
{
		if(Angle<-50||Angle>50||Voltage<9)	 //电池电压低于11.1V关闭电机
		{	                                   //===倾角大于40度关闭电机																			 
				Motor1=0;
				Motor4=0;
		}		
}
