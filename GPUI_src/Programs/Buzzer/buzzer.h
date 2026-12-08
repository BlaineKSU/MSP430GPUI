/*
 * buzer.h
 *
 *  Created on: Dec 6, 2026
 *      Author: Blaine Smoot
 */

#include "GrLib/grlib/grlib.h"          // TI’s Graphics Library (grlib)
#include <stdio.h>
#include <msp430.h>
#include <stdbool.h>

#ifndef BUZZER_H_
#define BUZZER_H_

volatile uint16_t buzz_vol, buzz_freq, note_idx;

bool debounce;

char buzz_str[30];

void buzzer_init(Graphics_Context* context);
void buzzer_run(Graphics_Context* context);
void buzzer_input(void);
uint8_t buzzer_term(void);

#endif /* BUZZER_H_ */
