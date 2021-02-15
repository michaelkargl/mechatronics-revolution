#include "motor.h"
#include "stdio.h"
#include "pins.h"
#include "driverlib.h"

/* Initialize GPIOs P1.6 and P1.7 for Motor Driver IC Enable Pins */
static void enable_motor_channels() {
    printf("  Enabling motor channels\n");
    GPIO_setAsOutputPin(PORT_MOTOR_LEFT_ENABLE, PIN_MOTOR_LEFT_ENABLE);
    GPIO_setAsOutputPin(PORT_MOTOR_RIGHT_ENABLE, PIN_MOTOR_RIGHT_ENABLE);

    GPIO_setAsOutputPin(PORT_MOTOR_LEFT_OUTPUT, PIN_MOTOR_LEFT_OUTPUT1 | PIN_MOTOR_LEFT_OUTPUT2);
    GPIO_setAsOutputPin(PORT_MOTOR_RIGHT_OUTPUT, PIN_MOTOR_RIGHT_OUTPUT1 | PIN_MOTOR_RIGHT_OUTPUT2);

    GPIO_setOutputHighOnPin(PORT_MOTOR_LEFT_ENABLE, PIN_MOTOR_LEFT_ENABLE);
    GPIO_setOutputHighOnPin(PORT_MOTOR_RIGHT_ENABLE, PIN_MOTOR_RIGHT_ENABLE);

}

/* Initialize Timer A0 to generate PWM signals */
static void setup_pwm_timer() {
    printf("  Setting up PWM Timer\n");
}

/* Initialize GPIOs P2.4, P2.5, P2.6 and P2.7 for PWM functionality  */
static void setup_driver_channel_pins() {
    printf("  Setting up driver channel pins\n");
}

static void turn_motor(
        const enum motor_direction direction,
        const int_fast8_t port,
        const int_fast16_t pin_channel1,
        const int_fast16_t pin_channel2
    ) {
    printf("Turning motor on port %i:%x/%i:%x in direction %i\n",
           port, pin_channel1, port, pin_channel2, direction);

    switch (direction) {
        case FORWARD: {
            GPIO_setOutputHighOnPin(port, pin_channel1);
            GPIO_setOutputLowOnPin(port, pin_channel2);
            break;
        }
        case BACKWARD: {
            GPIO_setOutputLowOnPin(port, pin_channel1);
            GPIO_setOutputHighOnPin(port, pin_channel2);
            break;
        }
        default: {
            GPIO_setOutputLowOnPin(port, pin_channel1);
            GPIO_setOutputLowOnPin(port, pin_channel2);
            break;
        }
    }
}

void turn_left_motor(enum motor_direction direction) {
    turn_motor(direction, PORT_MOTOR_LEFT_OUTPUT, PIN_MOTOR_LEFT_OUTPUT1, PIN_MOTOR_LEFT_OUTPUT2);
}

void turn_right_motor(enum motor_direction direction) {
    turn_motor(direction, PORT_MOTOR_RIGHT_OUTPUT, PIN_MOTOR_RIGHT_OUTPUT1, PIN_MOTOR_RIGHT_OUTPUT2);
}

void turn_motors(enum motor_direction direction) {
    turn_left_motor(direction);
    turn_right_motor(direction);
}

void stop_left_motor() {
    const enum motor_direction stop_direction = NONE;
    turn_motor(stop_direction, PORT_MOTOR_LEFT_OUTPUT, PIN_MOTOR_LEFT_OUTPUT1, PIN_MOTOR_LEFT_OUTPUT2);
}

void stop_right_motor() {
    const enum motor_direction stop_direction = NONE;
    turn_motor(stop_direction, PORT_MOTOR_RIGHT_OUTPUT, PIN_MOTOR_RIGHT_OUTPUT1, PIN_MOTOR_RIGHT_OUTPUT2);
}

void stop_motors() {
    stop_left_motor();
    stop_right_motor();
}

void initialize_motor() {
    printf("Initializing motors...\n");
    enable_motor_channels();
    stop_motors();   // make sure that the motor is off

    setup_pwm_timer();
    setup_driver_channel_pins();

}
