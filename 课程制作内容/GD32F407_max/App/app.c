/*!
    \file    app.c
    \brief   top-level application orchestration
*/

#include "app.h"
#include <stdio.h>
#include "systick.h"

#include "led.h"
#include "key.h"
#include "matrix.h"
#include "buzzer.h"
#include "motor.h"
#include "seg7.h"
#include "ntc.h"
#include "oled.h"
#include "spioled.h"
#include "font.h"

/* scheduler timestamps (ms) */
static uint32_t s_t_input  = 0;    /* 10ms input polling          */
static uint32_t s_t_sec    = 0;    /* 1s  clock update            */
static uint32_t s_t_temp   = 0;    /* 500ms temperature           */
static uint32_t s_t_screen = 0;    /* SPI-OLED page switch         */
static uint32_t s_last_sec = 0xFFFFFFFFU;

#define SCREEN_PERIOD_MS    1000U  /* dwell time per page */

/* the two pages that alternate on the SPI OLED */
enum { SCR_HELLO = 0, SCR_NIHAO = 1 };
static uint8_t s_screen = SCR_HELLO;

/* draw one SPI-OLED page (vertically centred on the 64px panel) */
static void spioled_show_screen(uint8_t which)
{
    spioled_clear();
    if(which == SCR_HELLO) {
        /* "Hello World": 11*8=88px, centred at x=(128-88)/2=20, row 1 */
        spioled_show_string(20, 1, "Hello World");
    } else {
        /* 你好: 2*16=32px, centred at x=(128-32)/2=48, row 1 */
        spioled_show_cn(48, 1, CN_NI);
        spioled_show_cn(64, 1, CN_HAO);
    }
    spioled_refresh();
}

void app_init(void)
{
    /* actuators / indicators */
    led_init();
    buzzer_init();
    motor_init();

    /* inputs */
    key_init();
    matrix_init();

    /* sensor */
    ntc_init();

    /* 7-segment clock + its multiplex timer */
    seg7_init();
    seg7_show_time(0, 0, 0);
    seg7_start_scan();

    /* displays */
    oled_init();
    oled_show_string(0, 0, "Temperature:");
    oled_refresh();

    spioled_init();
    s_screen = SCR_HELLO;
    spioled_show_screen(s_screen);

    printf("\r\n=== SkyStar application started ===\r\n");
}

/* poll the independent keys: KEY1 -> buzzer, KEY2 -> motor */
static void handle_independent_keys(void)
{
    uint8_t ev = key_scan();
    if(ev & KEY1_MASK) {
        buzzer_toggle();
        printf("KEY1: buzzer %s\r\n", buzzer_state() ? "ON" : "OFF");
    }
    if(ev & KEY2_MASK) {
        motor_toggle();
        printf("KEY2: motor %s\r\n", motor_state() ? "ON" : "OFF");
    }
    if(ev & KEY3_MASK) {
        buzzer_off();
        motor_off();
        printf("KEY3: all actuators OFF\r\n");
    }
}

/* poll the matrix keypad: keys 0..7 toggle LED0..7 */
static void handle_matrix_keys(void)
{
    uint8_t k = matrix_scan();
    if(k != MATRIX_NONE && k < 8U) {
        led_toggle(k);
        printf("MATRIX key %u -> LED%u %s\r\n", k, k + 1U, led_get(k) ? "ON" : "OFF");
    }
}

/* refresh the OLED with the current temperature and actuator status */
static void update_temperature(void)
{
    char buf[20];
    float t = ntc_read_temp();
    int t10 = (int)(t * 10.0f + (t >= 0 ? 0.5f : -0.5f));  /* round to 0.1C */
    int whole = t10 / 10;
    int frac  = t10 % 10;
    if(frac < 0) {
        frac = -frac;
    }

    oled_show_string(0, 0, "Temperature:");
    snprintf(buf, sizeof(buf), "%d.%d C   ", whole, frac);
    oled_show_string(0, 1, buf);

    snprintf(buf, sizeof(buf), "BUZ:%s MOT:%s",
             buzzer_state() ? "ON " : "OFF",
             motor_state()  ? "ON " : "OFF");
    oled_show_string(0, 2, buf);

    snprintf(buf, sizeof(buf), "ADC:%4u     ", ntc_read_adc());
    oled_show_string(0, 3, buf);

    oled_refresh();

    printf("Temp = %d.%d C\r\n", whole, frac);
}

void app_run(void)
{
    uint32_t now = systick_get_ms();

    /* 10ms: debounce + scan all keys */
    if((now - s_t_input) >= 10U) {
        s_t_input = now;
        handle_independent_keys();
        handle_matrix_keys();
    }

    /* 1s: advance the 7-segment clock (seconds since power-up) */
    if((now - s_t_sec) >= 1000U) {
        s_t_sec = now;
        uint32_t secs = now / 1000U;
        if(secs != s_last_sec) {
            s_last_sec = secs;
            seg7_show_seconds(secs);
        }
    }

    /* 500ms: sample NTC and refresh the temperature OLED */
    if((now - s_t_temp) >= 500U) {
        s_t_temp = now;
        update_temperature();
    }

    /* every 2s: alternate the SPI OLED between "Hello World" and 你好 */
    if((now - s_t_screen) >= SCREEN_PERIOD_MS) {
        s_t_screen = now;
        s_screen = (s_screen == SCR_HELLO) ? SCR_NIHAO : SCR_HELLO;
        spioled_show_screen(s_screen);
        printf("SPI OLED page -> %s\r\n", (s_screen == SCR_HELLO) ? "Hello World" : "Ni Hao");
    }
}
