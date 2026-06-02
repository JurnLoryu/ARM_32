/*!
    \file    bsp_usart.h
    \brief   USART (debug / printf) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#ifndef __BSP_USART_H
#define __BSP_USART_H

#include "gd32f4xx.h"
#include <stdio.h>

/* Debug USART pin mapping */
#define DEBUG_USART          USART0
#define DEBUG_USART_CLK      RCU_USART0
#define DEBUG_USART_TX_PORT  GPIOA
#define DEBUG_USART_TX_PIN   GPIO_PIN_9
#define DEBUG_USART_RX_PORT  GPIOA
#define DEBUG_USART_RX_PIN   GPIO_PIN_10
#define DEBUG_USART_BAUDRATE 115200

/* Shared receive buffer (also used by the DMA driver) */
extern uint8_t g_rx_buffer[256];
extern volatile uint16_t g_rx_count;

void USART_config(void);

#endif /* __BSP_USART_H */
