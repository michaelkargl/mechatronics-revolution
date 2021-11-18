/******************************************************************************
 * The Mechatronics Revolution: Fundamentals and Core Concepts
 * Code Template for Lab Assignment 6
 *
 * Note: Create a new project as described in Lab Assignment 1.
 * After including the DriverLib library in your project settings,
 * you can use this template to design your program for Lab Assignment 6.
 *
 * This template follows the steps described in the Software Architecture
 * section (Section 6.7) of the Lab Assignment 6 document.
 *******************************************************************************/

/* Include header files */
#include "string.h"
#include <math.h>
#include "pins.h"
#include "driverlib.h"
#include "mechrev.h"
#include "switch_utils.h"
#include "bumpers.h"
#include "side_buttons.h"
#include "led.h"
#include "motor.h"
#include "serial.h"
#include "timer.h"
#include "distance_sensor.h"

/* Define macros and function prototypes if needed */
static void _process_received_uart_frame(uint16_t frame);
static void _transmit_string(char *string);
static void _transmit_float_as_string(float value);

/* Define configuration structs if needed */

/* Declare global and volatile variables if needed */
volatile float distance_var;

/* Main program */
void main(void)
{
    /* Stop Watchdog Timer */
    WDT_A_holdTimer();

    /* Call the mechrev_setup function included in the mechrev.h header file */
    mechrev_setup();

    set_dco_frequency(3);

    /* Initialize debug LEDs */
    initialize_onboard_leds();

    /* Initialize GPIOs P4.0, P4.2, P4.3, P4.5, P4.6 and P4.7 for Bump Sensors */
    /* Enable interrupts for Bump Sensors' GPIOs */
    initialize_bumpers();

    /* Initialize Timer A0 to generate PWM signals */
    /* Initialize GPIOs P1.6 and P1.7 for Motor Driver IC Enable Pins */
    /* Initialize GPIOs P2.4, P2.5, P2.6 and P2.7 for PWM functionality  */
    initialize_motor();

    /* Initialize GPIOs P1.2 and P1.3 for UART receive and transmit functionality */
    /* Initialize and enable UART EUSCI_A0 module */
    /* Initialize UART RX Interrupt */
    initialize_uart();

    /* Initialize GPIOs P6.1 for ADC functionality */
    /* Initialize ADC14 module */
    /* Initialize Timer A1 to generate periodic interrupts for for ADC readings */
    initialize_adc_interrupt_timer();
    initialize_gp2y0a21yk0f();

    /* Call the initialization grading macro */
    //MACRO_LAB6_INIT();
    while (1)
    {
        /* Adjust the PWM duty cycles according to the drive mode of the robot (FWD, BKWD, RIGHT, LEFT, STOP) */
    }
}

/* Interrupt Service Routine for PORT4 to handle Bump Sensors */
void PORT4_IRQHandler(void)
{
    Interrupt_disableMaster();

    switch_debounce();

    /* Check the interrupt status */
    uint32_t status = MAP_GPIO_getEnabledInterruptStatus(SWITCH_BUMPER_PORT);

    /* Change the color of LED2 according to the interrupt status */
    bool is_red_bumper_pressed = status & SWITCH_BUMPER_RED_LEFT
            || status & SWITCH_BUMPER_RED_RIGHT;
    bool is_green_bumper_pressed = status & SWITCH_BUMPER_GREEN_LEFT
            || status & SWITCH_BUMPER_GREEN_RIGHT;
    bool is_blue_bumper_pressed = status & SWITCH_BUMPER_BLUE_LEFT
            || status & SWITCH_BUMPER_BLUE_RIGHT;
    if (is_red_bumper_pressed || is_green_bumper_pressed
            || is_blue_bumper_pressed)
    {
        /* Change the drive mode of the robot to STOP according to the interrupt status */
        stop_motors();

        /* Call the Switch grading macro */
        //MACRO_LAB6_SWITCH_EVENT();
    }

    /* Clear the PORT4 interrupt flag */
    MAP_GPIO_clearInterruptFlag(SWITCH_BUMPER_PORT, status);
    Interrupt_enableMaster();
}

