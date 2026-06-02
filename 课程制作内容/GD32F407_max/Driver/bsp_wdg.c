/*!
    \file    bsp_wdg.c
    \brief   watchdog driver (FWDGT free watchdog + WWDGT window watchdog)

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_wdg.h"

/*!
    \brief      configure the free watchdog (FWDGT) for a ~10s timeout
*/
void FWDGT_config(void)
{
    /* FWDGT timeout = (prescaler * reload) / 40kHz
       = (256 * 1562) / 40000 = ~10s */
    fwdgt_write_enable();
    fwdgt_prescaler_value_config(FWDGT_PSC_DIV256);
    fwdgt_reload_value_config(1562);
    fwdgt_enable();

    /* Feed the watchdog in main loop with: fwdgt_counter_reload(); */
}

/*!
    \brief      configure the window watchdog (WWDGT)
*/
void WWDGT_config(void)
{
    /* Enable WWDGT clock */
    rcu_periph_clock_enable(RCU_WWDGT);

    /* Configure counter, window and prescaler in one call, then enable.
       counter = 0x7E, window = 0x7F, prescaler = (PCLK1/4096)/8
       Timeout step = (42MHz / 4096 / 8) ~= 512us */
    wwdgt_config(0x7E, 0x7F, WWDGT_CFG_PSC_DIV8);
    wwdgt_enable();

    /* Enable WWDGT early warning interrupt */
    // wwdgt_interrupt_enable();
    // nvic_irq_enable(WWDGT_IRQn, 2, 0);
}
