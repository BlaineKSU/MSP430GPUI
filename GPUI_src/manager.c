/*
 * manager.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Blaine Smoot
 */

#include "manager.h"

// Calling function to setup the common configuration for modules
void config_basic_hardware()
{
    // Call all helper functions
    PM5CTL0 &= ~LOCKLPM5;
    config_ADC_JOYSTICK();
    config_BP_SWITCHES();
    config_MSP_LEDs();
    config_MSP_SWITCHES();
    config_LCD_SCREEN();
    __enable_interrupt();
}


// A10 and A8 configuration for JOYSTICK
void config_ADC_JOYSTICK()
{
    // Enable Pins
    // Horizontal: P9.2 --> A10 to Digital
    P9SEL1 |= BIT2;
    P9SEL0 |= BIT2;
    // Vertical: P8.7 --> A4 to Digital
    P8SEL1 |= BIT7;
    P8SEL0 |= BIT7;
    ADC12CTL0 |= ADC12ON; //ADC enable
    ADC12CTL0 &= ~ADC12ENC; //Turn-off ENC
    //Setup ADC12CTL0
    //ADC12SHT0: control the number of cycles
    ADC12CTL0|=ADC12ON|ADC12SHT1_10;
    //Setup ADC12CTL1
    // ADC12SHS: configure ADC12SC bit as the trigger signal
    // ADC12SHP ADC12 Sample/Hold Pulse Mode
    // ADC12DIV ADC12 Clock Divider Select: 7
    // ADC12SSEL ADC12 Clock Source Select: 0
    ADC12CTL1= ADC12SHS_0|ADC12SHP|ADC12DIV_7|ADC12SSEL_0;
    ADC12CTL1|=ADC12CONSEQ_1;
    //Setup ADC12CTL2
    // ADC12RES: 12-bit resolution
    // ADC12DF: unsigned bin-format
    ADC12CTL2|= ADC12ENC;
    //Setup ADC12MCTL0
    // ADC12VRSEL: VR+=AVCC, VR-=AVSS
    // ADC12INCH: Channel A10
    ADC12MCTL0|= ADC12INCH_10|ADC12VRSEL_0;
    // ADC12INCH: Channel A4
    ADC12MCTL1|=ADC12INCH_4|ADC12VRSEL_0|ADC12EOS;
    ADC12CTL0 |= ADC12ENC; //Turn-on ENC at the end
    return;
}

void config_BP_SWITCHES()
{
    // Set up S1
    P3DIR &= ~BIT0;
    P3OUT |= BIT0;
    P3IFG &= ~BIT0;
    P3IE |= BIT0;

    // Set up S2
    P3DIR &= ~BIT1;
    P3OUT |= BIT1;
    P3IFG &= ~BIT1;
    P3IE |= BIT1;
}

void config_MSP_LEDs()
{
    // Set up LED1
    P1DIR |= BIT0;
    P1OUT &= ~BIT0;

    // Set up LED2
    P9DIR |= BIT7;
    P9DIR &= ~BIT7;
}

void config_MSP_SWITCHES()
{
    // Set up S1
    P1DIR &= ~BIT1;
    P1REN |= BIT1;
    P1OUT |= BIT1;

    P1IFG &= ~BIT1;
    P1IE |= BIT1;

    // Set up S2
    P1DIR &= ~BIT2;
    P1REN |= BIT2;
    P1OUT |= BIT2;

    P1IFG &= ~BIT2;
    P1IE |= BIT2;
}

void config_LCD_SCREEN()
{
    // LCD Config: specify SMCLK to 8 MHz in SPI clock
    CSCTL0 = CSKEY;                 // Unlock CS registers
    CSCTL3 &= ~(BIT4|BIT5|BIT6);    // DIVS=0
    CSCTL0_H = 0;                   // Relock the CS registers

    // Graphic Library Config

    Crystalfontz128x128_Init();         // Initializes the display driver
    Crystalfontz128x128_SetOrientation(0);  // Set the LCD orientation
    Graphics_initContext(&g_sContext, &g_sCrystalfontz128x128); // Initialize a drawing context
    Graphics_setBackgroundColor(&g_sContext, GRAPHICS_COLOR_BLACK); // Set the background color to black
    Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE); // Set the foreground color to white
    GrContextFontSet(&g_sContext, &g_sFontFixed6x8); //Sets the font to be used
    Graphics_clearDisplay(&g_sContext); // force a clear screen
}

