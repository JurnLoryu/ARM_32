/*!
    \file    bsp_sdio.c
    \brief   SDIO driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_sdio.h"

/*!
    \brief      configure SDIO pins and a 4-bit high-speed bus
*/
void SDIO_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_SDIO);
    rcu_periph_clock_enable(RCU_GPIOC);
    rcu_periph_clock_enable(RCU_GPIOD);

    /* SDIO pins: CK(PC12), CMD(PD2), D0(PC8), D1(PC9), D2(PC10), D3(PC11) */
    gpio_af_set(GPIOC, GPIO_AF_12, GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12);
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_PULLUP,
                  GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11);
    gpio_output_options_set(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ,
                            GPIO_PIN_8 | GPIO_PIN_9 | GPIO_PIN_10 | GPIO_PIN_11 | GPIO_PIN_12);
    gpio_mode_set(GPIOC, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_12);

    gpio_af_set(GPIOD, GPIO_AF_12, GPIO_PIN_2);
    gpio_mode_set(GPIOD, GPIO_MODE_AF, GPIO_PUPD_PULLUP, GPIO_PIN_2);
    gpio_output_options_set(GPIOD, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);

    /* SDIO init sequence (this library has no single sdio_init() entry point):
       clock_division 0x76 -> ~400kHz init clock (SDIOCLK 48MHz / (0x76 + 2)) */
    sdio_clock_config(SDIO_SDIOCLKEDGE_RISING, SDIO_CLOCKBYPASS_DISABLE,
                      SDIO_CLOCKPWRSAVE_DISABLE, 0x76);
    sdio_bus_mode_set(SDIO_BUSMODE_4BIT);
    sdio_power_state_set(SDIO_POWER_ON);
    sdio_clock_enable();
}
