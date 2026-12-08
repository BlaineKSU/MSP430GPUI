#include "GPUI_src/manager.h"


/**
 * main.c
 */
int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;   //Stop Watchdog Timer
    PM5CTL0 &= ~LOCKLPM5;       //Disable GPIO power-on default high impedance mode

    config_basic_hardware();
    init_programs();

    while(1)
    {
        manager_menu();
    }


    return 0;
}
