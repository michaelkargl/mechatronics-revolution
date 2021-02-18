#include "motor.h"
#include "stdio.h"
#include "pins.h"
#include "driverlib.h"

static Timer_A_PWMConfig timer_config;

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


static uint_fast16_t calculate_duty_cycle(Timer_A_PWMConfig* config, int8_t percent) {
    return (config->timerPeriod / 100) * percent;
}

/* Initialize Timer A0 to generate PWM signals */
static void setup_pwm_timer() {
    printf("  Setting up PWM Timer\n");

    timer_config.clockSource = TIMER_A_CLOCKSOURCE_SMCLK; // Sub-master clock source
    timer_config.clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1;
    timer_config.timerPeriod = 10000;   // ticks
    timer_config.compareRegister = TIMER_A_CAPTURECOMPARE_REGISTER_3;
    timer_config.compareOutputMode = TIMER_A_OUTPUTMODE_RESET_SET;

    timer_config.dutyCycle = calculate_duty_cycle(&timer_config, 0);

    // Configure pin to PWM mode
    GPIO_setAsPeripheralModuleFunctionOutputPin(
            GPIO_PORT_P6,
            GPIO_PIN6,
            GPIO_PRIMARY_MODULE_FUNCTION);
    Timer_A_generatePWM(TIMER_A2_BASE, &timer_config);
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
}
