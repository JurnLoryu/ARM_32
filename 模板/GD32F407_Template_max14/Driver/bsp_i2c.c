/*!
    \file    bsp_i2c.c
    \brief   I2C master driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_i2c.h"

/*!
    \brief      configure I2C0 as 100kHz standard-mode master
*/
void I2C_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_I2C0);
    rcu_periph_clock_enable(RCU_GPIOB);

    /* I2C0 pins: SCL(PB6), SDA(PB7) as AF, open-drain */
    gpio_af_set(GPIOB, GPIO_AF_4, I2C0_SCL_PIN | I2C0_SDA_PIN);
    gpio_mode_set(GPIOB, GPIO_MODE_AF, GPIO_PUPD_PULLUP, I2C0_SCL_PIN | I2C0_SDA_PIN);
    gpio_output_options_set(GPIOB, GPIO_OTYPE_OD, GPIO_OSPEED_50MHZ, I2C0_SCL_PIN | I2C0_SDA_PIN);

    /* I2C parameter config */
    i2c_deinit(I2C0);
    i2c_clock_config(I2C0, 100000, I2C_DTCY_2);  // 100kHz standard mode
    i2c_mode_addr_config(I2C0, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, 0x00);
    i2c_enable(I2C0);
    i2c_ack_config(I2C0, I2C_ACK_ENABLE);
}
