#include "stm32f10x.h"                  // Device header
#include "ALL_Define.h"

void TIM4_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM4,TIM_IT_Update)==SET)
	{

		TIM_ClearITPendingBit(TIM4,TIM_IT_Update);
	}
}

void EXTI9_5_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line5)==SET)
	{
		Control();
		EXTI_ClearITPendingBit(EXTI_Line5);
	}
}
