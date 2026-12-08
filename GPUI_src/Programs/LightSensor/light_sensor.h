/*
 * temp.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Blaine Smoot
 */
#include "GrLib/grlib/grlib.h"          // TI’s Graphics Library (grlib)
#include "LcdDriver/lcd_driver.h"       // Driver codes for LCD
#include "GPUI_src/gpui_ext.h"
#include <stdio.h>
#include <msp430.h>


#ifndef LIGHT_SENSOR_H_
#define LIGHT_SENSOR_H_

uint8_t* tx_byte;
volatile uint8_t rx_byte[2], tx_count, rx_count;
volatile uint32_t light_level, prev_level;

void ls_init(Graphics_Context* context);
void ls_run(Graphics_Context* context);
void ls_input(void);
uint8_t ls_term(void);

#endif /* LIGHT_SENSOR_H_ */
