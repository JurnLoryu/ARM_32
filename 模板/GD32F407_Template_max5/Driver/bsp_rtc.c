/*!
    \file    bsp_rtc.c
    \brief   RTC driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_rtc.h"

/*!
    \brief      configure the RTC from IRC32K with a 1Hz time base
*/
void RTC_config(void)
{
    /* Enable PMU clock and access to backup domain */
    rcu_periph_clock_enable(RCU_PMU);
    pmu_backup_write_enable();

    /* Enable IRC32K as RTC clock source */
    rcu_osci_on(RCU_IRC32K);
    rcu_osci_stab_wait(RCU_IRC32K);
    rcu_rtc_clock_config(RCU_RTCSRC_IRC32K);
    rcu_periph_clock_enable(RCU_RTC);

    /* Wait for RTC registers synchronization */
    rtc_register_sync_wait();

    /* Set initial time. The 1Hz time base is derived from the prescalers below:
       IRC32K(32768Hz) / ((factor_asyn+1) * (factor_syn+1)) = 32768 / (128*256) = 1Hz */
    rtc_parameter_struct rtc_initpara;
    rtc_initpara.factor_asyn = 0x7F;
    rtc_initpara.factor_syn  = 0xFF;
    rtc_initpara.year   = 0x26;   // 2026
    rtc_initpara.month  = RTC_MAY;
    rtc_initpara.date   = 0x1D;
    rtc_initpara.day_of_week = RTC_SATURDAY;
    rtc_initpara.hour   = 0x12;
    rtc_initpara.minute = 0x00;
    rtc_initpara.second = 0x00;
    rtc_initpara.display_format = RTC_24HOUR;
    rtc_initpara.am_pm = RTC_AM;
    rtc_init(&rtc_initpara);
}
