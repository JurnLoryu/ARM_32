/*!
    \file    matrix.c
    \brief   4x4 matrix keypad driver (rows PE8~PE11, cols PE12~PE15)
*/

#include "matrix.h"

static const uint32_t s_row_pins[4] = {
    GPIO_PIN_8, GPIO_PIN_9, GPIO_PIN_10, GPIO_PIN_11
};
static const uint32_t s_col_pins[4] = {
    GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14, GPIO_PIN_15
};

/* last reported key (for press-edge detection) */
static uint8_t s_last_key = MATRIX_NONE;

void matrix_init(void)
{
    uint8_t i;
    rcu_periph_clock_enable(RCU_GPIOE);

    /* rows: push-pull outputs, idle HIGH (inactive) */
    for(i = 0; i < 4; i++) {
        gpio_mode_set(GPIOE, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, s_row_pins[i]);
        gpio_output_options_set(GPIOE, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, s_row_pins[i]);
        gpio_bit_set(GPIOE, s_row_pins[i]);
    }
    /* cols: inputs with pull-up (pressed key pulls col low through the active row) */
    for(i = 0; i < 4; i++) {
        gpio_mode_set(GPIOE, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, s_col_pins[i]);
    }
    s_last_key = MATRIX_NONE;
}

/* read the raw currently-pressed key (first hit) or MATRIX_NONE */
static uint8_t matrix_read_raw(void)
{
    uint8_t r, c;
    uint8_t key = MATRIX_NONE;

    for(r = 0; r < 4; r++) {
        /* drive only this row low */
        gpio_bit_set(GPIOE, s_row_pins[0] | s_row_pins[1] | s_row_pins[2] | s_row_pins[3]);
        gpio_bit_reset(GPIOE, s_row_pins[r]);

        /* short settle for line capacitance */
        volatile uint32_t d = 200;
        while(d--) {
        }

        for(c = 0; c < 4; c++) {
            if(gpio_input_bit_get(GPIOE, s_col_pins[c]) == RESET) {
                key = (uint8_t)(r * 4 + c);
                break;
            }
        }
        if(key != MATRIX_NONE) {
            break;
        }
    }

    /* restore rows low so the next single scan settles fast (optional) */
    gpio_bit_set(GPIOE, s_row_pins[0] | s_row_pins[1] | s_row_pins[2] | s_row_pins[3]);
    return key;
}

uint8_t matrix_scan(void)
{
    uint8_t key = matrix_read_raw();
    uint8_t result = MATRIX_NONE;

    /* only report on a fresh press (state changed from "none" to a key) */
    if(key != MATRIX_NONE && s_last_key == MATRIX_NONE) {
        result = key;
    }
    s_last_key = key;
    return result;
}
