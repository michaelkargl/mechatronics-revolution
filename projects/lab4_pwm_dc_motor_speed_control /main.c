/******************************************************************************
 * The Mechatronics Revolution: Fundamentals and Core Concepts
 * Code Template for Lab Assignment 4
 *
 * Note: Create a new project as described in Lab Assignment 1.
 * After including the DriverLib library in your project settings,
 * you can use this template to design your program for Lab Assignment 4. 
 *
 * This template follows the steps described in the Software Architecture
 * section (Section 4.6) of the Lab Assignment 4 document.
*******************************************************************************/

/* Include header files */
#include "stdio.h"
#include "driverlib.h"
#include "mechrev.h"
#include "pins.h"
#include "side_buttons.h"
#include "bumpers.h"
#include "switch_utils.h"

/* Macros */

/* Define macros and function prototypes if needed */

/* Define configuration structs if needed */

/* Declare global variables if needed */


/* Main program */
void main(void)
{
    /* Stop Watchdog Timer */
    WDT_A_holdTimer();

    /* Call the mechrev_setup function included in the mechrev.h header file */
    mechrev_setup();

    /* Initialize GPIOs P1.1 and P1.4 for PushButtons (S1 and S2 switches) */
    initialize_sidebuttons();
    initialize_bumpers();

    /* Initialize GPIOs P1.6 and P1.7 for Motor Driver IC Enable Pins */

    /* Initialize GPIOs P2.4, P2.5, P2.6 and P2.7 for PWM functionality  */

    /* Initialize Timer A0 to generate PWM signals */

    /* Declare local variables if needed */

    /* Call the initialization grading macro */
    MACRO_LAB4_INIT();

    while(1)
    {

        printf("| ");
        if (is_switch_high(SWITCH_LEFT_PORT, SWITCH_LEFT_PIN)) {
            printf("1");
        }
        if (is_switch_low(SWITCH_LEFT_PORT, SWITCH_LEFT_PIN)) {
            printf("0");
        }
        if (is_switch_high(SWITCH_BUMPER_PORT, SWITCH_BUMPER5)) {
            printf("1");
        }
        if (is_switch_low(SWITCH_BUMPER_PORT, SWITCH_BUMPER5)) {
            printf("0");
        }
        if (is_switch_high(SWITCH_BUMPER_PORT, SWITCH_BUMPER4)) {
            printf("1");
        }
        if (is_switch_low(SWITCH_BUMPER_PORT, SWITCH_BUMPER4)) {
            printf("0");
        }
        printf(" | ");

        /* Design a Polling process to detect PushButtons press and adjust the PWM duty cycles accordingly */

            /* Note: Call the event grading macro after changing PWMs */
            MACRO_LAB4_EVENT();
    }
}
