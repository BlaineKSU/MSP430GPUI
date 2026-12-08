/*
 * rgb_light.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Blaine Smoot
 */

#include "GrLib/grlib/grlib.h"          // TI’s Graphics Library (grlib)
#include "LcdDriver/lcd_driver.h"       // Driver codes for LCD
#include "GPUI_src/gpui_ext.h"
#include <stdio.h>
#include <stdlib.h>
#include <msp430.h>

#ifndef RGB_LIGHT_H_
#define RGB_LIGHT_H_

#define RED_X 2048
#define RED_Y 4096

#define GREEN_X 1200
#define GREEN_Y 1200

#define BLUE_X 2896
#define BLUE_Y 1200

static const int32_t MAX_DIST = 33554432; // Too big to be a define macro | =4096*4096*2

void light_init(Graphics_Context* context);
void light_run(Graphics_Context* context);
void light_input(void);
uint8_t light_term(void);

#endif /* RGB_LIGHT_H_ */
