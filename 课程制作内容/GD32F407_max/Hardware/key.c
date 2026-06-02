/*!
    \file    key.c
    \brief   independent push-button driver (KEY1~KEY4 = PC0~PC3)
*/

#include "key.h"

static const uint32_t s_key_pins[KEY_COUNT] = {
    GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_2, GPIO_PIN_3
};

/* debounce: require the same level for DEBOUNCE_TICKS consecutive scans */
#define DEBOUNCE_TICKS  2U
static uint8_t s_stable[KEY_COUNT];     /* last debounced level (1 = pressed) */
static uint8_t s_count[KEY_COUNT];      /* consecutive-sample counter */
static uint8_t s_raw_prev[KEY_COUNT];   /* previous raw sample */

void key_init(void)
{
    uint8_t i;
    rcu_periph_clock_enable(RCU_GPIOC);
    for(i = 0; i < KEY_COUNT; i++) {
        gpio_mode_set(GPIOC, GPIO_MODE_INPUT, GPIO_PUPD_PULLUP, s_key_pins[i]);
        s_stable[i]   = 0;
        s_count[i]    = 0;
        s_raw_prev[i] = 0;
    }
}

uint8_t key_scan(void)
{
    uint8_t i;
    uint8_t pressed_edges = 0;

    for(i = 0; i < KEY_COUNT; i++) {
        /* pressed == input low */
        uint8_t raw = (gpio_input_bit_get(GPIOC, s_key_pins[i]) == RESET) ? 1U : 0U;

        if(raw == s_raw_prev[i]) {
            if(s_count[i] < DEBOUNCE_TICKS) {
                s_count[i]++;
            }
        } else {
            s_count[i] = 0;
        }
        s_raw_prev[i] = raw;

        if(s_count[i] >= DEBOUNCE_TICKS) {
            if(raw != s_stable[i]) {
                s_stable[i] = raw;
                if(raw) {                       /* transition to pressed */
                    pressed_edges |= (uint8_t)(1U << i);
                }
            }
        }
    }
    return pressed_edges;
}
