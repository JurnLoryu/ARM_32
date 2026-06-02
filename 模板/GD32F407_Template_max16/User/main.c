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

    /* ---- Peripheral Init (uncomment what you need) ---- */
    GPIO_config();
    USART_config();
    // SPI_config();
    // I2C_config();
    // TIMER_config();
    // ADC_config();
    // DAC_config();
    // DMA_config();
    // CAN_config();
    // EXTI_config();
    // RTC_config();
    // FWDGT_config();
    // WWDGT_config();
    // SDIO_config();
    // ENET_config();
    // FMC_config();
    // TRNG_config();
    // PMU_config();

    printf("\r\n=== GD32F407 Template Started ===\r\n");

    /* ---- Main Loop ---- */
    while(1) {
        /* LED blink - heartbeat indicator */
        gpio_bit_set(LED_GPIO_PORT, LED_GPIO_PIN);
        delay_1ms(500);
        gpio_bit_reset(LED_GPIO_PORT, LED_GPIO_PIN);
        delay_1ms(500);

        /* Add your application code here */
    }
}
