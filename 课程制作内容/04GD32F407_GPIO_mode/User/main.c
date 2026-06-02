
#include "gd32f4xx.h"
#include "systick.h"
#include <stdio.h>
#include "main.h"

/*
    天空星扩展板 V1.0 流水灯
    LED1~LED8 = PD8~PD15，高电平亮
    LED 总开关 LED_SW = PC6，低电平打开（PNP），不拉低则 8 个 LED 全灭
*/

#define LED_SPEED_MS   100   // 每个灯停留时间(ms)

int main(void)
{
    uint8_t i;

    // 系统滴答时钟初始化（delay_1ms 依赖它）
    systick_config();

    // 1. 开 GPIOC、GPIOD 时钟
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);

    // 2. PC6 = LED 总开关，推挽输出，拉低打开总电源
    gpio_mode_set(GPIOC, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_6);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
    gpio_bit_reset(GPIOC, GPIO_PIN_6);   // 总开关 ON

    // 3. PD8~PD15 = LED1~LED8，推挽输出，先全部置低（熄灭）
    gpio_mode_set(GPIOD, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE,
                  GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 |
                  GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,
                  GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 |
                  GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);
    gpio_bit_reset(GPIOD,
                  GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 |
                  GPIO_PIN_12 | GPIO_PIN_13 | GPIO_PIN_14 | GPIO_PIN_15);

    while(1) {
        // 正向流水：LED1 -> LED8 (PD8 -> PD15)
        for(i = 0; i < 8; i++) {
            gpio_bit_set(GPIOD, (uint32_t)(GPIO_PIN_8 << i));   // 点亮当前灯
            delay_1ms(LED_SPEED_MS);
            gpio_bit_reset(GPIOD, (uint32_t)(GPIO_PIN_8 << i)); // 熄灭当前灯
        }
        // 反向流水：LED7 -> LED2 (PD14 -> PD9)，端点不重复
        for(i = 6; i >= 1; i--) {
            gpio_bit_set(GPIOD, (uint32_t)(GPIO_PIN_8 << i));
            delay_1ms(LED_SPEED_MS);
            gpio_bit_reset(GPIOD, (uint32_t)(GPIO_PIN_8 << i));
        }
    }
}
