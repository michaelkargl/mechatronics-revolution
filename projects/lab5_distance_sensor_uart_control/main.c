/******************************************************************************
 * The Mechatronics Revolution: Fundamentals and Core Concepts
 * Code Template for Lab Assignment 5
 *
 * Note: Create a new project as described in Lab Assignment 1.
 * After including the DriverLib library in your project settings,
 * you can use this template to design your program for Lab Assignment 5.
 *
 * This template follows the steps described in the Software Architecture
 * section (Section 5.6) of the Lab Assignment 5 document.
*******************************************************************************/


/* Include header files */
#include <math.h>
#include "driverlib.h"
#include "mechrev.h"
#include "motor.h"
#include "led.h"
#include "switch_utils.h"
#include "bumpers.h"
#include "side_buttons.h"
#include "timer.h"
#include "serial.h"
#include "distance_sensor.h"
#include "string.h"


/* Define macros and function prototypes if needed */
static void _on_uart_frame_received(uint16_t frame);
static void _transmit_float_as_string(float value);
static void _transmit_string(char string[10]);

/* Declare global and volatile variables if needed */
volatile float distance_var;
static volatile uint16_t _counter_ta1_0_interrupts;
static volatile uint16_t _counter_uart_interrupts;


/* Main program */
void main(void) {
    /* Stop Watchdog Timer */
    WDT_A_holdTimer();

    /* Call the mechrev_setup function included in the mechrev.h header file */
    mechrev_setup();

    /* Initialize Timer A1 to generate periodic interrupts for for ADC readings */
    // TODO: extract DCO frequency configuration
    initialize_adc_interrupt_timer();

    initialize_bumpers();
    initialize_motor();
    initialize_onboard_leds();
    initialize_sidebuttons();

    /* Initialize and enable UART EUSCI_A0 module */
    /* Initialize GPIOs P1.2 and P1.3 for UART receive and transmit functionality */
    /* Initialize UART RX Interrupt */
    initialize_uart();

    /* Initialize sensor (including ADC14 module) */
    initialize_gp2y0a21yk0f();

    /* Call the initialization grading macro. Must be called after initializing all GPIOs,
     * Timers, ADC, UART or other peripherals *right before the main while(1) loop */
    MACRO_LAB5_INIT();


    while(1)
    {
    }
}


/* Interrupt Service Routine for Timer A1 */
void TA1_0_IRQHandler(void)
{
    _counter_ta1_0_interrupts++;
    toggle_red_led(_counter_ta1_0_interrupts % 2 == 0);

    // printf("Reading distance ");
    distance_var = read_distance();
    // printf("%f cm\n", distance_var);

    /* Call the ADC grading macro with the distance variable
     * Must be called right after reading the ADC and converting the raw data to distance */
    MACRO_LAB5_ADC_EVENT(distance_var);

    /* Clear the Timer A1 Capture/Compare interrupt flag */
    Timer_A_clearCaptureCompareInterrupt(TIMER_A1_BASE, TIMER_A_CAPTURECOMPARE_REGISTER_0);
}



/* Interrupt Service Routine for UART */
void EUSCIA0_IRQHandler(void)
{
    _counter_uart_interrupts++;
    toggle_rgb_led(
        _counter_uart_interrupts % 3 == 0,
        _counter_uart_interrupts % 3 == 1,
        _counter_uart_interrupts % 3 == 2
    );

    /* Read the received data from UART RX */
    // No RXIFG check necessary, the interrupt handler gets called for each frame
    char frame = read_uart_frame();

    /* Call the UART RX grading macro with the distance variable.
     * Must be called right after receiving a character via UART
     */
    MACRO_LAB5_UART_RX_EVENT(distance_var);

    _on_uart_frame_received(frame);
}


/* Design a code so that when the byte recevied through UART RX is a
 * carriage return (HEX code 0x0D), convert the distance variable to
 * ASCII characters using "sprintf" function and
 * transmit those characters through UART TX.
 */
static void _on_uart_frame_received(uint16_t frame) {

    switch(frame) {
        case '\r': {
            _transmit_float_as_string(distance_var);
            _transmit_string("\r\n");
            break;
        } default: {
            // ignoring any other characters
            break;
        }
    }
}

static void _transmit_string(char* string) {
    int i;
    for(i = 0; i < strlen(string); i++) {
        char character = *(string + i);
        transmit_frame(character);

        /* Note: Call the UART TX grading macro after transmitting each character */
        MACRO_LAB5_UART_TX_EVENT();
    }
}

static void _transmit_float_as_string(float value) {
    char stringData[10];

    int numChars = sprintf(stringData, "%.2f", value);
    if(numChars > 0) {
        _transmit_string(stringData);
    }
}

