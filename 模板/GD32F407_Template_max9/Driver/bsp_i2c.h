/*!
    \file    bsp_i2c.h
    \brief   I2C master driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#ifndef __BSP_I2C_H
#define __BSP_I2C_H

#include "gd32f4xx.h"

/* I2C0 pin mapping */
#define I2C0_SCL_PORT       GPIOB
#define I2C0_SCL_PIN        GPIO_PIN_6
#define I2C0_SDA_PORT       GPIOB
#define I2C0_SDA_PIN        GPIO_PIN_7

void I2C_config(void);

#endif /* __BSP_I2C_H */
