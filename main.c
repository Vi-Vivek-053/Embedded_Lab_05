#include <stdint.h>
#include <stdbool.h>
#include "tm4c123gh6pm.h"

#define RED_LED (1U << 1)        // PF1 = Red LED
#define STCTRL_ENABLE (1U << 0)  // SysTick ENABLE bit

int main(void)
{
    SYSCTL_RCGC2_R |= 0x20;              // Enable clock to Port F
    GPIO_PORTF_LOCK_R = 0x4C4F434B;      // Unlock GPIOCR register
    GPIO_PORTF_CR_R   = 0x1F;            // Commit PF0-PF4
    GPIO_PORTF_DEN_R  = 0x1F;            // Digital enable PF0-4
    GPIO_PORTF_DIR_R  = 0x0E;            // PF1, PF2, PF3 outputs
    GPIO_PORTF_PUR_R  = 0x11;            // Pull-up for PF0, PF4

    // SysTick setup
    NVIC_ST_CTRL_R = 0;                  // Disable SysTick during setup
    NVIC_ST_RELOAD_R = 8000000 - 1;      // 0.5 sec delay
    NVIC_ST_CURRENT_R = 0;               // Clear current value
    NVIC_ST_CTRL_R = (1 << 2) | STCTRL_ENABLE; // Enable SysTick, use system clock, no interrupt

    while(1)
    {
        // Wait for COUNTFLAG to be set
        while((NVIC_ST_CTRL_R & (1 << 16)) == 0);

        // Toggle Red LED
        GPIO_PORTF_DATA_R ^= RED_LED;
    }
}