/* Interrupt Service Routine for Timer A1 */
void TA1_0_IRQHandler(void)
{
    // Toggle an ADC conversion, wait for the results and read the ADC module
    // distance_var = ...
    // Convert the ADC result to the actual voltage, */
    // and then convert the voltage to the actural distance value in cm.
    // Note: Store the result in the "distance_var" variable
    distance_var = read_distance();

    // Call the ADC grading macro with the distance variable
    //MACRO_LAB6_ADC_EVENT(distance_var);
    _transmit_string(".");

    // If the distance is smaller that 20 cm, change the drive mode of the robot to STOP
    if (distance_var < 20)
    {
        printf("Distance %f < 20\n", distance_var);
        stop_motors();
    }

    // Clear the Timer A1 Capture/Compare interrupt flag
    Timer_A_clearCaptureCompareInterrupt(TIMER_A1_BASE,
                                         TIMER_A_CAPTURECOMPARE_REGISTER_0);
}

/* Interrupt Service Routine for UART */
void EUSCIA0_IRQHandler(void)
{
    // Read the received data from UART RX
    // No RXIFG check necessary, the interrupt handler gets called for each frame
    uint16_t frame = read_uart_frame();

    // Call the UART RX grading macro with the distance variable
    //MACRO_LAB6_UART_RX_EVENT(distance_var);

    // Change the drive mode of the robot based on the received data (FWD, BKWD, RIGHT, LEFT, STOP)
    _process_received_uart_frame(frame);
}

/* Design a code so that when the byte recevied through UART RX is a
 * carriage return (HEX code 0x0D), convert the distance variable to
 * ASCII characters using "sprintf" function and
 * transmit those characters through UART TX.
 */
static void _process_received_uart_frame(uint16_t frame)
{
    printf("Received frame: %i (%c)\n", frame, (char) frame);

    switch (frame)
    {
    case '\r':
    {
        _transmit_float_as_string(distance_var);
        _transmit_string("\r\n");
        break;
    }
    case 'w':
    {
        set_motor_speed(BRUSHED_DC_RIGHT, FORWARD, 100);
        set_motor_speed(BRUSHED_DC_LEFT, FORWARD, 100);

        toggle_rgb_led(true, false, false);
        break;
    }
    case 'a':
    {
        set_motor_speed(BRUSHED_DC_LEFT, FORWARD, 50);
        set_motor_speed(BRUSHED_DC_RIGHT, FORWARD, 100);
        toggle_rgb_led(false, true, false);
        break;
    }
    case 's':
    {
        stop_motors();
        toggle_rgb_led(false, false, false);
        break;
    }
    case 'd':
    {
        set_motor_speed(BRUSHED_DC_LEFT, FORWARD, 100);
        set_motor_speed(BRUSHED_DC_RIGHT, FORWARD, 50);
        toggle_rgb_led(false, false, true);
        break;
    }
    case 'z':
    {
        set_motor_speed(BRUSHED_DC_LEFT, BACKWARD, 100);
        set_motor_speed(BRUSHED_DC_RIGHT, BACKWARD, 100);
        toggle_rgb_led(true, false, false);
        break;
    }
    default:
    {
        // ignoring any other characters
        break;
    }
    }
}

// TODO: Can be moved to serial.h. Placed here for easier / more secure grading
static void _transmit_string(char *string)
{
    int i;
    for (i = 0; i < strlen(string); i++)
    {
        char character = *(string + i);
        transmit_frame(character);

        /* Note: Call the UART TX grading macro after transmitting each character */
        //MACRO_LAB6_UART_TX_EVENT();
    }
}

// TODO: Can be moved to serial.h. Placed here for easier / more secure grading
static void _transmit_float_as_string(float value)
{
    char stringData[10];

    int numChars = sprintf(stringData, "%.2f", value);
    if (numChars > 0)
    {
        _transmit_string(stringData);
    }
}
