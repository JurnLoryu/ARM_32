/*!
    \file    bsp_adc.c
    \brief   ADC driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_adc.h"

/*!
    \brief      configure ADC0 regular channel 0 on PA0 (software trigger)
*/
void ADC_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_ADC0);
    rcu_periph_clock_enable(RCU_GPIOA);

    /* ADC clock prescaler: PCLK2 / 4 */
    adc_clock_config(ADC_ADCCK_PCLK2_DIV4);

    /* PA0 as analog input */
    gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_0);

    /* ADC0 configuration */
    adc_deinit();
    adc_sync_mode_config(ADC_SYNC_MODE_INDEPENDENT);
    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);
    adc_channel_length_config(ADC0, ADC_ROUTINE_CHANNEL, 1);
    adc_routine_channel_config(ADC0, 0, ADC_CHANNEL_0, ADC_SAMPLETIME_144);
    adc_external_trigger_source_config(ADC0, ADC_ROUTINE_CHANNEL, ADC_EXTTRIG_ROUTINE_T0_CH0);
    adc_external_trigger_config(ADC0, ADC_ROUTINE_CHANNEL, EXTERNAL_TRIGGER_DISABLE);
    adc_enable(ADC0);

    /* ADC calibration */
    adc_calibration_enable(ADC0);
}
