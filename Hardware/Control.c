#include "stm32f10x.h"                  // Device header
#include "ALL_Define.h"
 
float Med_Angle=0;
float Target_Speed=0;	
float Turn_Speed=0;		

#define Velocity_KP   1
#define Velocity_Ki   0.02

#define Vertical_KP   1
#define Vertical_Kd   0.01

#define Turn_KP       1
#define Turn_Kd       0.01

int16_t Encoder_Left,Encoder_Right;
float Pitch,Roll,Yaw;
u8 GyroY_H,GyroY_L;
int16_t GYROY;
u8 GyroZ_H,GyroZ_L;
int16_t GYROZ;
int Vertical_out,Velocity_out,Turn_out;
extern int16_t Motor1,Motor4;
float Voltage;

void Control(void)
{
			Encoder_Left=Encoder_Get(2);
			Encoder_Right=Encoder_Get(3);
	
			MPU6050_DMP_Get_Data(&Pitch,&Roll,&Yaw);
			GyroY_H=mpu6050_read_reg(0x45);
		  GyroY_L=mpu6050_read_reg(0x46);
		  GYROY=(GyroY_H<<8)|GyroY_L;
			
			GyroZ_H=mpu6050_read_reg(0x47);
		  GyroZ_L=mpu6050_read_reg(0x48);
	    GYROZ=(GyroZ_H<<8)|GyroZ_L;
			
			Velocity_out=Velocity_Out(Encoder_Left,Encoder_Right,Target_Speed);
			Vertical_out=Vertical_Out(Velocity_out+Med_Angle,Pitch,GYROY);
			Turn_out=Turn_UP(GYROZ,0);
	
			Motor1=Vertical_out+Turn_out;
			Motor4=Vertical_out-Turn_out;
			Xianfu_Pwm();
			Set_PWM(Motor1,Motor4);
			Voltage=AD_GetVoltage();
			Turn_Off(Pitch,Voltage);
			OLED_ShowSignedNum(1,1,Motor1,4);
			OLED_ShowSignedNum(1,8,Motor4,4);
			
}


//直立环
int Vertical_Out(float Med_Angle,float Real_Angle,float Gyro_y)
{  
   float Err;
	 int PWM_Out;
	 Err=Med_Angle-Real_Angle;    							 
	 PWM_Out=Vertical_KP*Err+Vertical_Kd*Gyro_y;   
	 return PWM_Out*150;
}

//速度环
int Velocity_Out(int Encoder_Left,int Encoder_Right,int Target_Speed)
{  
   static int PWM_Out,Err,Err_Low_Out,Err_Low_Out_Last,Err_Low_Out_S;
	 float a=0.3;
	 Err=((Encoder_Left+Encoder_Right)/2)-Target_Speed;
	 Err_Low_Out=(1-a)*Err+a*Err_Low_Out_Last;
	 Err_Low_Out_Last=Err_Low_Out;
	 Err_Low_Out_S+=Err_Low_Out;
	 if(Err_Low_Out_S>10000)  	Err_Low_Out_S=10000;             
	 if(Err_Low_Out_S<-10000)	  Err_Low_Out_S=-10000;            
	 PWM_Out=Velocity_KP*Err+Velocity_Ki*Err_Low_Out_S;  
	 return PWM_Out;
}

//转向环
int Turn_UP(int Gyro_Z, int RC)
{
	int PWM_Out;
	float turn_kd;
	if(RC==0)turn_kd=Turn_Kd;
	else turn_kd=0;
	PWM_Out=turn_kd*Gyro_Z + Turn_KP*RC;
	return PWM_Out;
}
