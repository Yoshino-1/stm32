#ifndef __ENCODER_H
#define __ENCODER_H

void Encoder_Init_TIM2(uint32_t ARR,uint16_t PSC);
void Encoder_Init_TIM3(uint32_t ARR,uint16_t PSC);
int16_t Encoder_Get(int8_t TIMX);

#endif
