#include "SPI.h"

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     SPI 初始化，配置引脚为推挽输出
// 参数说明     void
// 返回参数     void
// 使用示例     SPI_Init();
//-------------------------------------------------------------------------------------------------------------------
void SPI0_Init(void)
{
    gpio_init(OLED_SPI_SCL, GPO, GPIO_HIGH, GPO_PUSH_PULL);
    gpio_init(OLED_SPI_SDA, GPO, GPIO_HIGH, GPO_PUSH_PULL);
    gpio_init(OLED_SPI_RES, GPO, GPIO_HIGH, GPO_PUSH_PULL);
    gpio_init(OLED_SPI_DC,  GPO, GPIO_LOW,  GPO_PUSH_PULL);
    gpio_init(OLED_SPI_CS,  GPO, GPIO_HIGH, GPO_PUSH_PULL);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     软件 SPI 发送一个字节
// 参数说明     Byte    要发送的数据
// 参数说明     cmd     命令/数据选择: OLED_CMD(0) = 命令, OLED_DATA(1) = 数据
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void SPI_SendByte(unsigned char Byte, unsigned char cmd)
{
    unsigned char i;

    gpio_low(OLED_SPI_CS);              // CS 拉低，选中从机

    if (cmd)
        gpio_high(OLED_SPI_DC);         // DC = 1 表示数据
    else
        gpio_low(OLED_SPI_DC);          // DC = 0 表示命令

    for (i = 0; i < 8; i++)
    {
        gpio_low(OLED_SPI_SCL);         // SCL 低
        if (Byte & (0x80 >> i))
            gpio_high(OLED_SPI_SDA);    // MOSI = 1
        else
            gpio_low(OLED_SPI_SDA);     // MOSI = 0
        gpio_high(OLED_SPI_SCL);        // SCL 上升沿锁存数据
    }

    gpio_low(OLED_SPI_DC);              // DC 恢复低
    gpio_high(OLED_SPI_CS);             // CS 拉高，释放从机
}