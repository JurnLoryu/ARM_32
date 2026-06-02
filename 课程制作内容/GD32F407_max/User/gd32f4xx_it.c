/*!
    \file    gd32f4xx_it.c
    \brief   interrupt service routines - comprehensive template

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx

    All common ISR stubs are provided. Uncomment and implement as needed.
*/

#include "gd32f4xx_it.h"
#include "main.h"
#include "systick.h"
#include "bsp.h"
#include "seg7.h"

/* ==========================================================================
 *                     CORTEX-M4 SYSTEM EXCEPTIONS
 * ========================================================================== */

void NMI_Handler(void)
{
    while(1) {
    }
}

void HardFault_Handler(void)
{
    while(1) {
    }
}

void MemManage_Handler(void)
{
    while(1) {
    }
}

void BusFault_Handler(void)
{
    while(1) {
    }
}

void UsageFault_Handler(void)
{
    while(1) {
    }
}

void SVC_Handler(void)
{
}

void DebugMon_Handler(void)
{
}

void PendSV_Handler(void)
{
}

void SysTick_Handler(void)
{
    delay_decrement();
}

/* ==========================================================================
 *                        PERIPHERAL INTERRUPTS
 * ========================================================================== */

/* ---- USART0 ---- */
void USART0_IRQHandler(void)
{
    if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE)) {
        uint8_t data = usart_data_receive(USART0);
        /* Process received data here */
        // g_rx_buffer[g_rx_count++] = data;
        usart_data_transmit(USART0, data);  // Echo back
    }

    if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_ERR_ORERR)) {
        usart_flag_clear(USART0, USART_FLAG_ORERR);
    }
    if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_ERR_NERR)) {
        usart_flag_clear(USART0, USART_FLAG_NERR);
    }
    if(RESET != usart_interrupt_flag_get(USART0, USART_INT_FLAG_ERR_FERR)) {
        usart_flag_clear(USART0, USART_FLAG_FERR);
    }
}

/* ---- USART1 ---- */
void USART1_IRQHandler(void)
{
    if(RESET != usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE)) {
        uint8_t data = usart_data_receive(USART1);
        /* Process received data */
    }
}

/* ---- USART2 ---- */
void USART2_IRQHandler(void)
{
    if(RESET != usart_interrupt_flag_get(USART2, USART_INT_FLAG_RBNE)) {
        uint8_t data = usart_data_receive(USART2);
        /* Process received data */
    }
}

/* ---- UART3 ---- */
void UART3_IRQHandler(void)
{
    if(RESET != usart_interrupt_flag_get(UART3, USART_INT_FLAG_RBNE)) {
        uint8_t data = usart_data_receive(UART3);
        /* Process received data */
    }
}

/* ---- UART4 ---- */
void UART4_IRQHandler(void)
{
    if(RESET != usart_interrupt_flag_get(UART4, USART_INT_FLAG_RBNE)) {
        uint8_t data = usart_data_receive(UART4);
        /* Process received data */
    }
}

/* ---- TIMER0 ---- */
void TIMER0_UP_TIMER9_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER0, TIMER_INT_FLAG_UP)) {
        timer_interrupt_flag_clear(TIMER0, TIMER_INT_FLAG_UP);
        /* Timer0 update event */
    }
}

void TIMER0_TRG_CMT_TIMER10_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER0, TIMER_INT_FLAG_TRG)) {
        timer_interrupt_flag_clear(TIMER0, TIMER_INT_FLAG_TRG);
    }
}

