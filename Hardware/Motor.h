#ifndef __MOTOR_H
#define __MOTOR_H

#define  AIN1 PBout(12)
#define  AIN2 PBout(13)
#define  BIN1 PBout(14)
#define  BIN2 PBout(15)

void Motor_Init(void);
int16_t myabs(int16_t a);
void Xianfu_Pwm(void);
void Set_PWM(int16_t Motor1,int16_t Motor4);
void Turn_Off(float Angle, float Voltage);

#endif
