/*!
    \file    bsp_pmu.c
    \brief   PMU (power management) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_pmu.h"

/*!
    \brief      enable the PMU and show low-power mode entry examples
*/
void PMU_config(void)
{
    rcu_periph_clock_enable(RCU_PMU);

    /* Enter sleep mode (WFI) */
    // pmu_to_sleepmode(WFI_CMD);

    /* Enter deepsleep mode (standby) */
    // pmu_to_deepsleepmode(PMU_LDO_LOWPOWER, WFI_CMD);

    /* Enter standby mode (lowest power, resets on wakeup) */
    // pmu_to_standbymode();
}
