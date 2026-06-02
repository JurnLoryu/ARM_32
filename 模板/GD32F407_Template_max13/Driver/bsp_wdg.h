/*!
    \file    bsp_wdg.h
    \brief   watchdog driver (FWDGT free watchdog + WWDGT window watchdog)

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#ifndef __BSP_WDG_H
#define __BSP_WDG_H

#include "gd32f4xx.h"

void FWDGT_config(void);
void WWDGT_config(void);

#endif /* __BSP_WDG_H */
