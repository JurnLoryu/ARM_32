/*!
    \file    bsp_spi.h
    \brief   SPI master driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#ifndef __BSP_SPI_H
#define __BSP_SPI_H

#include "gd32f4xx.h"

/* SPI0 pin mapping */
#define SPI0_CS_PORT        GPIOA
#define SPI0_CS_PIN         GPIO_PIN_4
#define SPI0_SCK_PORT       GPIOA
#define SPI0_SCK_PIN        GPIO_PIN_5
#define SPI0_MISO_PORT      GPIOA
#define SPI0_MISO_PIN       GPIO_PIN_6
#define SPI0_MOSI_PORT      GPIOA
#define SPI0_MOSI_PIN       GPIO_PIN_7

void SPI_config(void);

#endif /* __BSP_SPI_H */
