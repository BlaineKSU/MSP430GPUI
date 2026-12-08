/*
 * accel.h
 *
 *  Created on: Dec 1, 2026
 *      Author: Blaine Smoot
 */

#include "GrLib/grlib/grlib.h"          // TI’s Graphics Library (grlib)
#include "LcdDriver/lcd_driver.h"       // Driver codes for LCD
#include "GPUI_src/gpui_ext.h"
#include <string.h>
#include <stdio.h>
#include <msp430.h>
#include <stdbool.h>

#ifndef ACCEL_H_
#define ACCEL_H_

// Size of the level "bubble"
#define RECT_SIZE 5

// minimum and maximum accelerations/rotations measured
#define X_MIN 1240
#define X_MAX 2950
#define Y_MIN 1024
#define Y_MAX 2780

volatile uint32_t accel_x, accel_y, accel_z;
volatile int32_t offset_x, offset_y;

char accel_str[30]; // Array to hold string to print to the screen

void accel_init(Graphics_Context* context);
void accel_run(Graphics_Context* context);
void accel_input(void);
uint8_t accel_term(void);


#endif /* ACCEL_H_ */
