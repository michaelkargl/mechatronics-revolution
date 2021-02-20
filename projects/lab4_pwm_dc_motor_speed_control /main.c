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
#include "motor.h"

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

    /* Setup environment */
    initialize_sidebuttons();
    initialize_bumpers();
    initialize_motor();

    /* Declare local variables if needed */

    /* Call the initialization grading macro */
    MACRO_LAB4_INIT();

    int_fast8_t speed_percent = 0;
    while(1)
    {

        printf("| S1:");
        if (is_switch_low(SWITCH_BUMPER_PORT, SWITCH_BUMPER5)) {
            speed_percent = (speed_percent + 1) % 100;
            turn_motor(BRUSHED_DC_RIGHT, FORWARD, speed_percent);
            printf("1");
        }
        if (is_switch_high(SWITCH_BUMPER_PORT, SWITCH_BUMPER5)) {
            stop_motor(BRUSHED_DC_RIGHT);
            printf("0");
        }
        printf(" S2:");
        if (is_switch_low(SWITCH_BUMPER_PORT, SWITCH_BUMPER4)) {
            speed_percent = (speed_percent + 1) % 100;
            turn_motor(BRUSHED_DC_RIGHT, BACKWARD, speed_percent);
            printf("1");
        }
        if (is_switch_high(SWITCH_BUMPER_PORT, SWITCH_BUMPER4)) {
            printf("0");
            stop_motor(BRUSHED_DC_RIGHT);
        }
        printf(" | ");

        /* Design a Polling process to detect PushButtons press and adjust the PWM duty cycles accordingly */

            /* Note: Call the event grading macro after changing PWMs */
            MACRO_LAB4_EVENT();
    }
}
