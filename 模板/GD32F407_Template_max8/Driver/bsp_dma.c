/*!
    \file    bsp_dma.c
    \brief   DMA driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_dma.h"
#include "bsp_usart.h"   /* for the shared g_rx_buffer */

/*!
    \brief      configure DMA0 channel 4 for USART0 RX (example)
*/
void DMA_config(void)
{
    /* ---- DMA for USART0 RX ---- */
    rcu_periph_clock_enable(RCU_DMA0);

    /* USART0 RX on DMA0 Channel 4 */
    dma_deinit(DMA0, DMA_CH4);
    dma_single_data_parameter_struct dma_init_struct;
    dma_init_struct.periph_addr         = (uint32_t)&USART_DATA(USART0);
    dma_init_struct.periph_memory_width = DMA_PERIPH_WIDTH_8BIT;
    dma_init_struct.periph_inc          = DMA_PERIPH_INCREASE_DISABLE;
    dma_init_struct.memory0_addr        = (uint32_t)g_rx_buffer;
    dma_init_struct.memory_inc          = DMA_MEMORY_INCREASE_ENABLE;
    dma_init_struct.direction           = DMA_PERIPH_TO_MEMORY;
    dma_init_struct.number              = sizeof(g_rx_buffer);
    dma_init_struct.priority            = DMA_PRIORITY_ULTRA_HIGH;
    dma_init_struct.circular_mode       = DMA_CIRCULAR_MODE_DISABLE;
    dma_single_data_mode_init(DMA0, DMA_CH4, &dma_init_struct);
    dma_channel_subperipheral_select(DMA0, DMA_CH4, DMA_SUBPERI4);

    /* Enable DMA channel */
    // dma_channel_enable(DMA0, DMA_CH4);
    // usart_dma_receive_config(USART0, USART_DENR_ENABLE);

    /* ---- DMA for ADC0 ---- */
    // dma_init_struct.periph_addr  = (uint32_t)&ADC_RDATA(ADC0);
    // dma_init_struct.memory0_addr = (uint32_t)adc_buffer;
    // dma_init_struct.number       = 100;
    // ... configure DMA0 Channel 0 for ADC0
}
