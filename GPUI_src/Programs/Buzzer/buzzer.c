/*
 * buzzer.c
 *
 *  Created on: Dec 6, 2026
 *      Author: Blaine Smoot
 */

#include "buzzer.h"

const char notes[13][4] = { "C4 ", "C#4", "D4 ", "D#4", "E4 ", "F4 ", "F#4", "G4 ", "G#4", "A4 ", "A#4", "B4 ", "B#4" };
char buzz_str[30];

void buzzer_init(Graphics_Context* context)
{
    // Set up P2.7 for PWM
    P2DIR |= BIT7;
    P2SEL1 &= ~BIT7;
    P2SEL0 |= BIT7;

    // Set up Timer B channel 0 for PWM out on CCR6(TB0.6)
    TB0CCR0 = 73;               // 440 Hz for A4
    TB0CCR6 = 36;               // 50% duty cycle for volume
    TB0CTL = TBCLR;             // Clear Timer
    TB0CTL |= TBSSEL__ACLK;     // 32.768 kHz clock
    TB0CTL |= MC__UP;           // mode = compare control UP
    TB0CCTL6 = OUTMOD_7;        // Output Mode 3, Reset/Set Mode


    buzz_freq = 73;
    buzz_vol = buzz_freq >> 1; // divide by 2

    // Write the power-on message to the user
    sprintf(buzz_str, "Use the Buttons");
    Graphics_drawStringCentered(context, buzz_str, AUTO_STRING_LENGTH, 64, 54, OPAQUE_TEXT);
    sprintf(buzz_str, "on the BoosterPack");
    Graphics_drawStringCentered(context, buzz_str, AUTO_STRING_LENGTH, 64, 64, OPAQUE_TEXT);
    sprintf(buzz_str, "to change the tone!");
    Graphics_drawStringCentered(context, buzz_str, AUTO_STRING_LENGTH, 64, 74, OPAQUE_TEXT);

    note_idx = 9;
}

void buzzer_run(Graphics_Context* context)
{
    sprintf(buzz_str, "Note: %s", notes[note_idx]);
    Graphics_drawString(context, buzz_str, AUTO_STRING_LENGTH, 28, 94, OPAQUE_TEXT);
    debounce = true;
    return;
}

void buzzer_input(void)
{
    if(P3IFG & BIT1 && debounce)
    {
        buzz_freq += 5; // Increasing length of timer decreases frequency
        note_idx--; // Increase position in string array
        if (note_idx == 4) buzz_freq += 5; // adjust for drift
        if (buzz_freq > 123)
        {
            buzz_freq = 63; // cycle to the bottom
            note_idx = 11;
        }
        debounce = false;
    }
    else if(P3IFG & BIT0 && debounce)
    {
        buzz_freq -= 5; // Decreasing length of timer increases frequency
        note_idx++; // Increase position in string array
        if (note_idx == 5) buzz_freq -= 5; // adjust for drift
        if (buzz_freq < 63)
        {
            buzz_freq = 123; // cycle to the top
            note_idx = 0;
        }
        debounce = false;
    }
    TB0CCR0 = buzz_freq; // set the PWM CCR to the variable
    buzz_vol = buzz_freq >> 1; // divide by 2
    TB0CCR6 = buzz_vol; // set PWM duty cycle(volume)
    return;
}

uint8_t buzzer_term(void)
{
    // Set up P2.7 for PWM
    P2DIR &= ~BIT7;
    P2SEL1 &= ~BIT7;
    P2SEL0 &= ~BIT7;

    return 0;
}
