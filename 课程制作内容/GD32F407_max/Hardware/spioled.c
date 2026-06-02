/*!
    \file    spioled.c
    \brief   SSD1306 128x64 OLED over SPI0 (4-wire)
*/

#include "spioled.h"
#include "font.h"
#include "systick.h"

/* pin mapping */
#define OLED_CS_PORT    GPIOA
#define OLED_CS_PIN     GPIO_PIN_3
#define OLED_DC_PORT    GPIOA
#define OLED_DC_PIN     GPIO_PIN_2
#define OLED_RES_PORT   GPIOA
#define OLED_RES_PIN    GPIO_PIN_6
#define OLED_CS2_PORT   GPIOC
#define OLED_CS2_PIN    GPIO_PIN_5

#define OLED_W          128U
#define OLED_PAGES      8U

#define CS_LOW()    gpio_bit_reset(OLED_CS_PORT, OLED_CS_PIN)
#define CS_HIGH()   gpio_bit_set(OLED_CS_PORT, OLED_CS_PIN)
#define DC_CMD()    gpio_bit_reset(OLED_DC_PORT, OLED_DC_PIN)
#define DC_DATA()   gpio_bit_set(OLED_DC_PORT, OLED_DC_PIN)
#define RES_LOW()   gpio_bit_reset(OLED_RES_PORT, OLED_RES_PIN)
#define RES_HIGH()  gpio_bit_set(OLED_RES_PORT, OLED_RES_PIN)

static uint8_t s_gram[OLED_PAGES][OLED_W];

static void spioled_spi_init(void)
{
    spi_parameter_struct sp;

    rcu_periph_clock_enable(RCU_SPI0);
    rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(RCU_GPIOC);

    /* SCK=PA5, MOSI=PA7 as AF5 (PA6 is RES -> stays GPIO) */
    gpio_af_set(GPIOA, GPIO_AF_5, GPIO_PIN_5 | GPIO_PIN_7);
    gpio_mode_set(GPIOA, GPIO_MODE_AF, GPIO_PUPD_NONE, GPIO_PIN_5 | GPIO_PIN_7);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5 | GPIO_PIN_7);

    /* DC/CS/RES on GPIOA, CS2 on GPIOC as push-pull outputs */
    gpio_mode_set(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, OLED_CS_PIN | OLED_DC_PIN | OLED_RES_PIN);
    gpio_output_options_set(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, OLED_CS_PIN | OLED_DC_PIN | OLED_RES_PIN);
    gpio_mode_set(OLED_CS2_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, OLED_CS2_PIN);
    gpio_output_options_set(OLED_CS2_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, OLED_CS2_PIN);

    gpio_bit_set(OLED_CS2_PORT, OLED_CS2_PIN);   /* deselect the 2nd device on the bus */
    CS_HIGH();

    spi_i2s_deinit(SPI0);
    sp.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
    sp.device_mode          = SPI_MASTER;
    sp.frame_size           = SPI_FRAMESIZE_8BIT;
    sp.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;   /* mode 0 */
    sp.nss                  = SPI_NSS_SOFT;
    sp.prescale             = SPI_PSC_8;                /* ~10.5MHz */
    sp.endian               = SPI_ENDIAN_MSB;
    spi_init(SPI0, &sp);
    spi_enable(SPI0);
}

static void spioled_write_byte(uint8_t b)
{
    while(RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_TBE)) {
    }
    spi_i2s_data_transmit(SPI0, b);
    while(RESET == spi_i2s_flag_get(SPI0, SPI_FLAG_RBNE)) {
    }
    (void)spi_i2s_data_receive(SPI0);
}

static void spioled_write_cmd(uint8_t cmd)
{
    DC_CMD();
    CS_LOW();
    spioled_write_byte(cmd);
    CS_HIGH();
}

void spioled_clear(void)
{
    uint8_t p, c;
    for(p = 0; p < OLED_PAGES; p++) {
        for(c = 0; c < OLED_W; c++) {
            s_gram[p][c] = 0x00U;
        }
    }
}

void spioled_refresh(void)
{
    uint8_t p, c;
    for(p = 0; p < OLED_PAGES; p++) {
        spioled_write_cmd((uint8_t)(0xB0U + p));   /* page address */
        spioled_write_cmd(0x00U);                  /* lower column = 0 */
        spioled_write_cmd(0x10U);                  /* higher column = 0 */
        DC_DATA();
        CS_LOW();
        for(c = 0; c < OLED_W; c++) {
            spioled_write_byte(s_gram[p][c]);
        }
        CS_HIGH();
    }
}

void spioled_show_char(uint8_t x, uint8_t row, char ch)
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
    for(i = 0; i < 8; i++) {
        s_gram[row * 2][x + i]     = g[i];
        s_gram[row * 2 + 1][x + i] = g[i + 8];
    }
}

void spioled_show_string(uint8_t x, uint8_t row, const char *s)
{
    while(*s && x <= (OLED_W - 8U)) {
        spioled_show_char(x, row, *s++);
        x += 8U;
    }
}

void spioled_show_cn(uint8_t x, uint8_t row, uint8_t cn_id)
{
    uint8_t i;
    const uint8_t *g = font_cn_get(cn_id);
    if(g == 0 || x > (OLED_W - 16U) || row > 3U) {
        return;
    }
    /* 16x16 glyph: column i top byte = g[2i], bottom byte = g[2i+1] */
    for(i = 0; i < 16; i++) {
        s_gram[row * 2][x + i]     = g[i * 2];
        s_gram[row * 2 + 1][x + i] = g[i * 2 + 1];
    }
}

void spioled_init(void)
{
    spioled_spi_init();

    /* hardware reset */
    RES_HIGH();
    delay_1ms(10);
    RES_LOW();
    delay_1ms(20);
    RES_HIGH();
    delay_1ms(20);

    spioled_write_cmd(0xAE);   /* display off */
    spioled_write_cmd(0x20); spioled_write_cmd(0x10);  /* page addressing mode */
    spioled_write_cmd(0xB0);
    spioled_write_cmd(0xC8);   /* COM scan remapped */
    spioled_write_cmd(0x00);
    spioled_write_cmd(0x10);
    spioled_write_cmd(0x40);
    spioled_write_cmd(0x81); spioled_write_cmd(0xFF);  /* contrast */
    spioled_write_cmd(0xA1);   /* segment remap */
    spioled_write_cmd(0xA6);   /* normal display */
    spioled_write_cmd(0xA8); spioled_write_cmd(0x3F);  /* multiplex 1/64 */
    spioled_write_cmd(0xA4);
    spioled_write_cmd(0xD3); spioled_write_cmd(0x00);
    spioled_write_cmd(0xD5); spioled_write_cmd(0xF0);
    spioled_write_cmd(0xD9); spioled_write_cmd(0x22);
    spioled_write_cmd(0xDA); spioled_write_cmd(0x12);
    spioled_write_cmd(0xDB); spioled_write_cmd(0x20);
    spioled_write_cmd(0x8D); spioled_write_cmd(0x14);  /* charge pump on */
    spioled_write_cmd(0xAF);   /* display on */

    spioled_clear();
    spioled_refresh();
}
