/*!
    \file    bsp_timer.c
    \brief   TIMER driver (PWM / basic / input-capture examples)

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_timer.h"

/*!
    \brief      configure TIMER0 (PWM), TIMER1 (basic) and TIMER2 (capture)
*/
void TIMER_config(void)
{
    /* ---- TIMER0: PWM output example ---- */
    rcu_periph_clock_enable(RCU_TIMER0);
    rcu_periph_clock_enable(RCU_GPIOA);

    /* PA8 as TIMER0 CH0 output */
    gpio_af_set(GPIOA, GPIO_AF_1, GPIO_PIN_8);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);

    timer_deinit(TIMER0);
    timer_parameter_struct timer_initpara;
    timer_initpara.prescaler         = 16799;    // 168MHz / 16800 = 10kHz
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 9999;     // 10kHz / 10000 = 1Hz
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER0, &timer_initpara);

    /* PWM channel config */
    timer_oc_parameter_struct timer_ocintpara;
    timer_ocintpara.outputstate  = TIMER_CCX_ENABLE;
    timer_ocintpara.outputnstate = TIMER_CCXN_DISABLE;
    timer_ocintpara.ocpolarity   = TIMER_OC_POLARITY_HIGH;
    timer_ocintpara.ocnpolarity  = TIMER_OCN_POLARITY_HIGH;
    timer_ocintpara.ocidlestate  = TIMER_OC_IDLE_STATE_LOW;
    timer_ocintpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;
    timer_channel_output_config(TIMER0, TIMER_CH_0, &timer_ocintpara);

    timer_channel_output_pulse_value_config(TIMER0, TIMER_CH_0, 5000);   // 50% duty
    timer_channel_output_mode_config(TIMER0, TIMER_CH_0, TIMER_OC_MODE_PWM0);
    timer_channel_output_shadow_config(TIMER0, TIMER_CH_0, TIMER_OC_SHADOW_DISABLE);

    timer_primary_output_config(TIMER0, ENABLE);
    timer_auto_reload_shadow_enable(TIMER0);
    // timer_enable(TIMER0);

    /* ---- TIMER1: Basic timer / interrupt example ---- */
    rcu_periph_clock_enable(RCU_TIMER1);
    timer_deinit(TIMER1);
    timer_initpara.prescaler         = 16799;
    timer_initpara.alignedmode       = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection  = TIMER_COUNTER_UP;
    timer_initpara.period            = 9999;
    timer_initpara.clockdivision     = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(TIMER1, &timer_initpara);

    /* Enable TIMER1 update interrupt */
    // timer_interrupt_enable(TIMER1, TIMER_INT_UP);
    // nvic_irq_enable(TIMER1_IRQn, 2, 0);
    // timer_enable(TIMER1);

    /* ---- TIMER2: Input capture example ---- */
    rcu_periph_clock_enable(RCU_TIMER2);
    // ... configure input capture on CH0 (PA6) if needed
}
