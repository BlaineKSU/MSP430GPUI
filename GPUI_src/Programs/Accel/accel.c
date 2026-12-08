/*
 * accel.c
 *
 *  Created on: Dec 1, 2026
 *      Author: Blaine Smoot
 */

#include <GPUI_src/Programs/Accel/accel.h>

void accel_init(Graphics_Context* context)
{
    // Switch to ADC input on P8.4, P8.5, and P8.6(accelerometer axes)
    P8SEL1 |= BIT4 | BIT5 | BIT6;
    P8SEL0 |= BIT4 | BIT5 | BIT6;

    ADC12CTL0 &= ~ADC12ENC; // Disable conversion to edit settings

    ADC12CTL0 = ADC12SHT0_8 | ADC12MSC | ADC12ON; // Turn up hold time (medium impedance), Multiple sample and conversion, Turn on ADC12
    ADC12CTL1 = ADC12SHP | ADC12CONSEQ_1; // Sample and hold pulse mode (Defines sample rate via a timer), Convert sequence of channels (5, 6, 7)

    ADC12MCTL2 = ADC12INCH_5; // ADC12MEM2 = Z
    ADC12MCTL3 = ADC12INCH_6; // ADC12MEM2 = Y
    ADC12MCTL4 = ADC12INCH_7 | ADC12EOS; // ADC12MEM2 = X + end sampling and restart
    ADC12MCTL1 &= ~ADC12EOS; // Remove the end sampling flag set early by the menu joystick config

    ADC12CTL0 |= ADC12ENC;  // Re-enable conversion
}

void accel_run(Graphics_Context* context)
{
    /*
     * Debugging stuff:
     *
    sprintf(accel_str, "X: %d", rect_x);
    Graphics_drawString(context, accel_str, AUTO_STRING_LENGTH, 15, 54, OPAQUE_TEXT);

    sprintf(accel_str, "Y: %d", rect_y);
    Graphics_drawString(context, accel_str, AUTO_STRING_LENGTH, 15, 64, OPAQUE_TEXT);

    sprintf(accel_str, "Z: %d", rect_size);
    Graphics_drawString(context, accel_str, AUTO_STRING_LENGTH, 15, 74, OPAQUE_TEXT);
    */

    // Draw cross through the center
    Graphics_Rectangle crossV = {63, 16, 65, 112};
    Graphics_Rectangle crossH = {16, 63, 112, 65};

    Graphics_setForegroundColor(context, GRAPHICS_COLOR_GREEN);

    Graphics_drawRectangle(context, &crossV);
    Graphics_drawRectangle(context, &crossH);

    // map the ADC values to pixel values using helper function
    int rect_x = map(accel_x - offset_x, X_MIN, X_MAX, 0, 128) - RECT_SIZE/2;
    int rect_y = 128 - map(accel_y - offset_y, Y_MIN, Y_MAX, 0, 128) - RECT_SIZE/2;

    Graphics_setForegroundColor(context, GRAPHICS_COLOR_WHITE); // Set the foreground color to white

    // Draw gyro "bubble"
    Graphics_Rectangle gyro_rect = {rect_x, rect_y, rect_x + RECT_SIZE, rect_y + RECT_SIZE};
    Graphics_fillRectangle(context, &gyro_rect);

    // Slow down the redrawing
    __delay_cycles(100000);

    ADC12CTL0 |= ADC12SC;   // Start ADC sample and conversion
    while(ADC12CTL1 & ADC12BUSY);   // Wait until conversion is done

    // Save off converted values
    accel_x = ADC12MEM4;
    accel_y = ADC12MEM3;
    accel_z = ADC12MEM2;


    // Clear the old rectangle off the screen
    Graphics_setForegroundColor(context, GRAPHICS_COLOR_BLACK);
    Graphics_fillRectangle(context, &gyro_rect);


}

void accel_input(void)
{
    if(P3IFG & BIT0)
    {
        // Calculate distance from rectangle to center of the screen to center the rectangle
        offset_x = accel_x - (X_MIN+X_MAX)/2;
        offset_y = accel_y  - (Y_MIN+Y_MAX)/2;
    }
}

uint8_t accel_term(void)
{
    // Switch off ADC input for the accelerometer
    P8SEL1 &= ~(BIT4 | BIT5 | BIT6);
    P8SEL0 &= ~(BIT4 | BIT5 | BIT6);

    return 0;
}
