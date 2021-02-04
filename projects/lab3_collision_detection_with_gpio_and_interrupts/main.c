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

// LED_RED
#define LED_RED_PORT GPIO_PORT_P1
#define LED_RED_PIN GPIO_PIN0
// LED_RGB
#define LED_RGB_PORT GPIO_PORT_P2
#define LED_RGB_RED_PIN GPIO_PIN0
#define LED_RGB_GREEN_PIN GPIO_PIN1
#define LED_RGB_BLUE_PIN GPIO_PIN2
// SWITCH_S1
#define SWITCH_S1_PORT GPIO_PORT_P1
#define SWITCH_S1_PIN GPIO_PIN1
// SWITCH_S2
#define SWITCH_S2_PORT GPIO_PORT_P1
#define SWITCH_S2_PIN GPIO_PIN4
// SWITCH_BUMPERS
#define SWITCH_BUMPER_PORT GPIO_PORT_P4
#define SWITCH_BUMPER_PORT_INT INT_PORT4
#define SWITCH_BUMPER0 GPIO_PIN0
#define SWITCH_BUMPER1 GPIO_PIN2
#define SWITCH_BUMPER2 GPIO_PIN3
#define SWITCH_BUMPER3 GPIO_PIN5
#define SWITCH_BUMPER4 GPIO_PIN6
#define SWITCH_BUMPER5 GPIO_PIN7
#define SWITCH_BUMPER_RED_LEFT SWITCH_BUMPER0
#define SWITCH_BUMPER_RED_RIGHT SWITCH_BUMPER5
#define SWITCH_BUMPER_GREEN_LEFT SWITCH_BUMPER1
#define SWITCH_BUMPER_GREEN_RIGHT SWITCH_BUMPER4
#define SWITCH_BUMPER_BLUE_LEFT SWITCH_BUMPER2
#define SWITCH_BUMPER_BLUE_RIGHT SWITCH_BUMPER3
#define SWITCH_BUMPERS_RED SWITCH_BUMPER_RED_LEFT | SWITCH_BUMPER_RED_RIGHT
#define SWITCH_BUMPERS_GREEN SWITCH_BUMPER_GREEN_LEFT | SWITCH_BUMPER_GREEN_RIGHT
#define SWITCH_BUMPERS_BLUE SWITCH_BUMPER_BLUE_LEFT | SWITCH_BUMPER_BLUE_RIGHT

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
    // TODO: This was just a playground for testing out interrupts => redo
    // TODO: Call grading macro at the right time

    /* Check the interrupt status */
    uint32_t status = MAP_GPIO_getEnabledInterruptStatus(SWITCH_BUMPER_PORT);
    printf("Interrupt PORT4_IRQHandler received with status %i\n", status);

    toggle_led(LED_RGB_PORT, LED_RGB_GREEN_PIN, false);
    toggle_led(LED_RGB_PORT, LED_RGB_RED_PIN, false);
    toggle_led(LED_RGB_PORT, LED_RGB_BLUE_PIN, false);

    /* Change the color of LED2 according to the interrupt status */
    if (status & SWITCH_BUMPER_RED_LEFT || status & SWITCH_BUMPER_RED_RIGHT) {
        printf("Red bumpers pressed.");
        toggle_led(LED_RGB_PORT, LED_RGB_RED_PIN, true);
        switch_debounce();
    } else if (status & SWITCH_BUMPER_GREEN_LEFT || status & SWITCH_BUMPER_GREEN_RIGHT) {
        printf("Green bumpers pressed.");
        toggle_led(LED_RGB_PORT, LED_RGB_GREEN_PIN, true);
        switch_debounce();
    } else if (status & SWITCH_BUMPER_BLUE_LEFT || status & SWITCH_BUMPER_BLUE_RIGHT) {
        printf("Blue bumpers pressed.");
        toggle_led(LED_RGB_PORT, LED_RGB_BLUE_PIN, true);
        switch_debounce();
    }

        /* Note: Call the event grading macro after changing the color of LED2 */
        MACRO_LAB3_EVENT();

    /* Clear the PORT4 interrupt flag */
    MAP_GPIO_clearInterruptFlag(GPIO_PORT_P4, status);
}

void initialize_pushbuttons() {
    printf("Initializing GPIOs for PushButtons.\n");
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_S1_PORT, SWITCH_S1_PIN);
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_S2_PORT, SWITCH_S2_PIN);
}

void initialize_rgb_leds() {
    printf("Initializing GPIOs for LED2 (rgb).\n");
    uint_fast16_t rgb_pins = LED_RGB_RED_PIN | LED_RGB_GREEN_PIN | LED_RGB_BLUE_PIN;
    MAP_GPIO_setAsOutputPin(LED_RGB_PORT, rgb_pins);
    MAP_GPIO_setOutputLowOnPin(LED_RGB_PORT, rgb_pins);
}
void initialize_red_led() {
    printf("Initializing GPIOs for LED1 (red).\n");
    MAP_GPIO_setAsOutputPin(LED_RED_PORT, LED_RED_PIN);

    toggle_led(LED_RED_PORT, LED_RED_PIN, false);
}
void initialize_bump_sensors() {
    uint_fast16_t bumper_pins = SWITCH_BUMPERS_RED | SWITCH_BUMPERS_GREEN | SWITCH_BUMPERS_BLUE;

    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_BUMPER_PORT, bumper_pins);
    MAP_GPIO_enableInterrupt(SWITCH_BUMPER_PORT, bumper_pins);
    MAP_GPIO_interruptEdgeSelect(SWITCH_BUMPER_PORT, bumper_pins, GPIO_HIGH_TO_LOW_TRANSITION);

    // TODO: Difference between SWITCH_BUMPER_PORT_INT and SWITCH_BUMPER_PORT?
    Interrupt_enableInterrupt(SWITCH_BUMPER_PORT_INT);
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

