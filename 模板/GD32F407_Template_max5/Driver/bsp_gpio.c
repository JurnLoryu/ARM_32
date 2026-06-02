/*!
    \file    bsp_gpio.c
    \brief   GPIO (LED) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_gpio.h"

/*!
    \brief      configure the LED GPIO and example input/AF pins
*/
void GPIO_config(void)
{
    /* Enable clock */
    rcu_periph_clock_enable(LED_GPIO_CLK);

    /* LED pin: push-pull output, 2MHz */
    gpio_mode_set(LED_GPIO_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_GPIO_PIN);
    gpio_output_options_set(LED_GPIO_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_2MHZ, LED_GPIO_PIN);

    /* Example: floating input */
    // rcu_periph_clock_enable(RCU_GPIOA);
    // gpio_mode_set(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO_PIN_0);

    /* Example: alternate function (AF) */
    // gpio_af_set(GPIOA, GPIO_AF_7, GPIO_PIN_9);   // USART0_TX
    // gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_9);
    // gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
}
