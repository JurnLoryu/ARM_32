/*!
    \file    bsp_dac.c
    \brief   DAC driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_dac.h"

/*!
    \brief      configure DAC0 output on PA4 (software trigger, buffered)
*/
void DAC_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_DAC);
    rcu_periph_clock_enable(RCU_GPIOA);

    /* PA4 as DAC output */
    gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_4);

    /* DAC channel 0 (DAC_OUT0) config */
    dac_deinit(DAC0);
    dac_trigger_source_config(DAC0, DAC_OUT0, DAC_TRIGGER_SOFTWARE);
    dac_trigger_disable(DAC0, DAC_OUT0);
    dac_wave_mode_config(DAC0, DAC_OUT0, DAC_WAVE_DISABLE);
    dac_output_buffer_enable(DAC0, DAC_OUT0);
    dac_enable(DAC0, DAC_OUT0);

    /* Set initial output value */
    dac_data_set(DAC0, DAC_OUT0, DAC_ALIGN_12B_R, 2048);  // ~1.65V with 3.3V ref
}
