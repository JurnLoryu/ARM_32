/*!
    \file    gd32f4xx_it.h
    \brief   the header file of the ISR - comprehensive template

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#ifndef GD32F4XX_IT_H
#define GD32F4XX_IT_H

#include "gd32f4xx.h"

/* ===== Cortex-M4 System Exceptions ===== */
void NMI_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);

/* ===== USART ===== */
void USART0_IRQHandler(void);
void USART1_IRQHandler(void);
void USART2_IRQHandler(void);
void UART3_IRQHandler(void);
void UART4_IRQHandler(void);

/* ===== TIMER ===== */
void TIMER0_UP_TIMER9_IRQHandler(void);
void TIMER0_TRG_COM_TIMER10_IRQHandler(void);
void TIMER0_Channel_IRQHandler(void);
void TIMER1_IRQHandler(void);
void TIMER2_IRQHandler(void);
void TIMER3_IRQHandler(void);
void TIMER4_IRQHandler(void);
void TIMER5_IRQHandler(void);
void TIMER6_IRQHandler(void);

/* ===== EXTI ===== */
void EXTI0_IRQHandler(void);
void EXTI1_IRQHandler(void);
void EXTI2_IRQHandler(void);
void EXTI3_IRQHandler(void);
void EXTI4_IRQHandler(void);
void EXTI5_9_IRQHandler(void);
void EXTI10_15_IRQHandler(void);

/* ===== SPI ===== */
void SPI0_IRQHandler(void);
void SPI1_IRQHandler(void);
void SPI2_IRQHandler(void);

/* ===== I2C ===== */
void I2C0_EV_IRQHandler(void);
void I2C0_ER_IRQHandler(void);
void I2C1_EV_IRQHandler(void);
void I2C1_ER_IRQHandler(void);

/* ===== CAN ===== */
void CAN0_RX0_IRQHandler(void);
void CAN0_RX1_IRQHandler(void);
void CAN0_TX_IRQHandler(void);
void CAN1_RX0_IRQHandler(void);
void CAN1_TX_IRQHandler(void);

/* ===== ADC ===== */
void ADC_IRQHandler(void);

/* ===== DMA ===== */
void DMA0_Channel0_IRQHandler(void);
void DMA0_Channel1_IRQHandler(void);
void DMA0_Channel2_IRQHandler(void);
void DMA0_Channel3_IRQHandler(void);
void DMA0_Channel4_IRQHandler(void);
void DMA0_Channel5_IRQHandler(void);
void DMA0_Channel6_IRQHandler(void);
void DMA0_Channel7_IRQHandler(void);

/* ===== RTC ===== */
void RTC_IRQHandler(void);

/* ===== Watchdog ===== */
void WWDGT_IRQHandler(void);

/* ===== USB ===== */
void USBFS_IRQHandler(void);
void USBFS_WKUP_IRQHandler(void);

/* ===== ENET ===== */
void ENET_IRQHandler(void);
void ENET_WKUP_IRQHandler(void);

#endif /* GD32F4XX_IT_H */
