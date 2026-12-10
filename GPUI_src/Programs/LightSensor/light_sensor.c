/*
 * temp.c
 *
 *  Created on: Dec 6, 2026
 *      Author: Blaine Smoot
 */
#include <GPUI_src/Programs/LightSensor/light_sensor.h>

// Main reads 2 bytes from a device via I2C
// i2c_address: Device addr in I2C
// i2c_reg: reg addr in the device
// data: data read from the device reg
int i2c_read_word(unsigned char i2c_address, unsigned char i2c_reg, unsigned int * data)
{
    unsigned char byte1, byte2;
    // Main writes frame 1
    UCB1I2CSA = i2c_address; // Setup the device address in I2c
    UCB1IFG &= ~UCTXIFG0;
    UCB1CTLW0 |= UCTR; // Main sets the R/W signal to W (writes)
    UCB1CTLW0 |= UCTXSTT; // Initiate the start signal
    while ((UCB1IFG & UCTXIFG0) == 0) {}
    UCB1TXBUF = i2c_reg; // set the reg address
    while((UCB1CTLW0 & UCTXSTT)!=0) {}
    if(( UCB1IFG & UCNACKIFG )!=0) return -1;
    UCB1CTLW0 &= ~UCTR; // Main sets the R/W signal to R (reads)
    UCB1CTLW0 |= UCTXSTT; // Initiate the start signal
    // Begin to read 1st Byte
    while ( (UCB1IFG & UCRXIFG0) == 0) {}
    byte1 = UCB1RXBUF;
    while((UCB1CTLW0 & UCTXSTT)!=0) {}
    UCB1CTLW0 |= UCTXSTP;
    while ( (UCB1IFG & UCRXIFG0) == 0) {}
    byte2 = UCB1RXBUF;
    while ( (UCB1CTLW0 & UCTXSTP) != 0) {}
    *data = ( (byte1 << 8) | (byte2 & 0xFF) ); // Received 2 bytes and put
    //them in the data
    return 0;
}

// Main writes 2 bytes from a device via I2C
// i2c_address: Device addr in I2C
// i2c_reg: reg addr in the device
// data: data writing to the device reg
int i2c_write_word(unsigned char i2c_address, unsigned char i2c_reg, unsigned int data)
{
    unsigned char byte1, byte2;
    //Put data into 2 bytes
    byte1 = (data >> 8) & 0xFF;
    byte2 = data & 0xFF;
    UCB1I2CSA = i2c_address; // Setup the device address in I2c
    UCB1CTLW0 |= UCTR; // Main sets the R/W signal to W (writes)
    UCB1CTLW0 |= UCTXSTT; // Initiate the start signal
    while ((UCB1IFG & UCTXIFG0) ==0) {}
    UCB1TXBUF = i2c_reg; // set the reg address
    while((UCB1CTLW0 & UCTXSTT)!=0) {}
    while ( (UCB1IFG & UCTXIFG0) == 0) {}
    // Main writes the 1st Byte
    UCB1TXBUF = byte1;
    while ( (UCB1IFG & UCTXIFG0) == 0) {}
    // Main writes the 2nd Byte
    UCB1TXBUF = byte2;
    while ( (UCB1IFG & UCTXIFG0) == 0) {}
    UCB1CTLW0 |= UCTXSTP; // Initiate the stop
    while ( (UCB1CTLW0 & UCTXSTP) != 0) {}
    return 0;
}



void ls_init(Graphics_Context* context)
{
    // Enable I2C communication
    UCB1CTLW0 |= UCSWRST;

    P4SEL1 |= (BIT1|BIT0);
    P4SEL0 &= ~(BIT1|BIT0);

    UCB1CTLW0 |= UCMODE_3|UCMST|UCSSEL__SMCLK;
    UCB1BRW = 64;
    UCB1CTLW0 &= ~UCSWRST;

    i2c_write_word(0x44, 0x01, 0x7604); // Configure the settings on the light sensor
}



void ls_run(Graphics_Context* context)
{
    Graphics_setForegroundColor(context, GRAPHICS_COLOR_WHITE);
    /*
     * Debugging:
    char light_str[30];
    sprintf(light_str, "Level: %d", light_level);
    Graphics_drawString(context, light_str, AUTO_STRING_LENGTH, 15, 64, OPAQUE_TEXT);
    */

    prev_level = light_level;

    i2c_read_word(0x44, 0x00, &light_level); // Read in the current light level

    // Convert the current and previous light levels to values 0-64
    int32_t rad = map(light_level, 0, 4095, 0, 64);
    int32_t clear_rad = map(prev_level, 0, 4095, 0, 64);

    // If the amount of light has decreased
    if(clear_rad - rad > 1)
    {
        Graphics_setForegroundColor(context, GRAPHICS_COLOR_BLACK);
        Graphics_Rectangle clear_rect = {62 - clear_rad, 62 - clear_rad, 66 + clear_rad, 66 + clear_rad};
        Graphics_fillRectangle(context, &clear_rect);
        //Graphics_fillCircle(context, 64, 64, clear_rad);
    }

    Graphics_fillCircle(context, 64, 64, rad); // Draw the light level based circle
}

void ls_input(void)
{
    return;
}

uint8_t ls_term(void)
{
    // Stop I2C communication
    UCB1CTLW0 |= UCTXSTP;
    UCB1CTLW0 |= UCSWRST;

    return 0;
}
