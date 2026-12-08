/*
 * rgb_light.c
 *
 *  Created on: Dec 6, 2026
 *      Author: Blaine Smoot
 */

#include "rgb_light.h"

void light_init(Graphics_Context* context)
{
    // RED CONTROL SETUP
    // Set up P2.6 for PWM output
    P2DIR |= BIT6;
    P2SEL1 &= ~BIT6;
    P2SEL0 |= BIT6;

    // Set up Timer B channel 0 for PWM out on CCR5(TB0.5)
    TB0CCR0 = 999;              // 8 kHz arbitrarily
    TB0CCR5 = 500;              // 50% duty cycle
    TB0CTL = TBCLR;             // Clear Timer
    TB0CTL |= TBSSEL__SMCLK;    // 8 MHz clock
    TB0CTL |= MC__UP;           // mode = compare control UP
    TB0CCTL5 = OUTMOD_7;        // Output Mode 3, Reset/Set Mode

    // GREEN CONTROL SETUP
    // Set up P3.3 for PWM output
    P3DIR |= BIT3;
    P3SEL1 |= BIT3;
    P3SEL0 &= ~BIT3;

    // Set up Timer A channel 1 for PWM out on CCR1(TA1.1)
    TA1CCR0 = 999;              // 8 kHz arbitrarily
    TA1CCR1 = 500;              // 50% duty cycle
    TA1CTL = TACLR;             // Clear Timer
    TA1CTL |= TASSEL__SMCLK;    // 8 MHz clock
    TA1CTL |= MC__UP;           // mode = compare control UP
    TA1CCTL1 = OUTMOD_7;        // Output Mode 3, Reset/Set Mode

    // BLUE CONTROL SETUP
    // Set up P3.6 for PWM output
    P3DIR |= BIT6;
    P3SEL1 |= BIT6;
    P3SEL0 &= ~BIT6;

    // Set up Timer B channel 0 for PWM out on CCR2(TB0.2)
    // TB0CCR0 already set to 8 kHz
    TB0CCR2 = 500;              // 50% duty cycle
    TB0CTL = TBCLR;             // Clear Timer
    TB0CTL |= TBSSEL__SMCLK;    // 8 MHz clock
    TB0CTL |= MC__UP;           // mode = compare control UP
    TB0CCTL2 = OUTMOD_7;        // Output Mode 3, Reset/Set Mode

    char light_str[30];

    // Write the power-on message to the user
    sprintf(light_str, "Use the Joystick");
    Graphics_drawStringCentered(context, light_str, AUTO_STRING_LENGTH, 64, 54, OPAQUE_TEXT);
    sprintf(light_str, "to control the color");
    Graphics_drawStringCentered(context, light_str, AUTO_STRING_LENGTH, 64, 64, OPAQUE_TEXT);
    sprintf(light_str, "of the RGB light!");
    Graphics_drawStringCentered(context, light_str, AUTO_STRING_LENGTH, 64, 74, OPAQUE_TEXT);
}

void light_run(Graphics_Context* context)
{
    ADC12CTL0 |= ADC12SC;
    while ((ADC12CTL1 & ADC12BUSY)==0);
    int32_t H_val = ADC12MEM0;
    int32_t V_val = ADC12MEM1;

    uint32_t red_dist = (uint32_t)((H_val-RED_Y)*(H_val-RED_X)) + (uint32_t)((V_val-RED_Y)*(V_val-RED_Y)); // Avoid sqrt because its slow
    uint32_t green_dist = (uint32_t)((H_val-GREEN_X)*(H_val-GREEN_X)) + (uint32_t)((V_val-GREEN_Y)*(V_val-GREEN_Y));
    uint32_t blue_dist = (uint32_t)((H_val-BLUE_X)*(H_val-BLUE_X)) + (uint32_t)((V_val-BLUE_Y)*(V_val-BLUE_Y));

    uint32_t red_pwm = map(red_dist, 0, MAX_DIST, 0, 1000);
    uint32_t green_pwm = map(green_dist, 0, MAX_DIST, 0, 1000);
    uint32_t blue_pwm = map(blue_dist, 0, MAX_DIST, 0, 1000);


    TB0CCR5 = red_pwm;
    TA1CCR1 = green_pwm;
    TB0CCR2 = blue_pwm;
}



void light_input(void)
{
    return;
}
uint8_t light_term(void)
{
    // RED RESET
    P2DIR &= ~BIT6;
    P2SEL1 &= ~BIT6;
    P2SEL0 &= ~BIT6;

    // GREEN RESET
    P3DIR &= ~BIT3;
    P3SEL1 &= ~BIT3;
    P3SEL0 &= ~BIT3;

    // BLUE RESET
    P3DIR &= ~BIT6;
    P3SEL1 &= ~BIT6;
    P3SEL0 &= ~BIT6;

    return 0;
}

