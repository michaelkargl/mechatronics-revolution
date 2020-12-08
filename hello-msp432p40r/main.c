#include "msp.h"
#include "stdio.h"


void greet(int counter, char* greeting, char* greetee) {
    printf("%i> %s %s\n", counter, greeting, greetee);
}

/**
 * main.c
 */
void main(void)
{
    int counter;
    for(counter = 10; counter > 0; counter--) {
        greet(counter, "Hello", "MSP432P40R");
    }

	WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;		// stop watchdog timer
}
