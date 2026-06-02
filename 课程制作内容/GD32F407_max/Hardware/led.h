/*!
    \file    led.h
    \brief   8x on-board LED driver (LED1~LED8 = PD8~PD15, master switch PC6)

    Board: SkyStar teaching expansion board V1.0
    - LED1..LED8 : PD8..PD15, high level = ON
    - LED_SW     : PC6, LOW level = master power ON (PNP), must be pulled low
*/

#ifndef __LED_H
#define __LED_H

#include "gd32f4xx.h"

/* LED index range: 0..7 maps to LED1..LED8 (PD8..PD15) */
#define LED_COUNT           8U

void led_init(void);
void led_set(uint8_t index, uint8_t on);   /* index 0..7, on=1 light up */
void led_toggle(uint8_t index);            /* index 0..7 */
uint8_t led_get(uint8_t index);            /* read current logical state */
void led_all(uint8_t on);                  /* set all 8 LEDs at once */

#endif /* __LED_H */
