/*!
    \file    ntc.h
    \brief   NTC thermistor temperature sensor (NTC = PA1 = ADC0 channel 1)

    The NTC forms a resistive divider with a fixed resistor. Default model:
        10k NTC, B = 3950, 25C reference, 10k series resistor.
    Adjust the macros in ntc.c if your module differs.
*/

#ifndef __NTC_H
#define __NTC_H

#include "gd32f4xx.h"

void   ntc_init(void);
uint16_t ntc_read_adc(void);    /* raw 12-bit ADC value 0..4095 */
float  ntc_read_temp(void);     /* temperature in degrees Celsius */

#endif /* __NTC_H */
