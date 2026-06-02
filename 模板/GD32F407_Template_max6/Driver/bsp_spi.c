/*!
    \file    bsp_spi.c
    \brief   SPI master driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_spi.h"

/*!
    \brief      configure SPI0 as full-duplex master with software NSS
*/
void SPI_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_SPI0);
    rcu_periph_clock_enable(RCU_GPIOA);

    /* SPI0 pins: SCK(PA5), MISO(PA6), MOSI(PA7) as AF */
    gpio_af_set(GPIOA, GPIO_AF_5, SPI0_SCK_PIN | SPI0_MISO_PIN | SPI0_MOSI_PIN);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, SPI0_SCK_PIN | SPI0_MISO_PIN | SPI0_MOSI_PIN);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SPI0_SCK_PIN | SPI0_MOSI_PIN);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SPI0_MISO_PIN);

    /* CS pin: software controlled, push-pull output */
    gpio_mode_set(SPI0_CS_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SPI0_CS_PIN);
    gpio_output_options_set(SPI0_CS_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SPI0_CS_PIN);
    gpio_bit_set(SPI0_CS_PORT, SPI0_CS_PIN);  // CS idle high

    /* SPI parameter config */
    spi_i2s_deinit(SPI0);
    spi_parameter_struct spi_init_struct;
    spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
    spi_init_struct.device_mode          = SPI_MASTER;
    spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
    spi_init_struct.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
    spi_init_struct.nss                  = SPI_NSS_SOFT;
    spi_init_struct.prescale             = SPI_PSC_256;
    spi_init_struct.endian               = SPI_ENDIAN_MSB;
    spi_init(SPI0, &spi_init_struct);

    spi_enable(SPI0);
}
