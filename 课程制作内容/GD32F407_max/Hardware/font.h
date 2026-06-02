/*!
    \file    font.h
    \brief   shared bitmap fonts for OLED (SSD1306) and LCD (ST7789)

    ASCII 8x16 font:
      - 95 printable characters, code 0x20..0x7E
      - each glyph is 16 bytes, column-major:
          column j (0..7): top byte = data[j], bottom byte = data[j+8]
          within a byte bit0 = topmost pixel, bit7 = bottom pixel
      - this is the classic SSD1306 "F8X16" layout (vertical addressing)

    Chinese 16x16 font:
      - the exact glyphs needed by this project: 你 好 论 切
      - 32 bytes each, same column-major / vertical-byte layout
        (column j (0..15): top byte = data[2*j], bottom byte = data[2*j+1])
      - regenerate with PCtoLCD2002 (vertical scan, byte LSB first) if you
        need different characters.
*/

#ifndef __FONT_H
#define __FONT_H

#include "gd32f4xx.h"

/* ASCII 8x16, indexed by (c - 0x20) */
extern const uint8_t font_ascii_8x16[95][16];

/* Chinese 16x16 glyph table */
typedef struct {
    uint16_t code;          /* informative: GB2312/utf index (not used for lookup) */
    uint8_t  data[32];
} cn_glyph_t;

extern const cn_glyph_t font_cn_16x16[];
extern const uint8_t    font_cn_count;

/* returns pointer to the 32-byte glyph for a 1-based logical id, or 0 */
const uint8_t *font_cn_get(uint8_t id);

/* logical ids for the project's Chinese characters */
#define CN_NI       0   /* 你 */
#define CN_HAO      1   /* 好 */
#define CN_LUN      2   /* 论 */
#define CN_QIE      3   /* 切 */

#endif /* __FONT_H */
