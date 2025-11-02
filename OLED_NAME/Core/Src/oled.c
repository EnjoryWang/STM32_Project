#include"oled.h"
#include"chinese_font.h"

extern SPI_HandleTypeDef hspi1;

uint8_t OLED_GRAM[128][8]; //OLED显存
void OLED_Write_Cmd(uint8_t cmd)
{
    // uint8_t buf[2]={OLED_CMD,cmd};
    // HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDRESS, buf, 2, 100);//命令
    OLED_DC_Clr();
	 OLED_CS_Clr();
	 HAL_SPI_Transmit(&hspi1,&cmd,1,100); //需根据实际情况修改 
	 OLED_CS_Set();
	 OLED_DC_Set();   
}
void OLED_Write_Data(uint8_t data)
{
    OLED_DC_Set();  
	 OLED_CS_Clr();
	 HAL_SPI_Transmit(&hspi1,&data,1,100); //需根据实际情况修改 
	 OLED_CS_Set();
	 OLED_DC_Set(); 
    // uint8_t buf[2]={OLED_DATA,data};
    // HAL_I2C_Master_Transmit(&hi2c1, OLED_ADDRESS, buf, 2, 100);//数据
}
void OLED_Init(void)
{
    HAL_Delay(100);                     //延时等待OLED电源稳定
    OLED_RES_Clr();
	HAL_Delay(200);
	OLED_RES_Set();
    OLED_Write_Cmd(0xAE);               //关闭显示
    OLED_Write_Cmd(0x20);               //设置内存地址模式
    OLED_Write_Cmd(0x10);               //00,水平寻址模式;01,垂直寻址模式;10,页寻址模式 (RESET);11,无效
    OLED_Write_Cmd(0xB0);               //设置页地址（0~7）
    OLED_Write_Cmd(0xC8);               //设置COM输出扫描方向:0xc0正常;0xc8反向
    OLED_Write_Cmd(0x00);               //---set low column address
    OLED_Write_Cmd(0x10);               //---set high column address
    OLED_Write_Cmd(0x40);               //--set start line address
    OLED_Write_Cmd(0x81);               //--set contrast control register
    OLED_Write_Cmd(0xFF);               //亮度调节 0x00~0xff
    OLED_Write_Cmd(0xA1);               //设置段重新映射:0xa0正常;0xa1反向
    OLED_Write_Cmd(0xA6);               //设置显示方式:0xa6正常;0xa7反相显示
    OLED_Write_Cmd(0xA8);               //--set multiplex ratio(1 to 64)
    OLED_Write_Cmd(0x3F);               //
    OLED_Write_Cmd(0xA4);               //0xa4,全屏点亮;0xa5,全屏不点亮
    OLED_Write_Cmd(0xD3);               //-set display offset
    OLED_Write_Cmd(0x00);               //-not offset
    OLED_Write_Cmd(0xD5);               //--set display clock divide ratio/oscillator frequency
    OLED_Write_Cmd(0xF0);               //--set divide ratio
    OLED_Write_Cmd(0xD9);               //--set pre-charge period
    OLED_Write_Cmd(0x22);               //
    OLED_Write_Cmd(0xDA);               //--set com pins hardware configuration
    OLED_Write_Cmd(0x12);
    OLED_Write_Cmd(0xDB);               //--set vcomh
    OLED_Write_Cmd(0x20);               //0x20,0.77xVcc
    OLED_Write_Cmd(0x8D);               //--set DC-DC enable   
    OLED_Write_Cmd(0x14);               //
    OLED_Write_Cmd(0xAF);               //开启显示

    OLED_Clear();                       //清屏*/
    OLED_Refresh();                     //更新显示
}

void OLED_Clear(void)
{
    uint8_t i,j;
    for(j=0;j<8;j++) //页循环
    {
        for(i=0;i<128;i++) //列循环
        {
            OLED_GRAM[i][j]=0x00; //清除所有数据
        }
    }
}

/// @brief 
/// @param x 
/// @param y 
/// @return 
void OLED_SetPos(uint8_t x, uint8_t y)
{
    OLED_Write_Cmd(0xB0+y);                    //设置页地址（0~7）
    OLED_Write_Cmd(((x&0xF0)>>4)|0x00);       //设置显示位置—列低地址
    OLED_Write_Cmd((x&0x0F)|0x10);             //设置显示位置—列高地址
}
void OLED_Refresh(void)
{
for(int page=0;page<8;page++)
  {OLED_SetPos(0,page);
   for(int col=0;col<128;col++)
     {OLED_Write_Data(OLED_GRAM[col][page]);}
  }
}
void OLED_ShowChinese(uint8_t x, uint8_t y, uint8_t index)
{
    uint8_t i,j;
    const uint8_t *ptr=Chinese_Font[index];
    for(i=0;i<16;i++){
        for(j=0;j<2;j++){
            if((x+i)<128&&((y+j)<8)){
                OLED_GRAM[x+i][y+j]=ptr[i*2+j];
            }
        }
    }
}
