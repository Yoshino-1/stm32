#include "stm32f10x.h"                  // Device header
#include "ALL_Define.h"

u32 power(u32 x,u32 y)
{
		u32 mul = 1;

		u32 i;
		for( i = 0;i<y;i++)
		{
				mul = mul * x;
		}
		return mul;
}

void My_GPIO_Init(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin,GPIO_My_TypeDef mode,GPIO_My_TypeDef up_down,GPIO_My_TypeDef speed)
{
	GPIO_InitTypeDef  GPIO_InitStructure;
   
	RCC_APB2PeriphClockCmd(power(2,((uint32_t)GPIOx-(uint32_t)GPIOA)/0x0400+2), ENABLE);
 
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin;        
 
	if(mode==GPIO_AD_IN) 
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN; 
	if(mode==GPIO_FK_IN && up_down==GPIO_P_NO) 
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; 
	if(mode==GPIO_FK_IN && up_down==GPIO_P_DOWN)
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;  
	if(mode==GPIO_FK_IN && up_down==GPIO_P_UP)
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  
	if(mode==GPIO_KL_OUT)
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
	if(mode==GPIO_TW_OUT)
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	if(mode==GPIO_KL_AF_OUT)
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_OD;
	if(mode==GPIO_TW_AF_OUT)		
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;

 	if(speed==GPIO_2MHz)
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; 
	if(speed==GPIO_25MHz)
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_10MHz;
	if(speed==GPIO_50MHz)
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;               

  GPIO_Init(GPIOx, &GPIO_InitStructure);         	
}

void MPU6050_IIC_IO_Init(void)
{
  My_GPIO_Init(MPU6050_IIC_GPIO,MPU6050_IIC_SCL_Pin|MPU6050_IIC_SDA_Pin,GPIO_TW_OUT,GPIO_P_NO,GPIO_50MHz);//推挽输出 不拉 50m
 
	MPU6050_IIC_SCL=1;
	MPU6050_IIC_SDA=1;
}

void MPU6050_IIC_SDA_IO_OUT(void)
{
	My_GPIO_Init(MPU6050_IIC_GPIO,MPU6050_IIC_SDA_Pin,GPIO_TW_OUT,GPIO_P_NO,GPIO_50MHz);//推挽输出 不拉 50m
}

void MPU6050_IIC_SDA_IO_IN(void)
{
	My_GPIO_Init(MPU6050_IIC_GPIO,MPU6050_IIC_SDA_Pin,GPIO_FK_IN,GPIO_P_UP,GPIO_50MHz);//浮空输入 上拉 50m
}
//产生MPU6050_IIC起始信号
void MPU6050_IIC_Start(void)
{
	  MPU6050_IIC_SDA_IO_OUT();
		MPU6050_IIC_SDA=1;	  	  
		MPU6050_IIC_SCL=1;
		MPU6050_IIC_delay_4us();
		MPU6050_IIC_SDA=0; 
		MPU6050_IIC_delay_4us();
		MPU6050_IIC_SCL=0; 
}	  
//产生MPU6050_IIC停止信号
void MPU6050_IIC_Stop(void)
{
	  MPU6050_IIC_SDA_IO_OUT();
		MPU6050_IIC_SCL=0;
		MPU6050_IIC_SDA=0;   
		MPU6050_IIC_delay_4us();
		MPU6050_IIC_SCL=1; 
		MPU6050_IIC_delay_4us(); 
		MPU6050_IIC_SDA=1;   
		MPU6050_IIC_delay_4us();  					   	
	}
//等待应答信号到来
//返回值：1，接收应答失败
//        0，接收应答成功
u8 MPU6050_IIC_Read_Ack(void)
{
		u8 ucErrTime=0;
	  MPU6050_IIC_SDA_IO_IN();
		MPU6050_IIC_SDA=1;
	  MPU6050_IIC_delay_4us();	   
		MPU6050_IIC_SCL=1;
	  MPU6050_IIC_delay_4us();	 
		while(MPU6050_IIC_SDA_IN)
		{
			ucErrTime++;
			if(ucErrTime>250)
			{
				MPU6050_IIC_Stop();
				return 1;
			}
		}
		MPU6050_IIC_SCL=0; 	   
		return 0;  
} 
//发送ACK应答
void MPU6050_IIC_Send_Ack(u8 ack)
{
		MPU6050_IIC_SDA_IO_OUT();
		MPU6050_IIC_SCL=0;
		MPU6050_IIC_SDA=ack;
		MPU6050_IIC_delay_4us();
		MPU6050_IIC_SCL=1;
		MPU6050_IIC_delay_4us();
		MPU6050_IIC_SCL=0;
}				 				     
//MPU6050_IIC发送一个字节
//返回从机有无应答
//1，有应答
//0，无应答			  
void MPU6050_IIC_Send_Byte(u8 txd)
{                        
    u8 t;
	  MPU6050_IIC_SDA_IO_OUT();	
    MPU6050_IIC_SCL=0; 
    for(t=0;t<8;t++)
    {              
			if((txd&0x80)>>7)
				MPU6050_IIC_SDA=1;
			else
				MPU6050_IIC_SDA=0;
			txd<<=1; 	  
			MPU6050_IIC_delay_4us();    
			MPU6050_IIC_SCL=1;
			MPU6050_IIC_delay_4us(); 
			MPU6050_IIC_SCL=0;	
			MPU6050_IIC_delay_4us();
    }
    MPU6050_IIC_Read_Ack();		
} 	    
//读1个字节，ack=1时，发送ACK，ack=0，发送nACK   
u8 MPU6050_IIC_Read_Byte(u8 ack)
{
		unsigned char i,receive=0;
		MPU6050_IIC_SDA_IO_IN();
		for(i=0;i<8;i++ )
		{
			MPU6050_IIC_SCL=0; 
			MPU6050_IIC_delay_4us();
			MPU6050_IIC_SCL=1;
			receive<<=1;
			if(MPU6050_IIC_SDA_IN)receive++;   
			MPU6050_IIC_delay_4us(); 
		}					 
		MPU6050_IIC_SCL=0;    
		MPU6050_IIC_delay_4us();
		MPU6050_IIC_Send_Ack(ack);
		return receive;
}


