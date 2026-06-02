/*!
    \file    bsp_usart.c
    \brief   USART (debug / printf) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_usart.h"

/* ===== Shared receive buffer ===== */
uint8_t g_rx_buffer[256];
volatile uint16_t g_rx_count = 0;

/*!
    \brief      retarget the C library printf function to the debug USART
*/
int fputc(int ch, FILE *f)
{
    usart_data_transmit(DEBUG_USART, (uint8_t)ch);
    while(RESET == usart_flag_get(DEBUG_USART, USART_FLAG_TBE));
    return ch;
}

/*!
    \brief      configure the debug USART (115200-8-N-1)
*/
void USART_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(DEBUG_USART_CLK);
    rcu_periph_clock_enable(RCU_GPIOA);

    /* Configure USART TX/RX pins as AF */
    gpio_af_set(DEBUG_USART_TX_PORT, GPIO_AF_7, DEBUG_USART_TX_PIN);
    gpio_mode_set(DEBUG_USART_TX_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, DEBUG_USART_TX_PIN);
    gpio_output_options_set(DEBUG_USART_TX_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, DEBUG_USART_TX_PIN);

    gpio_af_set(DEBUG_USART_RX_PORT, GPIO_AF_7, DEBUG_USART_RX_PIN);
    gpio_mode_set(DEBUG_USART_RX_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, DEBUG_USART_RX_PIN);
    gpio_output_options_set(DEBUG_USART_RX_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, DEBUG_USART_RX_PIN);

    /* USART parameter config */
    usart_deinit(DEBUG_USART);
    usart_baudrate_set(DEBUG_USART, DEBUG_USART_BAUDRATE);
    usart_word_length_set(DEBUG_USART, USART_WL_8BIT);
    usart_stop_bit_set(DEBUG_USART, USART_STB_1BIT);
    usart_parity_config(DEBUG_USART, USART_PM_NONE);
    usart_hardware_flow_rts_config(DEBUG_USART, USART_RTS_DISABLE);
    usart_hardware_flow_cts_config(DEBUG_USART, USART_CTS_DISABLE);
    usart_receive_config(DEBUG_USART, USART_RECEIVE_ENABLE);
    usart_transmit_config(DEBUG_USART, USART_TRANSMIT_ENABLE);
    usart_enable(DEBUG_USART);

    /* Enable USART0 RX interrupt */
    // usart_interrupt_enable(DEBUG_USART, USART_INT_RBNE);
    // nvic_irq_enable(USART0_IRQn, 2, 0);
}
