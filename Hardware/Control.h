#ifndef __CONTROL_H
#define __CONTROL_H

void Control(void);
int Vertical_Out(float Med_Angle,float Real_Angle,float Gyro);
int Velocity_Out(int Encoder_Left,int Encoder_Right,int Target_Speed);
int Turn_UP(int Gyro_Z, int RC);

#endif
