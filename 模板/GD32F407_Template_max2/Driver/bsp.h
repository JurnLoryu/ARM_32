/*!
    \file    bsp.h
    \brief   aggregate header for all on-chip peripheral drivers (Driver layer)

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx

    Include this single header to access every peripheral driver. Each
    peripheral lives in its own bsp_xxx.c/.h pair under the Driver/ folder.
*/

#ifndef __BSP_H
#define __BSP_H

#include "bsp_gpio.h"
#include "bsp_usart.h"
#include "bsp_spi.h"
#include "bsp_i2c.h"
#include "bsp_timer.h"
#include "bsp_adc.h"
#include "bsp_dac.h"
#include "bsp_dma.h"
#include "bsp_can.h"
#include "bsp_exti.h"
#include "bsp_rtc.h"
#include "bsp_wdg.h"
#include "bsp_sdio.h"
#include "bsp_enet.h"
#include "bsp_fmc.h"
#include "bsp_trng.h"
#include "bsp_pmu.h"

#endif /* __BSP_H */
