
#include "gd32f4xx.h"
#include "systick.h"
#include <stdio.h>
#include "main.h"


int main(void)
{
	//系统滴答时钟初始化
	systick_config();
	
	//配置PB2的GPIO模式
	//1.打开时钟
	rcu_periph_clock_enable(RCU_GPIOB);
	//2.配置引脚模式
	gpio_mode_set(GPIOB,GPIO_MODE_OUTPUT,GPIO_PUPD_NONE,GPIO_PIN_2);
	//3.输出模式配置
	gpio_output_options_set(GPIOB,GPIO_OTYPE_PP,GPIO_OSPEED_2MHZ,GPIO_PIN_2);
	while(1) {
		//PB2输出高电平
		gpio_bit_set(GPIOB,GPIO_PIN_2);
		//睡1s
		delay_1ms(1000);
		//PB2输出低电平
		gpio_bit_reset(GPIOB,GPIO_PIN_2);
		//睡1s
		delay_1ms(1000);
	}
}
