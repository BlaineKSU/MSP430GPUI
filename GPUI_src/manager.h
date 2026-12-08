/*
 * manager.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Blaine Smoot
 */

#include <GPUI_src/Programs/Accel/accel.h>
#include <GPUI_src/Programs/Microphone/microphone.h>
#include <GPUI_src/Programs/RGBLight/rgb_light.h>
#include <GPUI_src/Programs/Buzzer/buzzer.h>
#include <GPUI_src/Programs/LightSensor/light_sensor.h>

#include "GrLib/grlib/grlib.h"          // TI’s Graphics Library (grlib)
#include "LcdDriver/lcd_driver.h"       // Driver codes for LCD
#include <msp430.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#ifndef MANAGER_H_
#define MANAGER_H_

// States for the program manager state machine
#define MENU 0
#define INIT 1
#define RUN 2
#define TERM 3

// Threshold values for using the joystick
#define JOYSTICK_LEFT 590
#define JOYSTICK_RIGHT 3090
#define JOYSTICK_UP 3040
#define JOYSTICK_DOWN 1040

#define NUM_PROGRAMS 5


volatile unsigned int prog_index; // index of the currently selected program
static bool switch_menu = false;  // buffers the thumbstick inputs to prevent the selection menu from cycling through programs quickly

Graphics_Context g_sContext;        // defines a drawing context to be used to draw onto the screen

// The structure of each program as required by the manager
typedef struct Manager_Program {
    char name[20];
    void (*init)(Graphics_Context* context);
    void (*run)(Graphics_Context* context);
    void (*input_handler)(void);
    uint8_t (*terminate)(void);
} Manager_Program;

Manager_Program program_list[NUM_PROGRAMS]; // Master list of included programs
char lcd_str[30]; // Array to hold string to print to the screen
static uint8_t manager_state = MENU; // state machine for the program manager

void config_basic_hardware(void);
void config_ADC_JOYSTICK(void);
void config_BP_SWITCHES(void);
void config_LCD_SCREEN(void);
void config_MSP_LEDs(void);
void config_MSP_SWITCHES(void);
void manager_menu(void);
void init_programs(void);
void test_func(Graphics_Context* context);
uint8_t test_func_2(void);
void test_func_3(void);



#endif /* MANAGER_H_ */
