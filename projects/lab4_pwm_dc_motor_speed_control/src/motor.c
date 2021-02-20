#include "motor.h"
#include "stdio.h"
#include "pins.h"
#include "driverlib.h"

static Timer_A_PWMConfig _timer_config;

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

static uint_fast16_t _calculate_duty_cycle(Timer_A_PWMConfig* config, int8_t percent) {
    return (config->timerPeriod / 100) * percent;
}

static void _set_motor_speed(const int_fast8_t speed_percent) {
    TA2CCR3 = _calculate_duty_cycle(&_timer_config, speed_percent);
}

/* Initialize Timer A0 to generate PWM signals */
static void _setup_pwm_timer() {
    printf("  Setting up PWM Timer\n");

    _timer_config.clockSource = TIMER_A_CLOCKSOURCE_SMCLK; // Sub-master clock source
    _timer_config.clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1;
    _timer_config.timerPeriod = 10000;   // ticks
    _timer_config.compareRegister = TIMER_A_CAPTURECOMPARE_REGISTER_3;
    _timer_config.compareOutputMode = TIMER_A_OUTPUTMODE_RESET_SET;

    _timer_config.dutyCycle = _calculate_duty_cycle(&_timer_config, 0);

    // Configure pin to PWM mode - P6.6 => TA2.3
    GPIO_setAsPeripheralModuleFunctionOutputPin(
            GPIO_PORT_P6,
            GPIO_PIN6,
            GPIO_PRIMARY_MODULE_FUNCTION);
    Timer_A_generatePWM(TIMER_A2_BASE, &_timer_config);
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

    _set_motor_speed(speed_percent);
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
    _enable_motor_channels();
    _setup_pwm_timer();
}
