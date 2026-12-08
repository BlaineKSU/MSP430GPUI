/*
 * microphone.h
 *
 *  Created on: Dec 3, 2026
 *      Author: Blaine Smoot
 */
#include "GrLib/grlib/grlib.h"          // TI’s Graphics Library (grlib)
#include "LcdDriver/lcd_driver.h"       // Driver codes for LCD
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <msp430.h>
#include <stdbool.h>

#ifndef MICROPHONE_H_
#define MICROPHONE_H_


#define BUFF_COUNT 512  // Number of audio samples to grab from the microphone before calculating average volume

uint16_t audio_buffer[BUFF_COUNT]; // Array to store all of the audio samples
int32_t vol; // Average volume computed based off the last 512 samples

static bool measured = false; // indicates if the measuring and DMA transfer is complete

void mic_init(Graphics_Context* context);
void mic_run(Graphics_Context* context);
void mic_input(void);
uint8_t mic_term(void);

#endif /* MICROPHONE_H_ */
