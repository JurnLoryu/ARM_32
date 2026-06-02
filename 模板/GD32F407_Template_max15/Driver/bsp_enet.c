/*!
    \file    bsp_enet.c
    \brief   Ethernet (ENET) driver

    \version 2024-01-15, V3.2.0, firmware for GD32F4xx
*/

#include "bsp_enet.h"

/*!
    \brief      enable ENET clocks (RMII pin/MAC setup is board-specific)
*/
void ENET_config(void)
{
    /* Enable clocks */
    rcu_periph_clock_enable(RCU_ENET);
    rcu_periph_clock_enable(RCU_ENETTX);
    rcu_periph_clock_enable(RCU_ENETRX);

    /* Configure MII/RMII pins (board-specific, example for RMII) */
    // PA1: ETH_RMII_REF_CLK
    // PA2: ETH_RMII_MDIO
    // PA7: ETH_RMII_CRS_DV
    // PB11: ETH_RMII_TX_EN
    // PB12: ETH_RMII_TXD0
    // PB13: ETH_RMII_TXD1
    // PC1: ETH_RMII_MDC
    // PC4: ETH_RMII_RXD0
    // PC5: ETH_RMII_RXD1

    /* ENET init */
    // enet_config(ENET_AUTO_NEGOTIATION, ENET_AUTOCHECKSUM_DROP_FAILFRAMES, ENET_BROADCAST_FRAMES_PASS);
    // enet_mac_address_set(ENET_MAC_ADDRESS0, mac_addr);
    // enet_enable();
}
