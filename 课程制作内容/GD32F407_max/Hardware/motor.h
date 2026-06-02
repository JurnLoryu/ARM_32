/*!
    \file    motor.h
    \brief   vibration motor driver (MOT_CTRL = PB8, high level = run)
*/

#ifndef __MOTOR_H
#define __MOTOR_H

#include "gd32f4xx.h"

void    motor_init(void);
void    motor_on(void);
void    motor_off(void);
void    motor_toggle(void);
uint8_t motor_state(void);      /* 1 = running */

#endif /* __MOTOR_H */