void TIMER0_Channel_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER0, TIMER_INT_FLAG_CH0)) {
        timer_interrupt_flag_clear(TIMER0, TIMER_INT_FLAG_CH0);
    }
    if(SET == timer_interrupt_flag_get(TIMER0, TIMER_INT_FLAG_CH1)) {
        timer_interrupt_flag_clear(TIMER0, TIMER_INT_FLAG_CH1);
    }
    if(SET == timer_interrupt_flag_get(TIMER0, TIMER_INT_FLAG_CH2)) {
        timer_interrupt_flag_clear(TIMER0, TIMER_INT_FLAG_CH2);
    }
    if(SET == timer_interrupt_flag_get(TIMER0, TIMER_INT_FLAG_CH3)) {
        timer_interrupt_flag_clear(TIMER0, TIMER_INT_FLAG_CH3);
    }
}

/* ---- TIMER1 ---- */
void TIMER1_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER1, TIMER_INT_FLAG_UP)) {
        timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);
        /* Timer1 update event */
    }
}

/* ---- TIMER2 ---- */
void TIMER2_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER2, TIMER_INT_FLAG_UP)) {
        timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
    }
}

/* ---- TIMER3 ---- */
void TIMER3_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER3, TIMER_INT_FLAG_UP)) {
        timer_interrupt_flag_clear(TIMER3, TIMER_INT_FLAG_UP);
    }
}

/* ---- TIMER4 ---- */
void TIMER4_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER4, TIMER_INT_FLAG_UP)) {
        timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_UP);
    }
}

/* ---- TIMER5 (shares vector with DAC underrun on GD32F407) ---- */
void TIMER5_DAC_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER5, TIMER_INT_FLAG_UP)) {
        timer_interrupt_flag_clear(TIMER5, TIMER_INT_FLAG_UP);
    }
}

/* ---- TIMER6 ---- */
void TIMER6_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER6, TIMER_INT_FLAG_UP)) {
        timer_interrupt_flag_clear(TIMER6, TIMER_INT_FLAG_UP);
        seg7_scan();    /* multiplex one digit of the 7-segment display */
    }
}

/* ---- EXTI Lines ---- */
void EXTI0_IRQHandler(void)
{
    if(RESET != exti_interrupt_flag_get(EXTI_0)) {
        exti_interrupt_flag_clear(EXTI_0);
        /* EXTI line 0 interrupt */
    }
}

void EXTI1_IRQHandler(void)
{
    if(RESET != exti_interrupt_flag_get(EXTI_1)) {
        exti_interrupt_flag_clear(EXTI_1);
    }
}

void EXTI2_IRQHandler(void)
{
    if(RESET != exti_interrupt_flag_get(EXTI_2)) {
        exti_interrupt_flag_clear(EXTI_2);
    }
}

void EXTI3_IRQHandler(void)
{
    if(RESET != exti_interrupt_flag_get(EXTI_3)) {
        exti_interrupt_flag_clear(EXTI_3);
    }
}

void EXTI4_IRQHandler(void)
{
    if(RESET != exti_interrupt_flag_get(EXTI_4)) {
        exti_interrupt_flag_clear(EXTI_4);
    }
}

void EXTI5_9_IRQHandler(void)
{
    uint8_t i;
    for(i = 5; i <= 9; i++) {
        /* EXTI_n enum values are bit masks BIT(n), so the line mask is (1U << i) */
        exti_line_enum line = (exti_line_enum)(1U << i);
        if(RESET != exti_interrupt_flag_get(line)) {
            exti_interrupt_flag_clear(line);
        }
    }
}

void EXTI10_15_IRQHandler(void)
{
    uint8_t i;
    for(i = 10; i <= 15; i++) {
        /* EXTI_n enum values are bit masks BIT(n), so the line mask is (1U << i) */
        exti_line_enum line = (exti_line_enum)(1U << i);
        if(RESET != exti_interrupt_flag_get(line)) {
            exti_interrupt_flag_clear(line);
        }
    }
}

/* ---- SPI0 ---- */
void SPI0_IRQHandler(void)
{
    if(RESET != spi_i2s_interrupt_flag_get(SPI0, SPI_I2S_INT_FLAG_TBE)) {
        /* TX buffer empty */
    }
    if(RESET != spi_i2s_interrupt_flag_get(SPI0, SPI_I2S_INT_FLAG_RBNE)) {
        uint16_t data = spi_i2s_data_receive(SPI0);
        /* Process received data */
    }
}

