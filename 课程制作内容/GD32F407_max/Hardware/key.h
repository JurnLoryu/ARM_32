/*!
    \file    key.h
    \brief   independent push-button driver (KEY1~KEY4 = PC0~PC3)

    Buttons read LOW when pressed (internal pull-up enabled).
    key_scan() must be called on a fixed cadence (e.g. every 10ms); it
    returns a bitmask of buttons that were *newly* pressed this call
    (rising-edge of the press, after debounce).
*/

#ifndef __KEY_H
#define __KEY_H

#include "gd32f4xx.h"

#define KEY_COUNT       4U

#define KEY1_MASK       0x01U
#define KEY2_MASK       0x02U
#define KEY3_MASK       0x04U
#define KEY4_MASK       0x08U

void    key_init(void);
uint8_t key_scan(void);     /* call periodically; bit i set = KEY(i+1) just pressed */

#endif /* __KEY_H */
