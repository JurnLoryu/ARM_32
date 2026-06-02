/*!
    \file    bsp_fmc.c
    \brief   FMC (on-chip flash) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_fmc.h"

/*!
    \brief      unlock/lock the FMC with erase and program examples
*/
void FMC_config(void)
{
    /* Unlock FMC for programming */
    fmc_unlock();

    /* Enable write access to OB (option bytes) if needed */
    // ob_unlock();

    /* Erase a sector before writing */
    // fmc_state_enum state;
    // state = fmc_sector_erase(CTL_SECTOR_NUMBER_3);  // Sector 3 (16KB)

    /* Program word */
    // state = fmc_word_program(0x0800C000, 0x12345678);

    /* Lock FMC when done */
    fmc_lock();
}