/* ---- SPI1 ---- */
void SPI1_IRQHandler(void)
{
    if(RESET != spi_i2s_interrupt_flag_get(SPI1, SPI_I2S_INT_FLAG_RBNE)) {
        uint16_t data = spi_i2s_data_receive(SPI1);
    }
}

/* ---- SPI2 ---- */
void SPI2_IRQHandler(void)
{
    if(RESET != spi_i2s_interrupt_flag_get(SPI2, SPI_I2S_INT_FLAG_RBNE)) {
        uint16_t data = spi_i2s_data_receive(SPI2);
    }
}

/* ---- I2C0 ---- */
void I2C0_EV_IRQHandler(void)
{
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_SBSEND)) {
        /* Start condition sent */
    }
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_ADDSEND)) {
        i2c_interrupt_flag_clear(I2C0, I2C_INT_FLAG_ADDSEND);
    }
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_BTC)) {
        /* Byte transfer complete */
    }
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_TBE)) {
        /* TX empty */
    }
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_RBNE)) {
        /* RX not empty */
    }
}

void I2C0_ER_IRQHandler(void)
{
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_AERR)) {
        i2c_interrupt_flag_clear(I2C0, I2C_INT_FLAG_AERR);
    }
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_BERR)) {
        i2c_interrupt_flag_clear(I2C0, I2C_INT_FLAG_BERR);
    }
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_LOSTARB)) {
        i2c_interrupt_flag_clear(I2C0, I2C_INT_FLAG_LOSTARB);
    }
    if(RESET != i2c_interrupt_flag_get(I2C0, I2C_INT_FLAG_OUERR)) {
        i2c_interrupt_flag_clear(I2C0, I2C_INT_FLAG_OUERR);
    }
}

/* ---- I2C1 ---- */
void I2C1_EV_IRQHandler(void)
{
    if(RESET != i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_ADDSEND)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_ADDSEND);
    }
}

void I2C1_ER_IRQHandler(void)
{
    if(RESET != i2c_interrupt_flag_get(I2C1, I2C_INT_FLAG_AERR)) {
        i2c_interrupt_flag_clear(I2C1, I2C_INT_FLAG_AERR);
    }
}

/* ---- CAN0 ---- */
void CAN0_RX0_IRQHandler(void)
{
    can_receive_message_struct rx_message;
    if(RESET != can_interrupt_flag_get(CAN0, CAN_INT_FLAG_RFL0)) {
        can_message_receive(CAN0, CAN_FIFO0, &rx_message);
        /* Process CAN message:
           rx_message.rx_sfid / rx_message.rx_efid
           rx_message.rx_dlen
           rx_message.rx_data[0..7] */
        can_interrupt_flag_clear(CAN0, CAN_INT_FLAG_RFL0);
    }
}

void CAN0_RX1_IRQHandler(void)
{
    can_receive_message_struct rx_message;
    if(RESET != can_interrupt_flag_get(CAN0, CAN_INT_FLAG_RFL1)) {
        can_message_receive(CAN0, CAN_FIFO1, &rx_message);
        can_interrupt_flag_clear(CAN0, CAN_INT_FLAG_RFL1);
    }
}

void CAN0_TX_IRQHandler(void)
{
    if(RESET != can_interrupt_flag_get(CAN0, CAN_INT_FLAG_MTF0)) {
        can_interrupt_flag_clear(CAN0, CAN_INT_FLAG_MTF0);
    }
    if(RESET != can_interrupt_flag_get(CAN0, CAN_INT_FLAG_MTF1)) {
        can_interrupt_flag_clear(CAN0, CAN_INT_FLAG_MTF1);
    }
    if(RESET != can_interrupt_flag_get(CAN0, CAN_INT_FLAG_MTF2)) {
        can_interrupt_flag_clear(CAN0, CAN_INT_FLAG_MTF2);
    }
}

