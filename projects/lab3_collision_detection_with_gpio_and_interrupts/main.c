/******************************************************************************
 * The Mechatronics Revolution: Fundamentals and Core Concepts
 * Code Template for Lab Assignment 3
 *
 * Note: Create a new project as described in Lab Assignment 1.
 * After including the DriverLib library in your project settings,
 * you can use this template to design your program for Lab Assignment 3. 
 *
 * This template follows the steps described in the Software Architecture
 * section (Section 3.6) of the Lab Assignment 3 document.
 *
 * Grading Notes:
 * MACRO_LAB3_INIT:
 *    You must call this initialization grading macro after initializing all the
 *    GPIOs and peripherals in your code (right before the main while(1) loop).
 * MACRO_LAB3_EVENT:
 *    You must call MACRO_LAB3_EVENT() right after turning on LED1, and after
 *    changing the color of LED2 (but not anywhere else in the code).
 *    Note that when you are changing LED2 color at some part of the code, you should call
 *    the macro only once after changing all the associated GPIOs. Make sure that you call
 *    the macro BEFORE clearing the PORT4 ISR interrupt flag (used for detecting bump
 *    sensors presses), otherwise the generated grading output will not be correct.
*******************************************************************************/

/* Include header files */
#include "driverlib.h"
#include "mechrev.h"
#include "stdio.h"

#define LED_RED_PORT GPIO_PORT_P1
#define LED_RED_PIN GPIO_PIN0
#define SWITCH_S1_PORT GPIO_PORT_P1
#define SWITCH_S1_PIN GPIO_PIN1
#define SWITCH_S2_PORT GPIO_PORT_P1
#define SWITCH_S2_PIN GPIO_PIN4

/* Define macros and function prototypes if needed */
bool is_button_pressed(uint_fast8_t port, uint_fast16_t pin);
bool toggle_led(uint_fast8_t port, uint_fast16_t pin, bool state);
void switch_debounce();
static bool is_led_turned_on(uint_fast8_t port, uint_fast16_t pin);

/** @brief Initialize GPIOs for PushButtons (S1 and S2 switches) */
void initialize_pushbuttons();
/** @brief Initialize GPIOs for LED2 */
void initialize_rgb_leds();
/** @brief Initialize GPIOs LED1 */
void initialize_red_led();
/* @brief Initialize GPIOs for Bump Sensors */
void initialize_bump_sensors();
/* @brief Enable interrupts for Bump Sensors' GPIOs */
void enable_bump_sensor_interrupts();

/* Declare global and volatile variables if needed */



/* Main program */
void main(void)
{
    /* Stop Watchdog Timer */
    WDT_A_holdTimer();

    /* Call the mechrev_setup function included in the mechrev.h header file */
    mechrev_setup();

    initialize_pushbuttons();
    initialize_rgb_leds();
    initialize_red_led();
    initialize_bump_sensors();
    enable_bump_sensor_interrupts();

    /* Declare local variables if needed */

    /* Grading macro for after initializing all the GPIOs and peripherals */
    MACRO_LAB3_INIT();

    bool current_led_state = is_led_turned_on(LED_RED_PORT, LED_RED_PIN);
    while(1)
    {
        bool desired_led_state = is_button_pressed(SWITCH_S1_PORT, SWITCH_S1_PIN) || is_button_pressed(SWITCH_S2_PORT, SWITCH_S2_PIN);
        if (current_led_state != desired_led_state) {

            if(current_led_state = toggle_led(LED_RED_PORT, LED_RED_PIN, desired_led_state)) {
                /* Grading macro called right after turning ON LED1 */
                MACRO_LAB3_EVENT();
            }
        }
    }
}


/* Interrupt Service Routine for PORT4 to handle Bump Sensors */
void PORT4_IRQHandler(void)
{
    /* Check the interrupt status */

    /* Change the color of LED2 according to the interrupt status */

        /* Note: Call the event grading macro after changing the color of LED2 */
        MACRO_LAB3_EVENT();

    /* Clear the PORT4 interrupt flag */
}

void initialize_pushbuttons() {
    printf("Initializing GPIOs for PushButtons.\n");
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_S1_PORT, SWITCH_S1_PIN);
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_S2_PORT, SWITCH_S2_PIN);
}

void initialize_rgb_leds() {
    printf("Initializing GPIOs for LED2 (rgb).\n");

    /// Initialize GPIOs P2.0, P2.1 and P2.2 for LED2
}
void initialize_red_led() {
    printf("Initializing GPIOs for LED1 (red).\n");
    MAP_GPIO_setAsOutputPin(LED_RED_PORT, LED_RED_PIN);

    toggle_led(LED_RED_PORT, LED_RED_PIN, false);
}
void initialize_bump_sensors() {
    printf("Initializing GPIOs for bump sensors.\n");
    /* Initialize GPIOs P4.0, P4.2, P4.3, P4.5, P4.6 and P4.7 for Bump Sensors */
}

void enable_bump_sensor_interrupts() {
    /* Enable interrupts for Bump Sensors' GPIOs */
    printf("Enabling bump sensor interrupts.\n");
}

void switch_debounce() {
    // TODO: Replace with better way of debouncing
    int i;
    for (i=0; i<10000; i++);
}

static bool is_led_turned_on(uint_fast8_t port, uint_fast16_t pin) {
    return MAP_GPIO_getInputPinValue(port, pin) == GPIO_INPUT_PIN_HIGH;
}

bool is_button_pressed(uint_fast8_t port, uint_fast16_t pin) {
    // Assuming we use pull-up resistors
    return MAP_GPIO_getInputPinValue(port, pin) == GPIO_INPUT_PIN_LOW;
    switch_debounce();
}

bool toggle_led(uint_fast8_t port, uint_fast16_t pin, bool state) {
    if (state) {
        MAP_GPIO_setOutputHighOnPin(port, pin);
    } else {
        MAP_GPIO_setOutputLowOnPin(port, pin);
    }

    return state;
}

