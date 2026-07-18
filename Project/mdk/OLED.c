#include "OLED.h"
#include "OLED_font.h"
#include "SPI.h"

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 发送一个字节（SPI 封装）
// 参数说明     Byte    要发送的数据
// 参数说明     cmd     命令/数据选择: OLED_CMD(0) = 命令, OLED_DATA(1) = 数据
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_SendByte(unsigned char Byte, unsigned char cmd)
{
    SPI_SendByte(Byte, cmd);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 设置光标位置
// 参数说明     Line    行号 (1~8)
// 参数说明     Column  列号 (1~128)
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_SetCursor(unsigned char Line, unsigned char Column)
{
    OLED_SendByte(0xB0 | (Line & 0x07), OLED_CMD);
    OLED_SendByte(0x10 | ((Column >> 4) & 0x0F), OLED_CMD);
    OLED_SendByte(Column & 0x0F, OLED_CMD);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 显示一个点
// 参数说明     y   纵坐标 (1~64)
// 参数说明     x   横坐标 (1~128)
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_ShowDot(unsigned char y, unsigned char x)
{
    unsigned char y_1, y_2;
    y_1 = (y - 1) / 8;
    y_2 = (y - 1) % 8;
    OLED_SetCursor(y_1, (unsigned char)(x - 1));
    OLED_SendByte(0x01 << y_2, OLED_DATA);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 清除一个点
// 参数说明     y   纵坐标 (1~64)
// 参数说明     x   横坐标 (1~128)
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_DotClear(unsigned char y, unsigned char x)
{
    unsigned char y_1;
    y_1 = (y - 1) / 8;
    OLED_SetCursor(y_1, x - 1);
    OLED_SendByte(0, OLED_DATA);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 显示一个 6x8 字符
// 参数说明     Line    行号 (1~8)
// 参数说明     Column  列号 (1~21)
// 参数说明     Char    要显示的 ASCII 字符
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_ShowChar(unsigned char Line, unsigned char Column, unsigned char Char)
{
    unsigned char i;
    OLED_SetCursor(Line - 1, (Column - 1) * 6);
    for (i = 0; i < 6; i++)
    {
        OLED_SendByte(asc2_0806[Char - ' '][i], OLED_DATA);
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 显示字符串
// 参数说明     Line    行号 (1~8)
// 参数说明     Column  起始列号 (1~21)
// 参数说明     String  字符串指针
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_ShowString(unsigned char Line, unsigned char Column, char *String)
{
    unsigned char i;
    for (i = 0; String[i] != '\0' && i <= 20 - Column + 1; i++)
    {
        OLED_ShowChar(Line, Column + i, String[i]);
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 显示长字符串 (支持自动换行)
// 参数说明     Line    起始行号 (1~8)
// 参数说明     Column  起始列号 (1~21)
// 参数说明     String  字符串指针
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_ShowLongString(unsigned char Line, unsigned char Column, char *String)
{
    unsigned char i;
    for (i = 0; String[i] != '\0'; i++)
    {
        if (i == 0)
        {
            OLED_ShowString(Line, Column, String);
        }
        else if (i == 21)
        {
            OLED_ShowString(Line + 1, 1, String + 21);
        }
        else if (i == 42)
        {
            OLED_ShowString(Line + 2, 1, String + 42);
        }
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     计算 x 的 y 次方
// 参数说明     x   底数
// 参数说明     y   指数
// 返回参数     long 计算结果
//-------------------------------------------------------------------------------------------------------------------
long OLED_Pow(unsigned char x, unsigned char y)
{
    unsigned char i;
    long Num = 1;
    for (i = 0; i < y; i++)
    {
        Num *= x;
    }
    return Num;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 显示无符号整数
// 参数说明     Line    行号 (1~8)
// 参数说明     Column  起始列号 (1~21)
// 参数说明     Num     要显示的数值
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_ShowUnsignedNum(unsigned char Line, unsigned char Column, int Num)
{
    unsigned char Long = 0;
    unsigned char i;
    if (Num == 0)
        Long = 1;
    else
    {
        while (OLED_Pow(10, Long) <= Num)
        {
            Long++;
        }
    }
    for (i = 0; i < Long; i++)
    {
        OLED_ShowChar(Line, Column + i, Num / OLED_Pow(10, Long - i - 1) % 10 + '0');
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 显示有符号整数 (带 ± 号)
// 参数说明     Line    行号 (1~8)
// 参数说明     Column  起始列号 (1~21)
// 参数说明     Num     要显示的数值
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_ShowNum(unsigned char Line, unsigned char Column, int Num)
{
    unsigned char Long = 0;
    unsigned char i;
    unsigned char Num_sign = 1;
    if (Num < 0)
    {
        Num = -Num;
        Num_sign = 0;
    }
    if (Num == 0)
        Long = 1;
    else
    {
        while (OLED_Pow(10, Long) <= Num)
        {
            Long++;
        }
    }
    if (Num_sign == 0)
        OLED_ShowChar(Line, Column, '-');
    else
        OLED_ShowChar(Line, Column, '+');
    for (i = 0; i < Long; i++)
    {
        OLED_ShowChar(Line, Column + i + 1, Num / OLED_Pow(10, Long - i - 1) % 10 + '0');
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 显示浮点数
// 参数说明     Line      行号 (1~8)
// 参数说明     Column    起始列号 (1~21)
// 参数说明     Float     要显示的浮点数
// 参数说明     Length1   整数部分位数
// 参数说明     Length2   小数部分位数
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_ShowFloat(unsigned char Line, unsigned char Column, float Float, unsigned char Length1, unsigned char Length2)
{
    unsigned char Float_Sign = 1;
    int Float_f;
    int Float_i;
    if (Float < 0)
    {
        Float = -Float;
        Float_Sign = 0;
    }
    Float_i = (int)Float;
    Float_f = (Float - Float_i) * OLED_Pow(10, Length2) + 0.5f;
    if (Float_f >= OLED_Pow(10, Length2))
    {
        Float_i += 1;
        Float_f -= OLED_Pow(10, Length2);
    }
    if (Float_Sign == 0)
        OLED_ShowChar(Line, Column, '-');
    else
        OLED_ShowChar(Line, Column, '+');

    OLED_ShowUnsignedNum(Line, Column + 1, Float_i);
    OLED_ShowChar(Line, Column + 1 + Length1, '.');
    OLED_ShowUnsignedNum(Line, Column + 2 + Length1, Float_f);
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 清屏
// 参数说明     void
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_Clear(void)
{
    unsigned char i, j;
    for (i = 0; i < 8; i++)
    {
        OLED_SetCursor(i, 0);
        for (j = 0; j < 128; j++)
        {
            SPI_SendByte(0x00, OLED_DATA);
        }
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 全屏刷新 (清屏重绘，由应用层填充显示逻辑)
// 参数说明     void
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_RefreshAll(void)
{
    OLED_Clear();
    // 用户在此处添加需要刷新的显示内容
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     OLED 初始化 (SSD1306 软件 SPI)
// 参数说明     void
// 返回参数     void
//-------------------------------------------------------------------------------------------------------------------
void OLED_Init(void)
{
    SPI0_Init();     // 先初始化 GPIO 为推挽输出

    // 硬件复位 SSD1306
    gpio_low(OLED_SPI_RES);
    system_delay_ms(10);
    gpio_high(OLED_SPI_RES);

    // SSD1306 初始化序列
    SPI_SendByte(0xAE, OLED_CMD);   // display off
    SPI_SendByte(0x00, OLED_CMD);   // set low column
    SPI_SendByte(0x10, OLED_CMD);   // set high column
    SPI_SendByte(0x40, OLED_CMD);   // set start line
    SPI_SendByte(0x81, OLED_CMD);   // set contrast
    SPI_SendByte(0xCF, OLED_CMD);   // contrast value
    SPI_SendByte(0xA1, OLED_CMD);   // segment remap
    SPI_SendByte(0xC8, OLED_CMD);   // COM scan direction
    SPI_SendByte(0xA6, OLED_CMD);   // normal display
    SPI_SendByte(0xA8, OLED_CMD);   // multiplex
    SPI_SendByte(0x3F, OLED_CMD);   // duty = 1/64
    SPI_SendByte(0xD3, OLED_CMD);   // display offset
    SPI_SendByte(0x00, OLED_CMD);   // no offset
    SPI_SendByte(0xD5, OLED_CMD);   // osc divide
    SPI_SendByte(0x80, OLED_CMD);
    SPI_SendByte(0xD9, OLED_CMD);   // pre-charge
    SPI_SendByte(0xF1, OLED_CMD);
    SPI_SendByte(0xDA, OLED_CMD);   // COM pins
    SPI_SendByte(0x12, OLED_CMD);
    SPI_SendByte(0xDB, OLED_CMD);   // VCOMH
    SPI_SendByte(0x40, OLED_CMD);
    SPI_SendByte(0x20, OLED_CMD);   // addressing mode
    SPI_SendByte(0x02, OLED_CMD);
    SPI_SendByte(0x8D, OLED_CMD);   // charge pump
    SPI_SendByte(0x14, OLED_CMD);
    SPI_SendByte(0xA4, OLED_CMD);   // display all on resume
    SPI_SendByte(0xA6, OLED_CMD);   // normal display
    OLED_Clear();
    SPI_SendByte(0xAF, OLED_CMD);   // display ON
}