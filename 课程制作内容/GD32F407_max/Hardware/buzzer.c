/*!
    \file    buzzer.c
    \brief   active buzzer driver (BUZZER = PB9, high level = sound)
*/

#include "buzzer.h"

#define BUZZER_PORT     GPIOB
#define BUZZER_PIN      GPIO_PIN_9

static uint8_t s_state = 0;

void buzzer_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOB);
    gpio_mode_set(BUZZER_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, BUZZER_PIN);
    gpio_output_options_set(BUZZER_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BUZZER_PIN);
    gpio_bit_reset(BUZZER_PORT, BUZZER_PIN);
    s_state = 0;
}

void buzzer_on(void)
{
    gpio_bit_set(BUZZER_PORT, BUZZER_PIN);
    s_state = 1;
}

void buzzer_off(void)
{
    gpio_bit_reset(BUZZER_PORT, BUZZER_PIN);
    s_state = 0;
}

void buzzer_toggle(void)
{
    if(s_state) {
        buzzer_off();
    } else {
        buzzer_on();
    }
}

uint8_t buzzer_state(void)
{
    return s_state;
}
