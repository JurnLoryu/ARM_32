/*!
    \file    seg7.c
    \brief   8-digit 7-segment display driver (dual cascaded 74HC595)
*/

#include "seg7.h"

/* ==== configuration toggles (flip if the panel is blank or inverted) ==== */
/* Display is a 5641AS-pinout COMMON-CATHODE tube:
   segments light on HIGH (U2 sources) -> SEG7_COMMON_ANODE = 0 */
#define SEG7_COMMON_ANODE   0
/* Cascade per schematic: DI -> U1(digit/COM) -> U2(segment).
   U2 (segments) is downstream, so the SEGMENT byte must be shifted FIRST.
   -> SEG7_POS_FIRST = 0 (segment first, digit-select last). */
#define SEG7_POS_FIRST      0
/* Common-cathode: a digit is enabled by pulling its common (cathode) LOW,
   so the digit-select line is active LOW. */
#define SEG7_POS_ACTIVE_HIGH 0

/* ==== pin mapping ==== */
#define SEG_PORT    GPIOD
#define SEG_DI      GPIO_PIN_0
#define SEG_RCK     GPIO_PIN_1
#define SEG_SCK     GPIO_PIN_4

/* segment font, bit0=a bit1=b bit2=c bit3=d bit4=e bit5=f bit6=g bit7=dp */
static const uint8_t s_font[10] = {
    0x3F, /* 0 */
    0x06, /* 1 */
    0x5B, /* 2 */
    0x4F, /* 3 */
    0x66, /* 4 */
    0x6D, /* 5 */
    0x7D, /* 6 */
    0x07, /* 7 */
    0x7F, /* 8 */
    0x6F  /* 9 */
};
#define SEG_BLANK   0x00U

/* encoded segment byte per digit slot (already in "active-high segments" form) */
static volatile uint8_t s_buf[SEG7_DIGITS];
static volatile uint8_t s_scan_pos = 0;

static void seg_pin_low(uint32_t pin)  { gpio_bit_reset(SEG_PORT, pin); }
static void seg_pin_high(uint32_t pin) { gpio_bit_set(SEG_PORT, pin); }

/* shift one byte MSB-first into the 595 chain (no latch) */
static void seg595_shift(uint8_t v)
{
    uint8_t i;
    for(i = 0; i < 8; i++) {
        if(v & 0x80U) {
            seg_pin_high(SEG_DI);
        } else {
            seg_pin_low(SEG_DI);
        }
        v <<= 1;
        /* rising edge on SCK clocks the bit in */
        seg_pin_low(SEG_SCK);
        seg_pin_high(SEG_SCK);
    }
}

/* push a digit-select byte + segment byte and latch */
static void seg595_write(uint8_t posmask, uint8_t segbyte)
{
#if SEG7_COMMON_ANODE
    segbyte = (uint8_t)~segbyte;            /* segments active low */
#endif
#if !SEG7_POS_ACTIVE_HIGH
    posmask = (uint8_t)~posmask;            /* digit-select active low */
#endif

#if SEG7_POS_FIRST
    seg595_shift(posmask);
    seg595_shift(segbyte);
#else
    seg595_shift(segbyte);
    seg595_shift(posmask);
#endif

    /* latch: rising edge on RCK transfers shift reg -> output reg */
    seg_pin_low(SEG_RCK);
    seg_pin_high(SEG_RCK);
}

void seg7_init(void)
{
    uint8_t i;
    rcu_periph_clock_enable(RCU_GPIOD);

    gpio_mode_set(SEG_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, SEG_DI | SEG_RCK | SEG_SCK);
    gpio_output_options_set(SEG_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, SEG_DI | SEG_RCK | SEG_SCK);

    seg_pin_low(SEG_DI);
    seg_pin_low(SEG_SCK);
    seg_pin_low(SEG_RCK);

    for(i = 0; i < SEG7_DIGITS; i++) {
        s_buf[i] = SEG_BLANK;
    }
    s_scan_pos = 0;
}

/* TIMER6 (basic timer, APB1 -> 84MHz timer clock) update IRQ at 1kHz */
void seg7_start_scan(void)
{
    timer_parameter_struct tpara;

    rcu_periph_clock_enable(RCU_TIMER6);
    timer_deinit(TIMER6);

    tpara.prescaler         = 8399;     /* 84MHz / 8400 = 10kHz */
    tpara.alignedmode       = TIMER_COUNTER_EDGE;
    tpara.counterdirection  = TIMER_COUNTER_UP;
    tpara.period            = 9;        /* 10kHz / 10 = 1kHz update */
    tpara.clockdivision     = TIMER_CKDIV_DIV1;
    tpara.repetitioncounter = 0;
    timer_init(TIMER6, &tpara);

    timer_interrupt_flag_clear(TIMER6, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER6, TIMER_INT_UP);
    nvic_irq_enable(TIMER6_IRQn, 1, 0);

    timer_enable(TIMER6);
}

void seg7_clear(void)
{
    uint8_t i;
    for(i = 0; i < SEG7_DIGITS; i++) {
        s_buf[i] = SEG_BLANK;
    }
}

void seg7_set_raw(uint8_t pos, uint8_t segbyte)
{
    if(pos < SEG7_DIGITS) {
        s_buf[pos] = segbyte;
    }
}

void seg7_set_digit(uint8_t pos, uint8_t value, uint8_t dp)
{
    uint8_t seg;
    if(pos >= SEG7_DIGITS) {
        return;
    }
    seg = (value < 10U) ? s_font[value] : SEG_BLANK;
    if(dp) {
        seg |= 0x80U;
    }
    s_buf[pos] = seg;
}

void seg7_show_time(uint8_t hh, uint8_t mm, uint8_t ss)
{
    /* layout: D0 D1 . D2 D3 . D4 D5    (D6,D7 blank)  ->  HH.MM.SS */
    seg7_set_digit(0, (uint8_t)(hh / 10U), 0);
    seg7_set_digit(1, (uint8_t)(hh % 10U), 1);
    seg7_set_digit(2, (uint8_t)(mm / 10U), 0);
    seg7_set_digit(3, (uint8_t)(mm % 10U), 1);
    seg7_set_digit(4, (uint8_t)(ss / 10U), 0);
    seg7_set_digit(5, (uint8_t)(ss % 10U), 0);
    seg7_set_raw(6, SEG_BLANK);
    seg7_set_raw(7, SEG_BLANK);
}

void seg7_show_seconds(uint32_t total_seconds)
{
    uint8_t hh = (uint8_t)((total_seconds / 3600U) % 100U);
    uint8_t mm = (uint8_t)((total_seconds / 60U) % 60U);
    uint8_t ss = (uint8_t)(total_seconds % 60U);
    seg7_show_time(hh, mm, ss);
}

/* called from the periodic timer ISR: drive exactly one digit */
void seg7_scan(void)
{
    uint8_t pos = s_scan_pos;
    uint8_t posmask = (uint8_t)(1U << pos);

    /* blank during shift to avoid ghosting, then show this digit */
    seg595_write(0x00U, SEG_BLANK);
    seg595_write(posmask, s_buf[pos]);

    s_scan_pos++;
    if(s_scan_pos >= SEG7_DIGITS) {
        s_scan_pos = 0;
    }
}
