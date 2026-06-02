/*!
    \file    bsp_can.c
    \brief   CAN driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_can.h"

/*!
    \brief      configure CAN0 in normal mode with an accept-all filter
*/
void CAN_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_CAN0);
    rcu_periph_clock_enable(RCU_GPIOB);

    /* CAN0 pins: RX(PB8), TX(PB9) */
    gpio_af_set(GPIOB, GPIO_AF_9, GPIO_PIN_8 | GPIO_PIN_9);
    gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_8 | GPIO_PIN_9);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8 | GPIO_PIN_9);

    /* CAN0 parameter config */
    can_deinit(CAN0);

    /* CAN baudrate = APB1_CLK / (prescaler * (BS1 + BS2 + 1))
       42MHz / (6 * (5 + 2 + 1)) = 875kbps (approx 1Mbps) */
    can_parameter_struct can_initpara;
    can_initpara.time_triggered = DISABLE;
    can_initpara.auto_bus_off_recovery = ENABLE;
    can_initpara.auto_retrans = ENABLE;
    can_initpara.auto_wake_up = DISABLE;
    can_initpara.rec_fifo_overwrite = DISABLE;
    can_initpara.trans_fifo_order = DISABLE;
    can_initpara.working_mode = CAN_NORMAL_MODE;
    can_initpara.resync_jump_width = CAN_BT_SJW_1TQ;
    can_initpara.time_segment_1 = CAN_BT_BS1_5TQ;
    can_initpara.time_segment_2 = CAN_BT_BS2_2TQ;
    can_initpara.prescaler = 6;
    can_init(CAN0, &can_initpara);

    /* CAN filter config - accept all */
    can_filter_parameter_struct can_filter;
    can_filter.filter_number = 0;
    can_filter.filter_mode = CAN_FILTERMODE_MASK;
    can_filter.filter_bits = CAN_FILTERBITS_32BIT;
    can_filter.filter_list_high = 0x0000;
    can_filter.filter_list_low = 0x0000;
    can_filter.filter_mask_high = 0x0000;
    can_filter.filter_mask_low = 0x0000;
    can_filter.filter_fifo_number = CAN_FIFO0;
    can_filter.filter_enable = ENABLE;
    can_filter_init(&can_filter);

    /* Enable CAN0 RX interrupt */
    // can_interrupt_enable(CAN0, CAN_INT_RFNE0);
    // nvic_irq_enable(CAN0_RX0_IRQn, 2, 0);
}
