#include "motor.h"
#include "stdio.h"
#include "pins.h"
#include "driverlib.h"

static Timer_A_PWMConfig _timer_config_motor_left1;
static Timer_A_PWMConfig _timer_config_motor_left2;
static Timer_A_PWMConfig _timer_config_motor_right1;
static Timer_A_PWMConfig _timer_config_motor_right2;


static void _configure_pwm_timer(
    Timer_A_PWMConfig* pwm_config,
    const uint_fast16_t capture_compare_register
) {
    pwm_config->clockSource = TIMER_A_CLOCKSOURCE_SMCLK,
    pwm_config->clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1;
    pwm_config->timerPeriod = 10000;   // ticks
    pwm_config->compareRegister = capture_compare_register;
    pwm_config->compareOutputMode = TIMER_A_OUTPUTMODE_RESET_SET;
    pwm_config->dutyCycle = 0;
}



/* Initialize Timer A0 to generate PWM signals */
static void _setup_pwm_timer() {
    printf("  Setting up PWM Timer\n");

    _configure_pwm_timer(&_timer_config_motor_left1, TIMER_A_CAPTURECOMPARE_REGISTER_1);
    _configure_pwm_timer(&_timer_config_motor_left2, TIMER_A_CAPTURECOMPARE_REGISTER_2);
    _configure_pwm_timer(&_timer_config_motor_right1, TIMER_A_CAPTURECOMPARE_REGISTER_3);
    _configure_pwm_timer(&_timer_config_motor_right2, TIMER_A_CAPTURECOMPARE_REGISTER_4);

    // Configure pin to PWM mode - P2.4 => TA0.1
    GPIO_setAsPeripheralModuleFunctionOutputPin(PORT_MOTOR_RIGHT_OUTPUT, PIN_MOTOR_RIGHT_OUTPUT1, GPIO_PRIMARY_MODULE_FUNCTION);
    GPIO_setAsPeripheralModuleFunctionOutputPin(PORT_MOTOR_RIGHT_OUTPUT, PIN_MOTOR_RIGHT_OUTPUT2, GPIO_PRIMARY_MODULE_FUNCTION);
    GPIO_setAsPeripheralModuleFunctionOutputPin(PORT_MOTOR_LEFT_OUTPUT,  PIN_MOTOR_LEFT_OUTPUT1, GPIO_PRIMARY_MODULE_FUNCTION);
    GPIO_setAsPeripheralModuleFunctionOutputPin(PORT_MOTOR_LEFT_OUTPUT,  PIN_MOTOR_LEFT_OUTPUT2, GPIO_PRIMARY_MODULE_FUNCTION);

    Timer_A_generatePWM(TIMER_A0_BASE, &_timer_config_motor_left1);
    Timer_A_generatePWM(TIMER_A0_BASE, &_timer_config_motor_left2);
    Timer_A_generatePWM(TIMER_A0_BASE, &_timer_config_motor_right1);
    Timer_A_generatePWM(TIMER_A0_BASE, &_timer_config_motor_right2);
}


static uint_fast16_t _calculate_duty_cycle(Timer_A_PWMConfig* config, int8_t percent) {
    return (config->timerPeriod / 100) * percent;
}

static bool _turn_motor_left(const enum motor_direction direction, const int_fast8_t speed_percent) {
    switch(direction) {
        case FORWARD: {
            TA0CCR1 = _calculate_duty_cycle(&_timer_config_motor_left1, speed_percent); // P2.4
            TA0CCR2 = 0;                                                                // P2.5
            return true;
        }
        case BACKWARD: {
            TA0CCR1 = 0;                                                                 // P2.4
            TA0CCR2 = _calculate_duty_cycle(&_timer_config_motor_left2, speed_percent); // P2.5
            return true;
        } default: {
            printf("Error: Unable to turn motor in unsupported direction %i\n", direction);
            return false;
        }
    }
}

static bool _turn_motor_right(const enum motor_direction direction, const int_fast8_t speed_percent) {
    switch(direction) {
        case FORWARD: {
            TA0CCR3 = _calculate_duty_cycle(&_timer_config_motor_right1, speed_percent); // P2.4
            TA0CCR4 = 0;                                                                 // P2.5
            return true;
        }
        case BACKWARD: {
            TA0CCR3 = 0;                                                                 // P2.4
            TA0CCR4 = _calculate_duty_cycle(&_timer_config_motor_right2, speed_percent); // P2.5
            return true;
        } default: {
            printf("Error: Unable to turn motor in unsupported direction %i\n", direction);
            return false;
        }
    }
}

void set_motor_speed(const enum motor_direction direction, const int_fast8_t speed_percent) {
    printf(" Setting speed %i in direction %i\n", speed_percent, direction);
    _turn_motor_left(direction, speed_percent);
    _turn_motor_right(direction, speed_percent);
}


/* Initialize GPIOs P1.6 and P1.7 for Motor Driver IC Enable Pins */
static void _enable_motor_channels() {
    printf("  Enabling motor channels\n");
    GPIO_setAsOutputPin(PORT_MOTOR_LEFT_ENABLE, PIN_MOTOR_LEFT_ENABLE);
    GPIO_setAsOutputPin(PORT_MOTOR_RIGHT_ENABLE, PIN_MOTOR_RIGHT_ENABLE);

    GPIO_setAsOutputPin(PORT_MOTOR_LEFT_OUTPUT, PIN_MOTOR_LEFT_OUTPUT1 | PIN_MOTOR_LEFT_OUTPUT2);
    GPIO_setAsOutputPin(PORT_MOTOR_RIGHT_OUTPUT, PIN_MOTOR_RIGHT_OUTPUT1 | PIN_MOTOR_RIGHT_OUTPUT2);

    GPIO_setOutputHighOnPin(PORT_MOTOR_LEFT_ENABLE, PIN_MOTOR_LEFT_ENABLE);
    GPIO_setOutputHighOnPin(PORT_MOTOR_RIGHT_ENABLE, PIN_MOTOR_RIGHT_ENABLE);
}


static void _turn_motor(
        const enum motor motor,
        const enum motor_direction direction,
        const int_fast8_t port,
        const int_fast16_t pin_channel1,
        const int_fast16_t pin_channel2,
        const int_fast8_t speed_percent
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

    set_motor_speed(direction, speed_percent);
}

void turn_motor(enum motor motor, enum motor_direction direction, int_fast8_t speed_percent) {
    speed_percent = speed_percent <= 100 ? speed_percent : 100;
    switch(motor) {
        case BRUSHED_DC_LEFT: {
            _turn_motor(motor, direction, PORT_MOTOR_LEFT_OUTPUT, PIN_MOTOR_LEFT_OUTPUT1, PIN_MOTOR_LEFT_OUTPUT2, speed_percent);
            break;
        }
        case BRUSHED_DC_RIGHT: {
            _turn_motor(motor, direction, PORT_MOTOR_RIGHT_OUTPUT, PIN_MOTOR_RIGHT_OUTPUT1, PIN_MOTOR_RIGHT_OUTPUT2, speed_percent);
            break;
        }
        default: {
            printf("Unable to turn on unsupported motor %i", motor);
            break;
        }
    }
}

void stop_motor(enum motor motor) {
    const enum motor_direction stop_direction = NONE;
    turn_motor(motor, stop_direction, 0);
}

void initialize_motor() {
    printf("Initializing motors...\n");
    //_enable_motor_channels();
    _setup_pwm_timer();
}
