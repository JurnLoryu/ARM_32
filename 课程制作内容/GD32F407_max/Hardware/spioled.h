/*!
    \file    spioled.h
    \brief   SSD1306 128x64 OLED over SPI0 (the board's "SPI OLED" module)

    Wiring (per 点位图 SPI屏幕.png):
        CLK = PA5 (SPI0_SCK)   MOSI = PA7 (SPI0_MOSI)
        DC  = PA2              CS   = PA3 (CS1)
        RES = PA6              CS2  = PC5 (held high / deselected)

    Renders the shared 8x16 ASCII font and 16x16 Chinese glyphs.
    NOTE: PA6 here is the OLED RESET line (GPIO), so SPI MISO is NOT used.
*/

#ifndef __SPIOLED_H
#define __SPIOLED_H

#include "gd32f4xx.h"

void spioled_init(void);
void spioled_clear(void);
void spioled_refresh(void);

/* 8x16 ASCII char at column x (0..120) and text row (0..3) */
void spioled_show_char(uint8_t x, uint8_t row, char ch);
void spioled_show_string(uint8_t x, uint8_t row, const char *s);
/* 16x16 Chinese glyph by logical id (see font.h CN_*) at column x, text row */
void spioled_show_cn(uint8_t x, uint8_t row, uint8_t cn_id);

#endif /* __SPIOLED_H */
