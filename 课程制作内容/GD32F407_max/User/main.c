/*!
    \file    main.c
    \brief   GD32F407 comprehensive template - application entry

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx

    Usage:
      1. Each on-chip peripheral has its own driver in Driver/bsp_xxx.c/.h
      2. Uncomment the peripheral init function you need in main()
      3. Adjust pin mappings in the corresponding Driver/bsp_xxx.h
      4. Add your application logic in the main loop (or under App/)
*/

#include "gd32f4xx.h"
#include "systick.h"
#include <stdio.h>
#include "main.h"
#include "bsp.h"
#include "app.h"

/*!
    \brief      configure NVIC (priority grouping)
*/
void nvic_config(void)
{
    nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
}

/*!
    \brief      main function
*/
int main(void)
{
    /* ---- System Core Init ---- */
    nvic_config();
    systick_config();

    /* ---- Debug UART (printf over USART0, PA9/PA10 @115200) ---- */
    USART_config();

    /* ---- Board application: 7-seg clock, OLED temperature (NTC),
       LCD "Hello World / 你好论切", keys -> buzzer/motor,
       matrix keypad -> 8 LEDs ---- */
    app_init();

    /* ---- Main Loop (non-blocking) ---- */
    while(1) {
        app_run();
    }
}
