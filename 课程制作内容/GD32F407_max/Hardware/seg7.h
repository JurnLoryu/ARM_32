/*!
    \file    seg7.h
    \brief   8-digit 7-segment display driver (dual cascaded 74HC595)

    Wiring (3-wire serial):
        DI  = PD0   (serial data)
        RCK = PD1   (storage-register clock / latch)
        SCK = PD4   (shift-register clock)

    The two 595s drive: one byte of segment data (a..g + dp) and one byte
    of digit-select. The display is multiplexed: seg7_scan() lights exactly
    one digit per call and must be called from a periodic timer ISR
    (this project drives it from TIMER6 at ~1 kHz -> 125 Hz refresh).

    NOTE: segment polarity and which 595 carries segments vs. digit-select
    depend on the exact module. If the display is blank or inverted, flip
    the two configuration macros at the top of seg7.c.
*/

#ifndef __SEG7_H
#define __SEG7_H

#include "gd32f4xx.h"

#define SEG7_DIGITS     8U

void seg7_init(void);
void seg7_start_scan(void);                 /* start TIMER6 multiplex refresh (~1kHz) */
void seg7_scan(void);                       /* call from periodic timer ISR */
void seg7_clear(void);

/* write a raw segment pattern (bit0=a .. bit6=g, bit7=dp) into a digit slot */
void seg7_set_raw(uint8_t pos, uint8_t segbyte);

/* show a decimal digit 0..9 (or blank if value>9); dp=1 lights the dot */
void seg7_set_digit(uint8_t pos, uint8_t value, uint8_t dp);

/* render hh:mm:ss as  HH.MM.SS  across the 8 digits */
void seg7_show_time(uint8_t hh, uint8_t mm, uint8_t ss);

/* convenience: convert a running second count and render it */
void seg7_show_seconds(uint32_t total_seconds);

#endif /* __SEG7_H */
