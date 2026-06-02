/*!
    \file    ntc.c
    \brief   NTC thermistor temperature sensor (NTC = PA1 = ADC0 channel 1)
*/

#include "ntc.h"
#include <math.h>

/* ==== thermistor model (edit to match your module) ==== */
#define NTC_R25         10000.0f    /* resistance at 25C (ohm) */
#define NTC_BETA        3950.0f     /* B value (K) */
#define NTC_R_FIXED     10000.0f    /* series/divider fixed resistor (ohm) */
#define NTC_ADC_MAX     4095.0f     /* 12-bit full scale */
#define NTC_T0_K        298.15f     /* 25C in Kelvin */

/* Divider topology:
   1 -> VCC --[R_FIXED]-- node(PA1) --[NTC]-- GND  (NTC on the low side)
   0 -> VCC --[NTC]------ node(PA1) --[R_FIXED]-- GND (NTC on the high side) */
#define NTC_LOW_SIDE    1

void ntc_init(void)
{
    rcu_periph_clock_enable(RCU_ADC0);
    rcu_periph_clock_enable(RCU_GPIOA);

    /* ADC clock = PCLK2 / 4 */
    adc_clock_config(ADC_ADCCK_PCLK2_DIV4);

    /* PA1 = analog input */
    gpio_mode_set(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO_PIN_1);

    adc_deinit();
    adc_sync_mode_config(ADC_SYNC_MODE_INDEPENDENT);
    adc_data_alignment_config(ADC0, ADC_DATAALIGN_RIGHT);
    adc_resolution_config(ADC0, ADC_RESOLUTION_12B);
    adc_channel_length_config(ADC0, ADC_ROUTINE_CHANNEL, 1);
    adc_external_trigger_config(ADC0, ADC_ROUTINE_CHANNEL, EXTERNAL_TRIGGER_DISABLE);
    adc_enable(ADC0);
    adc_calibration_enable(ADC0);
}

uint16_t ntc_read_adc(void)
{
    adc_routine_channel_config(ADC0, 0, ADC_CHANNEL_1, ADC_SAMPLETIME_480);
    adc_software_trigger_enable(ADC0, ADC_ROUTINE_CHANNEL);
    while(SET != adc_flag_get(ADC0, ADC_FLAG_EOC)) {
    }
    adc_flag_clear(ADC0, ADC_FLAG_EOC);
    return adc_routine_data_read(ADC0);
}

float ntc_read_temp(void)
{
    /* average a few samples to reduce noise */
    uint32_t acc = 0;
    uint8_t i;
    for(i = 0; i < 8; i++) {
        acc += ntc_read_adc();
    }
    float adc = (float)acc / 8.0f;

    /* clamp away from the rails to avoid divide-by-zero */
    if(adc < 1.0f) {
        adc = 1.0f;
    }
    if(adc > NTC_ADC_MAX - 1.0f) {
        adc = NTC_ADC_MAX - 1.0f;
    }

    float r_ntc;
#if NTC_LOW_SIDE
    /* Vnode = VCC * R_NTC/(R_NTC+R_FIXED) -> R_NTC = R_FIXED * adc/(MAX-adc) */
    r_ntc = NTC_R_FIXED * (adc / (NTC_ADC_MAX - adc));
#else
    /* Vnode = VCC * R_FIXED/(R_NTC+R_FIXED) -> R_NTC = R_FIXED * (MAX-adc)/adc */
    r_ntc = NTC_R_FIXED * ((NTC_ADC_MAX - adc) / adc);
#endif

    /* Beta equation: 1/T = 1/T0 + (1/B) * ln(R/R25) */
    float t_kelvin = 1.0f / (1.0f / NTC_T0_K + logf(r_ntc / NTC_R25) / NTC_BETA);
    return t_kelvin - 273.15f;
}
