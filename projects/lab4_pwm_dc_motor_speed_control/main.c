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


static void _delay(int ticks) {
    int i = 0;
    for (i = 0; i < 5000; i++);
}

/* Main program */
void main(void)
{
    /* Stop Watchdog Timer */
    WDT_A_holdTimer();

    /* Call the mechrev_setup function included in the mechrev.h header file */
    mechrev_setup();

    /* Setup environment */
    //initialize_sidebuttons();
    //initialize_bumpers();
    initialize_motor();

    /* Declare local variables if needed */

    /* Call the initialization grading macro */
    MACRO_LAB4_INIT();

    int_fast8_t speed_percent = 0;
    while(1)
    {
        for(speed_percent = 0; speed_percent <= 100; speed_percent++) {
            set_motor_speed(FORWARD, speed_percent);
            _delay(5000);
        }

        for(speed_percent = 0; speed_percent <= 100; speed_percent++) {
            set_motor_speed(BACKWARD, speed_percent);
            _delay(5000);
        }

        /* Design a Polling process to detect PushButtons press and adjust the PWM duty cycles accordingly */

            /* Note: Call the event grading macro after changing PWMs */
            MACRO_LAB4_EVENT();
    }
}
