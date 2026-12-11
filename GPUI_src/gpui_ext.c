/*
 * gpui_ext.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Blaine Smoot
 */

#include "gpui_ext.h"

// This is a copy of the "map" function in stdlib
int32_t map(int32_t in_num, int32_t in_min, int32_t in_max, int32_t out_min, int32_t out_max)
{
    return (int32_t)(((float)in_num - (float)in_min) * ((float)out_max - (float)out_min) / ((float)in_max - (float)in_min) + (float)out_min);
}

// Returns the number of base-10 digits in a given integer
uint16_t get_num_digits(uint16_t num)
{
    uint16_t cnt = 0;
    while(num > 0)
    {
        num /= 10;
        cnt++;
    }

    return cnt;
}
