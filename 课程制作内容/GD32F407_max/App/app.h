/*!
    \file    app.h
    \brief   top-level application: clock on 7-seg, temperature on OLED,
             "Hello World / 你好论切" on the LCD, keys driving buzzer & motor,
             matrix keypad toggling the 8 LEDs.
*/

#ifndef __APP_H
#define __APP_H

#include "gd32f4xx.h"

void app_init(void);
void app_run(void);     /* non-blocking; call repeatedly from main loop */

#endif /* __APP_H */
