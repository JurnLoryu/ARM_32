/*!
    \file    bsp_exti.c
    \brief   EXTI (external interrupt) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_exti.h"

/*!
    \brief      enable SYSCFG and show EXTI line configuration examples
*/
void EXTI_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_SYSCFG);

    /* Example: PA0 falling edge trigger */
    // rcu_periph_clock_enable(RCU_GPIOA);
    // gpio_mode_set(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, GPIO_PIN_0);
    // syscfg_exti_line_config(EXTI_SOURCE_GPIOA, EXTI_SOURCE_PIN0);
    // exti_init(EXTI_0, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
    // exti_interrupt_flag_clear(EXTI_0);
    // nvic_irq_enable(EXTI0_IRQn, 2, 0);

    /* Example: PB1 rising edge trigger */
    // syscfg_exti_line_config(EXTI_SOURCE_GPIOB, EXTI_SOURCE_PIN1);
    // exti_init(EXTI_1, EXTI_INTERRUPT, EXTI_TRIG_RISING);
    // exti_interrupt_flag_clear(EXTI_1);
    // nvic_irq_enable(EXTI1_IRQn, 2, 0);
}
