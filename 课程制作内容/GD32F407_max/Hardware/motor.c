/*!
    \file    motor.c
    \brief   vibration motor driver (MOT_CTRL = PB8, high level = run)
*/

#include "motor.h"

#define MOTOR_PORT      GPIOB
#define MOTOR_PIN       GPIO_PIN_8

static uint8_t s_state = 0;

void motor_init(void)
{
    rcu_periph_clock_enable(RCU_GPIOB);
    gpio_mode_set(MOTOR_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, MOTOR_PIN);
    gpio_output_options_set(MOTOR_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, MOTOR_PIN);
    gpio_bit_reset(MOTOR_PORT, MOTOR_PIN);
    s_state = 0;
}

void motor_on(void)
{
    gpio_bit_set(MOTOR_PORT, MOTOR_PIN);
    s_state = 1;
}

void motor_off(void)
{
    gpio_bit_reset(MOTOR_PORT, MOTOR_PIN);
    s_state = 0;
}

void motor_toggle(void)
{
    if(s_state) {
        motor_off();
    } else {
        motor_on();
    }
}

uint8_t motor_state(void)
{
    return s_state;
}
