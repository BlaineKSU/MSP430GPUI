/*
 * microphone.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Blaine Smoot
 */

#include "microphone.h"

void mic_init(Graphics_Context* context)
{

    // Setup ADC
    P9SEL1 |= BIT3;
    P9SEL0 |= BIT3;

    ADC12CTL0 &= ~ADC12ENC;

    // Reduce Sample and Hold time due to low impedance of mic
    ADC12CTL0 = ADC12SHT0_0 | ADC12ON;
    ADC12CTL1 = ADC12SHP | ADC12CONSEQ_2 | ADC12SSEL_0 | ADC12SHS_1;

    // Set ADC12MEM0 to read in mic level and end conversion
    ADC12CTL2 = ADC12RES__12BIT;
    ADC12MCTL0 = ADC12INCH_11 | ADC12EOS;

    ADC12IER0 = 0;  // Ensure ADC interrupts are disabled so DMA trigger functions


    // Setup DMA
    DMA0CTL &= ~DMAEN;
    DMACTL4 |= DMARMWDIS; // Wait for CPU read/write to be over before transferring
    DMACTL0 = DMA0TSEL__ADC12IFG;   // Set transfer to trigger on ADC finished conversion flag
    DMA0CTL = DMADSTINCR_3 | DMASRCINCR_0 | DMADT_4 | DMASWDW | DMAIE;  // Incr Dst Addr, Fixed Src Addr, Repeated single transfer, 16 bit src and dst, interrupt enable when full

    __data20_write_long((uintptr_t)&DMA0SA, (uintptr_t) &ADC12MEM0);        // Set source for data transfer
    __data20_write_long((uintptr_t) &DMA0DA, (uintptr_t)audio_buffer);    // Set destination for data transfer

    DMA0SZ = BUFF_COUNT; // Set num of items to transfer

    // Pulse DMA level trigger then switch back to edge trigger to clear out any initial ADC value
    DMA0CTL |= DMALEVEL; // AI assisted debugging (Google Gemini Dec. 6th 2026)
    DMA0CTL |= DMAEN;
    DMA0CTL &= ~DMALEVEL;

    ADC12CTL0 |= ADC12ENC;  // Start ADC12 Conversions

    // Setup Timer A
    TA0CCR0 = 1000;             // 125 us for 8 kHz sample rate
    TA0CCR1 = 500;              // 62.5 us LOW and 62.5 us HIGH
    TA0CTL = TACLR;             // Clear Timer
    TA0CTL |= TASSEL__SMCLK;    // 8 MHz clock
    TA0CTL |= MC__UP;           // mode = compare control UP
    TA0CCTL1 = OUTMOD_3;        // Output Mode 3, Set/Reset Mode
}

void mic_run(Graphics_Context* context)
{
    // If DMA transfer complete and pending operation
    if(measured) {
        // Erase previously drawn circle
        Graphics_setForegroundColor(context, GRAPHICS_COLOR_BLACK);
        Graphics_drawCircle(context, 64, 64, vol/5);

        // Loop through samples and calculate volume
        int32_t i;
        for (i = 0; i < BUFF_COUNT; i++) {
            vol += abs((int32_t)audio_buffer[i] - 2048); // Add all deviations from silent (2048)
        }
        vol /= BUFF_COUNT;  // Average the values
        measured = false;   // Wait for next DMA transfer completion

        // Draw circle with radius based on computed volume
        Graphics_setForegroundColor(context, GRAPHICS_COLOR_WHITE);
        Graphics_drawCircle(context, 64, 64, vol/5);
    }
    /*
     * Debugging:
    sprintf(mic_str, "Level: %d", vol);
    Graphics_setForegroundColor(context, GRAPHICS_COLOR_WHITE);
    Graphics_drawString(context, mic_str, AUTO_STRING_LENGTH, 15, 64, OPAQUE_TEXT);
    */
}

void mic_input(void)
{
    return; // No need to handle any inputs
}


uint8_t mic_term(void)
{
    // Disable the microphone ADC
    P9SEL1 &= ~BIT3;
    P9SEL0 &= ~BIT3;

    // Disable DMA
    DMA0CTL &= ~DMAEN;

    // Turn ADC off and remove channel from MEM0 to hand off to manager
    ADC12CTL0 &= ~ADC12ENC;
    ADC12MCTL0 &= ~(ADC12INCH_11 | ADC12EOS);
    ADC12CTL0 &= ~ADC12ON;

    return 0;
}


#pragma vector = DMA_VECTOR
__interrupt void DMA_ISR(void) {
    // Check that it was DMA Channel 0 that triggered the interrupt
    if (DMAIV == DMAIV_DMA0IFG) {
        measured = true; // Transfer is complete
    }
}



