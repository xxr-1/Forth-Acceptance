#include <STC32G.H>
#include "zf_common_headfile.h"
#include "Time.h"
volatile unsigned char Time_sign=0;
uint32 time_count = 0;

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     TIM0 PIT 中断回调函数，每1ms触发一次
// 参数说明     void
// 返回参数     void
// 备注信息     由 isr.c 中的 TM0_IRQHandler 调用
//-------------------------------------------------------------------------------------------------------------------
static void Time_IRQHandler(void)
{
    time_count++;
	if(time_count>=3000)
	{
		time_count=0;
		Time_sign=1-Time_sign;
		
	}
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     Time 模块初始化，配置 1ms 周期定时器
// 参数说明     void
// 返回参数     void
// 使用示例     Time_Init();
// 备注信息     使用 TIM0 作为 PIT，周期 1ms，中断回调赋值给 tim0_irq_handler
//-------------------------------------------------------------------------------------------------------------------
void Time_Init(void)
{
    pit_ms_init(TIM0_PIT, 1);               // 初始化 TIM0 作为 PIT，周期 1ms
    tim0_irq_handler = Time_IRQHandler;     // 注册中断回调
}