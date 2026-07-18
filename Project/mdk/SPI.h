#ifndef __SPI_H
#define __SPI_H
#include "zf_common_headfile.h"

// OLED 软件 SPI 引脚定义 (使用逐飞库 gpio_pin_enum)
#define OLED_SPI_SCL    IO_P17
#define OLED_SPI_SDA    IO_P16
#define OLED_SPI_RES    IO_P15
#define OLED_SPI_DC     IO_P14
#define OLED_SPI_CS     IO_P13

#define OLED_DATA   1
#define OLED_CMD    0

void SPI_SendByte(unsigned char Byte, unsigned char cmd);
void SPI0_Init(void);

#endif