/* ---- CAN1 ---- */
void CAN1_RX0_IRQHandler(void)
{
    can_receive_message_struct rx_message;
    if(RESET != can_interrupt_flag_get(CAN1, CAN_INT_FLAG_RFL0)) {
        can_message_receive(CAN1, CAN_FIFO0, &rx_message);
        can_interrupt_flag_clear(CAN1, CAN_INT_FLAG_RFL0);
    }
}

void CAN1_TX_IRQHandler(void)
{
    if(RESET != can_interrupt_flag_get(CAN1, CAN_INT_FLAG_MTF0)) {
        can_interrupt_flag_clear(CAN1, CAN_INT_FLAG_MTF0);
    }
}

/* ---- ADC ---- */
void ADC_IRQHandler(void)
{
    if(RESET != adc_interrupt_flag_get(ADC0, ADC_INT_FLAG_EOC)) {
        adc_interrupt_flag_clear(ADC0, ADC_INT_FLAG_EOC);
        // uint16_t adc_value = adc_routine_data_read(ADC0);
    }
}

/* ---- DMA ---- */
void DMA0_Channel0_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH0, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH0, DMA_INT_FLAG_FTF);
        /* DMA0 CH0 transfer complete */
    }
}

void DMA0_Channel1_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH1, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH1, DMA_INT_FLAG_FTF);
    }
}

void DMA0_Channel2_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH2, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH2, DMA_INT_FLAG_FTF);
    }
}

void DMA0_Channel3_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH3, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH3, DMA_INT_FLAG_FTF);
    }
}

void DMA0_Channel4_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH4, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH4, DMA_INT_FLAG_FTF);
    }
}

void DMA0_Channel5_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH5, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH5, DMA_INT_FLAG_FTF);
    }
}

void DMA0_Channel6_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH6, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH6, DMA_INT_FLAG_FTF);
    }
}

void DMA0_Channel7_IRQHandler(void)
{
    if(RESET != dma_interrupt_flag_get(DMA0, DMA_CH7, DMA_INT_FLAG_FTF)) {
        dma_interrupt_flag_clear(DMA0, DMA_CH7, DMA_INT_FLAG_FTF);
    }
}

/* ---- RTC ---- */
/* GD32F407 has no single RTC vector: wakeup and alarm are separate IRQs. */
void RTC_WKUP_IRQHandler(void)
{
    if(RESET != rtc_flag_get(RTC_FLAG_WT)) {
        rtc_flag_clear(RTC_FLAG_WT);
        /* RTC wakeup-timer (periodic) interrupt - GD32F4xx has no per-second flag */
    }
}

void RTC_Alarm_IRQHandler(void)
{
    if(RESET != rtc_flag_get(RTC_FLAG_ALRM0)) {
        rtc_flag_clear(RTC_FLAG_ALRM0);
        /* RTC alarm */
    }
}

/* ---- WWDGT ---- */
void WWDGT_IRQHandler(void)
{
    /* Clear the early-wakeup flag and reload the counter to its max value */
    wwdgt_flag_clear();
    wwdgt_counter_update(0x7F);
}

/* ---- FWDGT ---- */
/* FWDGT has no interrupt, only reset. Feed with fwdgt_counter_reload() in main loop. */

/* ---- USB ---- */
void USBFS_IRQHandler(void)
{
    /* USB FS interrupt - handled by USB library */
}

void USBFS_WKUP_IRQHandler(void)
{
    /* USB wakeup */
}

/* ---- ENET ---- */
void ENET_IRQHandler(void)
{
    /* Ethernet interrupt */
}

void ENET_WKUP_IRQHandler(void)
{
    /* Ethernet wakeup */
}
