/*!
    \file    led.c
    \brief   8x on-board LED driver (LED1~LED8 = PD8~PD15, master switch PC6)
*/

#include "led.h"

#define LED_PORT            GPIOD
#define LED_FIRST_PIN_POS   8U                 /* LED1 = PD8 */
#define LED_SW_PORT         GPIOC
#define LED_SW_PIN          GPIO_PIN_6         /* master switch, active LOW */

/* cached logical state, bit i = LED(i) on/off */
static uint8_t s_led_state = 0;

/*!
    \brief      initialise the 8 LEDs and the master power switch
*/
void led_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOD);
    rcu_periph_clock_enable(RCU_GPIOC);

    /* PC6 master switch: push-pull output, pull LOW to enable LED power rail */
    gpio_mode_set(LED_SW_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_SW_PIN);
    gpio_output_options_set(LED_SW_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, LED_SW_PIN);
    gpio_bit_reset(LED_SW_PORT, LED_SW_PIN);   /* master ON */

    /* PD8..PD15 push-pull outputs, default off (low) */
    uint32_t pins = (uint32_t)(0xFFU << LED_FIRST_PIN_POS);
    gpio_mode_set(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, pins);
    gpio_output_options_set(LED_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, pins);
    gpio_bit_reset(LED_PORT, pins);

    s_led_state = 0;
}

void led_set(uint8_t index, uint8_t on)
{
    if(index >= LED_COUNT) {
        return;
    }
    uint32_t pin = (uint32_t)(1U << (LED_FIRST_PIN_POS + index));
    if(on) {
        gpio_bit_set(LED_PORT, pin);
        s_led_state |= (uint8_t)(1U << index);
    } else {
        gpio_bit_reset(LED_PORT, pin);
        s_led_state &= (uint8_t)~(1U << index);
    }
}

void led_toggle(uint8_t index)
{
    if(index >= LED_COUNT) {
        return;
    }
    led_set(index, (uint8_t)(!(s_led_state & (1U << index))));
}

uint8_t led_get(uint8_t index)
{
    if(index >= LED_COUNT) {
        return 0;
    }
    return (uint8_t)((s_led_state >> index) & 0x01U);
}

void led_all(uint8_t on)
{
    uint8_t i;
    for(i = 0; i < LED_COUNT; i++) {
        led_set(i, on);
    }
}
