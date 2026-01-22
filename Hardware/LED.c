#include "stm32f10x.h"                  // Device header
#include "ALL_Define.h"

//LED  PC13引脚 0亮1灭
void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	LED=0;
}

void LED_ON(void)
{
	LED=0;
}

void LED_OFF(void)
{
	LED=1;
}

void LED_Turn(void)
{
  if(LED==0) LED=1;
	else LED=0;
}
//配合定时器使用,LED闪烁一次的周期是Time*定时器时间
void LED_Flash(uint16_t Time)
{
	static int temp;
 	if(0==Time) LED=1;
	else   if(++temp==Time)   LED=~LED,temp=0;
}
