#include "led.h"
#include "pins.h"
#include "stdio.h"

void _initialize_red_led() {
    printf("Initializing GPIOs for LED2 (rgb).\n");
    uint_fast16_t rgb_pins = LED_RGB_RED_PIN | LED_RGB_GREEN_PIN | LED_RGB_BLUE_PIN;
    MAP_GPIO_setAsOutputPin(LED_RGB_PORT, rgb_pins);
    MAP_GPIO_setOutputLowOnPin(LED_RGB_PORT, rgb_pins);
}

void _initialize_rgb_leds() {
    printf("Initializing GPIOs for LED1 (red).\n");
    MAP_GPIO_setAsOutputPin(LED_RED_PORT, LED_RED_PIN);

    toggle_led(LED_RED_PORT, LED_RED_PIN, false);
}

void initialize_onboard_leds() {
    _initialize_red_led();
    _initialize_rgb_leds();
}

bool toggle_led(uint_fast8_t port, uint_fast16_t pin, bool state) {
    if (state) {
        MAP_GPIO_setOutputHighOnPin(port, pin);
    } else {
        MAP_GPIO_setOutputLowOnPin(port, pin);
    }

    return state;
}

bool is_led_on(uint_fast8_t port, uint_fast16_t pin) {
    return MAP_GPIO_getInputPinValue(port, pin) == GPIO_INPUT_PIN_HIGH;
}
