#include "msp.h"
#include "motor.h"
#include "led.h"
#include "switch_utils.h"
#include "bumpers.h"
#include "side_buttons.h"

/**
 * main.c
 */
void main(void)
{
    initialize_bumpers();
    initialize_motor();
    initialize_onboard_leds();
    initialize_sidebuttons();

	WDT_A->CTL = WDT_A_CTL_PW | WDT_A_CTL_HOLD;		// stop watchdog timer
}
