/*!
    \file    oled.c
    \brief   SSD1306 128x64 OLED driver over hardware I2C0
*/

#include "oled.h"
#include "bsp_i2c.h"
#include "font.h"

#define OLED_ADDR       0x78U       /* 0x3C << 1 (write) */
#define OLED_W          128U
#define OLED_PAGES      8U
#define I2C_TIMEOUT     20000U

/* GRAM mirror: 8 pages x 128 columns, bit0 = top pixel of the page */
static uint8_t s_gram[OLED_PAGES][OLED_W];

/* wait for a flag with timeout; returns 1 on success, 0 on timeout */
static uint8_t i2c_wait(i2c_flag_enum flag, FlagStatus want)
{
    uint32_t t = I2C_TIMEOUT;
    while(i2c_flag_get(I2C0, flag) != want) {
        if(--t == 0U) {
            return 0;
        }
    }
    return 1;
}

/* common transfer header: BUSY check + START + addressing for transmit */
static uint8_t oled_start_tx(void)
{
    uint32_t t = I2C_TIMEOUT;
    while(i2c_flag_get(I2C0, I2C_FLAG_I2CBSY) == SET) {
        if(--t == 0U) {
            return 0;
        }
    }
    i2c_start_on_bus(I2C0);
    if(!i2c_wait(I2C_FLAG_SBSEND, SET)) {
        return 0;
    }
    i2c_master_addressing(I2C0, OLED_ADDR, I2C_TRANSMITTER);
    if(!i2c_wait(I2C_FLAG_ADDSEND, SET)) {
        return 0;
    }
    i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);
    if(!i2c_wait(I2C_FLAG_TBE, SET)) {
        return 0;
    }
    return 1;
}

static uint8_t oled_send(uint8_t b)
{
    i2c_data_transmit(I2C0, b);
    return i2c_wait(I2C_FLAG_TBE, SET);
}

static void oled_stop(void)
{
    /* wait byte transfer complete, then STOP */
    i2c_wait(I2C_FLAG_BTC, SET);
    i2c_stop_on_bus(I2C0);
}

static void oled_write_cmd(uint8_t cmd)
{
    if(!oled_start_tx()) {
        return;
    }
    oled_send(0x00U);   /* Co=0, D/C#=0 -> command stream */
    oled_send(cmd);
    oled_stop();
}

/* write one page (128 bytes) of GRAM data starting at column 0 */
static void oled_write_page(uint8_t page)
{
    uint8_t i;
    if(!oled_start_tx()) {
        return;
    }
    oled_send(0x40U);   /* Co=0, D/C#=1 -> data stream */
    for(i = 0; i < OLED_W; i++) {
        oled_send(s_gram[page][i]);
    }
    oled_stop();
}

void oled_clear(void)
{
    uint8_t p, c;
    for(p = 0; p < OLED_PAGES; p++) {
        for(c = 0; c < OLED_W; c++) {
            s_gram[p][c] = 0x00U;
        }
    }
}

void oled_refresh(void)
{
    uint8_t p;
    for(p = 0; p < OLED_PAGES; p++) {
        oled_write_cmd((uint8_t)(0xB0U + p));   /* page address */
        oled_write_cmd(0x00U);                  /* lower column = 0 */
        oled_write_cmd(0x10U);                  /* higher column = 0 */
        oled_write_page(p);
    }
}

void oled_show_char(uint8_t x, uint8_t row, char ch)
{
    uint8_t i;
    const uint8_t *g;
    if((uint8_t)ch < 0x20U || (uint8_t)ch > 0x7EU) {
        ch = ' ';
    }
    if(x > (OLED_W - 8U) || row > 3U) {
        return;
    }
    g = font_ascii_8x16[(uint8_t)ch - 0x20U];
    /* 8x16 char spans two pages: top page = row*2, bottom = row*2+1 */
    for(i = 0; i < 8; i++) {
        s_gram[row * 2][x + i]     = g[i];        /* top 8 rows */
        s_gram[row * 2 + 1][x + i] = g[i + 8];    /* bottom 8 rows */
    }
}

void oled_show_string(uint8_t x, uint8_t row, const char *s)
{
    while(*s && x <= (OLED_W - 8U)) {
        oled_show_char(x, row, *s++);
        x += 8U;
    }
}

void oled_init(void)
{
    /* configure hardware I2C0 (PB6/PB7) */
    I2C_config();

    /* SSD1306 power-on init sequence */
    oled_write_cmd(0xAE);   /* display off */
    oled_write_cmd(0x20);   /* memory addressing mode */
    oled_write_cmd(0x10);   /* page addressing mode */
    oled_write_cmd(0xB0);   /* page start */
    oled_write_cmd(0xC8);   /* COM scan direction remapped */
    oled_write_cmd(0x00);   /* low column */
    oled_write_cmd(0x10);   /* high column */
    oled_write_cmd(0x40);   /* start line 0 */
    oled_write_cmd(0x81);   /* contrast */
    oled_write_cmd(0xFF);
    oled_write_cmd(0xA1);   /* segment remap */
    oled_write_cmd(0xA6);   /* normal (not inverted) */
    oled_write_cmd(0xA8);   /* multiplex ratio */
    oled_write_cmd(0x3F);   /* 1/64 duty */
    oled_write_cmd(0xA4);   /* output follows RAM */
    oled_write_cmd(0xD3);   /* display offset */
    oled_write_cmd(0x00);
    oled_write_cmd(0xD5);   /* clock divide */
    oled_write_cmd(0xF0);
    oled_write_cmd(0xD9);   /* pre-charge */
    oled_write_cmd(0x22);
    oled_write_cmd(0xDA);   /* COM pins */
    oled_write_cmd(0x12);
    oled_write_cmd(0xDB);   /* VCOMH */
    oled_write_cmd(0x20);
    oled_write_cmd(0x8D);   /* charge pump */
    oled_write_cmd(0x14);
    oled_write_cmd(0xAF);   /* display on */

    oled_clear();
    oled_refresh();
}
