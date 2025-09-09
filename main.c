#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"


#define RED_LED   (1U << 1)    // PF1 = Red LED
#define BLUE_LED  (1U << 2)    // PF2 = Blue LED
#define SW1       (1U << 4)    // PF4 = Switch 1

#define STCTRL_ENABLE (1U << 0)  // SysTick ENABLE bit

int main(void)
{

    SYSCTL_RCGC2_R |= 0x20;
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R   = 0x1F;
    GPIO_PORTF_DEN_R  = 0x1F;
    GPIO_PORTF_DIR_R  = 0x0E;            // PF1, PF2, PF3 = outputs
    GPIO_PORTF_PUR_R  = 0x11;            // Enable pull-up for PF0, PF4


    NVIC_ST_CTRL_R = 0;
    NVIC_ST_RELOAD_R = 16000000 - 1;     // 1 second (at 16 MHz)
    NVIC_ST_CURRENT_R = 0;
    NVIC_ST_CTRL_R = (1 << 2) | STCTRL_ENABLE; // Enable SysTick with system clock

    while(1)
    {

        if(NVIC_ST_CTRL_R & (1 << 16))   // When COUNTFLAG = 1 (every 1 sec)
        {
            GPIO_PORTF_DATA_R ^= RED_LED; // Toggle RED LED
        }


        if((GPIO_PORTF_DATA_R & SW1) == 0)   // Switch pressed
        {
            GPIO_PORTF_DATA_R |= BLUE_LED;   // Turn ON Blue LED
        }
        else
        {
            GPIO_PORTF_DATA_R &= ~BLUE_LED;  // Turn OFF Blue LED
        }
    }
}
