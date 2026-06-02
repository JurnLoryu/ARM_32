/*!
    \file    bsp_trng.c
    \brief   TRNG (true random number generator) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_trng.h"

/*!
    \brief      enable the TRNG peripheral
*/
void TRNG_config(void)
{
    rcu_periph_clock_enable(RCU_TRNG);

    trng_enable();

    /* Wait for random data ready */
    // while(RESET == trng_flag_get(TRNG_FLAG_DRDY));
    // uint32_t random_value = trng_get_true_random_data();
}
