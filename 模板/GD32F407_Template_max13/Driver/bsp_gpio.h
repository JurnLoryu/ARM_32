/*!
    \file    bsp_gpio.h
    \brief   GPIO (LED) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#ifndef __BSP_GPIO_H
#define __BSP_GPIO_H

#include "gd32f4xx.h"

/* LED pin mapping */
#define LED_GPIO_PORT       GPIOB
#define LED_GPIO_PIN        GPIO_PIN_2
#define LED_GPIO_CLK        RCU_GPIOB

void GPIO_config(void);

#endif /* __BSP_GPIO_H */
