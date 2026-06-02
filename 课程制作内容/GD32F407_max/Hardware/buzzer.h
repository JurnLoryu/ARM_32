/*!
    \file    buzzer.h
    \brief   active buzzer driver (BUZZER = PB9, high level = sound)
*/

#ifndef __BUZZER_H
#define __BUZZER_H

#include "gd32f4xx.h"

void    buzzer_init(void);
void    buzzer_on(void);
void    buzzer_off(void);
void    buzzer_toggle(void);
uint8_t buzzer_state(void);     /* 1 = sounding */

#endif /* __BUZZER_H */
