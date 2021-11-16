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


/* Declare global variables if needed */
static uint_fast8_t _speed_steps_percent[] = { 33, 66, 100 };
static uint_fast8_t _current_speed_step;
static uint_fast8_t _current_speed_percent;


static void _next_speed_step() {
    int step_count = sizeof(_speed_steps_percent) / sizeof(_speed_steps_percent[0]);
    _current_speed_step = (_current_speed_step + 1) % step_count;
    _current_speed_percent = _speed_steps_percent[_current_speed_step];
}

static bool _is_left_button_pressed() {
    return is_switch_low(SWITCH_LEFT_PORT, SWITCH_LEFT_PIN);
    // return is_switch_low(SWITCH_BUMPER_PORT, SWITCH_BUMPER5);
}

static bool _is_right_button_pressed() {
    return is_switch_low(SWITCH_RIGHT_PORT, SWITCH_RIGHT_PIN);
    //return is_switch_low(SWITCH_BUMPER_PORT, SWITCH_BUMPER4);
}

static bool _spin_while_left_button_pressed() {
    set_motor_speed(FORWARD, _current_speed_percent);

    while (_is_left_button_pressed()) {
        /* Note: Call the event grading macro after changing PWMs */
        MACRO_LAB4_EVENT();
    }
    switch_debounce();

    set_motor_speed(FORWARD, 0);

    _next_speed_step();
}

static bool _spin_while_right_button_pressed() {
    set_motor_speed(BACKWARD, _current_speed_percent);

    while (_is_right_button_pressed()) {
        /* Note: Call the event grading macro after changing PWMs */
        MACRO_LAB4_EVENT();
    }
    switch_debounce();

    set_motor_speed(BACKWARD, 0);

    _next_speed_step();
}

/* Main program */
void main(void)
{
    /* Stop Watchdog Timer */
    WDT_A_holdTimer();

    /* Call the mechrev_setup function included in the mechrev.h header file */
    mechrev_setup();

    /* Setup environment */
    initialize_sidebuttons();
    //initialize_bumpers();
    initialize_motor();

    /* Declare local variables if needed */

    /* Call the initialization grading macro */
    MACRO_LAB4_INIT();


    while(1)
    {
        /* Polling process to detect PushButtons press and adjusting the PWM duty cycles accordingly
         * Using Else-if to make sure that only pwm direction is rendered at a time
         */
        if (_is_left_button_pressed()) {
            _spin_while_left_button_pressed();
            switch_debounce();
        } else if (_is_right_button_pressed()) {
            _spin_while_right_button_pressed();
            switch_debounce();
        }
    }
}
