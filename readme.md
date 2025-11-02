# LED
create profiles main.c
using PA0 ;Using TIM2,for task 1
## Task 1
LED light breath control,initial GPIO TIM2
Define a,TIM
```c
TIM_HandleTypeDef htim2
unit16_ t a=0
unit8_t dir=1
```c
HAL_Init();
SystemClock_Config();
MX_GPIO_Init();
MX_TIM2_Init();
```
Initial TIM2 PWM
>HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1)
Need Duty Cycle to set timeout
>__HAL_TIM_SET_COMPARE(&htimx,TIM_CHANNEL_1,a);//表示设置的ccr值
>TIM2->ARR=999//直接操作寄存器
Set Duty Circle
>_HAl_TIME_SET_COMPARE(&htim2,TIM_CHANNEL_1,a);
attention:uint_t a=0(a=0 to arr)
## UART
Using UART1 for feature
>UART_HandleTypeDef huart1用来配置外设数据，HAL的核心结构体
使用USART1来接收数据
>DMA_HandleTypeDef hdma_usart1_rx
## OLED
指南：【CSDN】(https://blog.csdn.net/weixin_46105931/article/details/120786031)
由于使用了spi（因为买错了）所以还需要初始化三个GPIO
```c
#define OLED_RES_Clr() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_RESET)//RES
#define OLED_RES_Set() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_0,GPIO_PIN_SET)
 
#define OLED_DC_Clr() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_RESET)//DC
#define OLED_DC_Set() HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET)
 		     
#define OLED_CS_Clr()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,GPIO_PIN_RESET)//CS
#define OLED_CS_Set()  HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,GPIO_PIN_SET)
```
>放在oled.h中，对应高低电平写程序
