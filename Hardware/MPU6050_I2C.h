#ifndef __MPU6050_I2C_H
#define __MPU6050_I2C_H


//如果移植程序时只要改一下地方就行了
#define MPU6050_IIC_GPIO                   GPIOB
#define MPU6050_IIC_SCL_Pin                GPIO_Pin_6	         //PB10
#define MPU6050_IIC_SDA_Pin                GPIO_Pin_7	         //PB11

#define	MPU6050_IIC_SCL                    PBout(6)
#define	MPU6050_IIC_SDA                    PBout(7)  
#define	MPU6050_IIC_SDA_IN                 PBin(7)              //读数据端口
#define MPU6050_IIC_delay_4us()            Delay_us(4)


typedef enum
{ 
		GPIO_FK_IN=0,
		GPIO_AD_IN=1,

		GPIO_KL_OUT=2,
		GPIO_KL_AF_OUT=3,
		GPIO_TW_OUT=4,
		GPIO_TW_AF_OUT=5,

	  GPIO_P_NO=6,
		GPIO_P_UP=7,
		GPIO_P_DOWN=8,

		GPIO_2MHz=9,
		GPIO_10MHz=10,
		GPIO_25MHz=11,
		GPIO_50MHz=12,
		GPIO_100MHz=13
}GPIO_My_TypeDef;

//MPU6050_IIC所有操作函数
void MPU6050_IIC_IO_Init(void);               //初始化MPU6050_IIC的IO口	
void MPU6050_IIC_SDA_IO_OUT(void);    
void MPU6050_IIC_SDA_IO_IN(void);
void MPU6050_IIC_Start(void);				          //发送MPU6050_IIC开始信号
void MPU6050_IIC_Stop(void);	  			        //发送MPU6050_IIC停止信号
void MPU6050_IIC_Send_Byte(u8 txd);			      //MPU6050_IIC发送一个字节
u8   MPU6050_IIC_Read_Byte(u8 ack);           //MPU6050_IIC读取一个字节
u8   MPU6050_IIC_Read_Ack(void); 				      //MPU6050_IIC等待ACK信号
void MPU6050_IIC_Send_Ack(u8 ack);					  //MPU6050_IIC发送ACK信号

u32 power(u32 x,u32 y);
void My_GPIO_Init(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin,GPIO_My_TypeDef mode,GPIO_My_TypeDef up_down,GPIO_My_TypeDef speed);

#endif
