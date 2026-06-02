/*!
    \file    matrix.h
    \brief   4x4 matrix keypad driver

    Rows (scan output) : KROW1~4 = PE8, PE9, PE10, PE11
    Cols (read input)  : KCOL1~4 = PE12, PE13, PE14, PE15 (internal pull-up)

    Key index layout (0..15):
        col0 col1 col2 col3
    row0  0    1    2    3
    row1  4    5    6    7
    row2  8    9   10   11
    row3 12   13   14   15

    matrix_scan() should be called on a fixed cadence (e.g. 10ms). It returns
    the index of a key that was *newly* pressed, or MATRIX_NONE if none.
*/

#ifndef __MATRIX_H
#define __MATRIX_H

#include "gd32f4xx.h"

#define MATRIX_NONE     0xFFU

void    matrix_init(void);
uint8_t matrix_scan(void);   /* returns 0..15 on a fresh press, else MATRIX_NONE */

#endif /* __MATRIX_H */
