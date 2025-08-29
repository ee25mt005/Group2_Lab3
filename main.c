#include <stdint.h>
#include "tm4c123gh6pm.h"

int main(void) {
    SYSCTL_RCGCGPIO_R |= 0x20;      // Enable clock for Port F
    while ((SYSCTL_PRGPIO_R & 0x20) == 0); // Wait until Port F is ready

    GPIO_PORTF_LOCK_R = 0x4C4F434B; // Unlock PF0
    GPIO_PORTF_CR_R |= 0x1F;        // Allow configuration for PF0–PF4

    GPIO_PORTF_DIR_R |= 0x02;       // PF1 (Red LED) as output
    GPIO_PORTF_DIR_R &= ~0x10;      // PF4 (SW1) as input

    GPIO_PORTF_DEN_R |= 0x12;       // Enable digital I/O for PF1 and PF4
    GPIO_PORTF_PUR_R |= 0x10;       // Enable pull-up resistor on PF4

    while (1) {
        if ((GPIO_PORTF_DATA_R & 0x10) == 0) {
            GPIO_PORTF_DATA_R |= 0x02;   // Switch pressed → Red LED ON
        } else {
            GPIO_PORTF_DATA_R &= ~0x02;  // Switch not pressed → Red LED OFF
        }
    }
}
