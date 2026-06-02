/*!
    \file    oled.h
    \brief   SSD1306 128x64 OLED driver over hardware I2C0 (PB6/PB7, addr 0x3C)

    Text is drawn with the shared 8x16 ASCII font: 16 columns x 4 text rows.
    All I2C transactions use a bounded timeout so a missing/!ACKing panel
    cannot hang the firmware.
*/

#ifndef __OLED_H
#define __OLED_H

#include "gd32f4xx.h"

void oled_init(void);
void oled_clear(void);
void oled_refresh(void);                        /* flush GRAM to the panel */

/* draw an 8x16 char at column x (0..120) and text row (0..3) into GRAM */
void oled_show_char(uint8_t x, uint8_t row, char ch);
void oled_show_string(uint8_t x, uint8_t row, const char *s);

#endif /* __OLED_H */