void init_programs()
{
    // Declare each "program" and add them to the program list
    Manager_Program accel = {
        .name = "Level",
        .init = accel_init,
        .run = accel_run,
        .input_handler = accel_input,
        .terminate = accel_term
    };
    program_list[0] = accel;

    Manager_Program mic = {
         .name = "Microphone",
         .init = mic_init,
         .run = mic_run,
         .input_handler = mic_input,
         .terminate = mic_term
    };
    program_list[1] = mic;

    Manager_Program rgb_light = {
          .name = "RGB Light",
          .init = light_init,
          .run = light_run,
          .input_handler = light_input,
          .terminate = light_term
    };
    program_list[2] = rgb_light;

    Manager_Program buzzer = {
          .name = "Buzzer",
          .init = buzzer_init,
          .run = buzzer_run,
          .input_handler = buzzer_input,
          .terminate = buzzer_term
    };
    program_list[3] = buzzer;

    Manager_Program light_sensor = {
          .name = "Light Sensor",
          .init = ls_init,
          .run = ls_run,
          .input_handler = ls_input,
          .terminate = ls_term
    };
    program_list[4] = light_sensor;

    // Write the power-on message to the user
    sprintf(lcd_str, "Welcome!");
    Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 24, OPAQUE_TEXT);
    sprintf(lcd_str, "Navigate left and");
    Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 34, OPAQUE_TEXT);
    sprintf(lcd_str, "right with the");
    Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 44, OPAQUE_TEXT);
    sprintf(lcd_str, "joystick!");
    Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 54, OPAQUE_TEXT);

    sprintf(lcd_str, "Press S2 to Start");
    Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 74, OPAQUE_TEXT);
    sprintf(lcd_str, "and S1 to Exit");
    Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 84, OPAQUE_TEXT);
    sprintf(lcd_str, "back to the menu!");
    Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64,94, OPAQUE_TEXT);
}

void manager_menu()
{
    uint16_t H_val, V_val;
    switch (manager_state)
    {
    case MENU:
        ADC12CTL0 |= ADC12SC;
        while ((ADC12CTL1 & ADC12BUSY)==0);
        H_val = ADC12MEM0;
        V_val = ADC12MEM1;
        bool js_threshold = (H_val > JOYSTICK_RIGHT || H_val < JOYSTICK_LEFT);
        if(!switch_menu && js_threshold)
        {
            switch_menu = true;
            Graphics_clearDisplay(&g_sContext);

            // Cycle either left or right through the list based on the joystick movement
            if(H_val > JOYSTICK_RIGHT)
            {
                if(++prog_index >= NUM_PROGRAMS) prog_index = 0;
            }
            else
            {
                prog_index = prog_index == 0 ? NUM_PROGRAMS - 1 : prog_index - 1;
            }

            Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
            // Draw Left and Right arrows
            Graphics_drawLine(&g_sContext, 105, 58, 111, 64);
            Graphics_drawLine(&g_sContext, 105, 70, 111, 64);
            Graphics_drawLine(&g_sContext, 16, 64, 22, 58);
            Graphics_drawLine(&g_sContext, 16, 64, 22, 70);
            // Print program name to the screen
            sprintf(lcd_str, program_list[prog_index].name);
            Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 64, OPAQUE_TEXT);
        }
        else if(switch_menu && !js_threshold)
        {
            // Reset menu to allow another move through the list
            switch_menu = false;
        }
        break;
    case INIT:
        Graphics_clearDisplay(&g_sContext);
        // Call initializer function
        program_list[prog_index].init(&g_sContext);
        manager_state = RUN;
        break;
    case RUN:
        // Call program run function
        program_list[prog_index].run(&g_sContext);
        break;
    case TERM:
        // Call program terminate function
        program_list[prog_index].terminate();

        // Reconfigure the ADC for the joystick in case it was altered for the program
        config_ADC_JOYSTICK();

        // Print the exited app back to the screen
        Graphics_clearDisplay(&g_sContext);
        Graphics_setForegroundColor(&g_sContext, GRAPHICS_COLOR_WHITE);
        sprintf(lcd_str, program_list[prog_index].name);
        Graphics_drawStringCentered(&g_sContext, lcd_str, AUTO_STRING_LENGTH, 64, 64, OPAQUE_TEXT);

        // Draw Left and Right arrows
        Graphics_drawLine(&g_sContext, 105, 58, 111, 64);
        Graphics_drawLine(&g_sContext, 105, 70, 111, 64);
        Graphics_drawLine(&g_sContext, 16, 64, 22, 58);
        Graphics_drawLine(&g_sContext, 16, 64, 22, 70);

        manager_state = MENU;
        break;
    default:
        manager_state = MENU;
        break;
    }
}

void test_func(Graphics_Context* context)
{
    return;
}

uint8_t test_func_2(void)
{
    return 0;
}

void test_func_3(void)
{
    return;
}

#pragma vector = PORT1_VECTOR
__interrupt void PORT1_SWITCHES_ISR(void)
{
    if(P1IFG & BIT1)
    {
        // Terminate the currently running program if S1 is pressed
        if (manager_state == RUN)
        {
            manager_state = TERM;
        }
        P1IFG &= ~BIT1;
    }
    else if(P1IFG & BIT2)
    {
        // Initialize and run the currently selected program if S2 is pressed
        if (manager_state == MENU)
        {
            manager_state = INIT;
        }
        P1IFG &= ~BIT2;
    }
}


#pragma vector = PORT3_VECTOR
__interrupt void ISR_PORT3_BP_SWITCHES(void)
{
    if(manager_state == RUN)
    {
        // Send the BP switch inputs to the program to handle independently
        program_list[prog_index].input_handler();
    }
    P3IFG &= ~(BIT0 | BIT1);
}

