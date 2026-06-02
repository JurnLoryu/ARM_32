
#include "gd32f4xx.h"
#include "systick.h"
#include "main.h"

void GPIO_config(void)
{
    rcu_periph_clock_enable(RCU_GPIOB);
    gpio_mode_set(GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO_PIN_2);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, GPIO_PIN_2);
}

int main(void)
{
    systick_config();
    GPIO_config();
    while(1) {
        gpio_bit_set(GPIOB, GPIO_PIN_2);
        delay_1ms(1000);
        gpio_bit_reset(GPIOB, GPIO_PIN_2);
        delay_1ms(1000);
    }
}
