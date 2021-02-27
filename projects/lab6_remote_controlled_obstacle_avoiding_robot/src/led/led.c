#include "led.h"
#include "pins.h"
#include "stdio.h"


static bool _toggle_led(uint_fast8_t port, uint_fast16_t pin, bool state);


void _initialize_red_led() {
    printf("Initializing GPIOs for LED2 (rgb).\n");
    MAP_GPIO_setAsOutputPin(LED_RGB_PORT, LED_RGB_RED_PIN);
    MAP_GPIO_setAsOutputPin(LED_RGB_PORT, LED_RGB_GREEN_PIN);
    MAP_GPIO_setAsOutputPin(LED_RGB_PORT, LED_RGB_BLUE_PIN);

    toggle_rgb_led(false, false, false);
}

void _initialize_rgb_leds() {
    printf("Initializing GPIOs for LED1 (red).\n");
    MAP_GPIO_setAsOutputPin(LED_RED_PORT, LED_RED_PIN);

    toggle_red_led(false);
}

void initialize_onboard_leds() {
    _initialize_red_led();
    _initialize_rgb_leds();
}

bool toggle_rgb_led(bool r, bool g, bool b) {
    return _toggle_led(LED_RGB_PORT, LED_RGB_RED_PIN, r)
        && _toggle_led(LED_RGB_PORT, LED_RGB_GREEN_PIN, g)
        && _toggle_led(LED_RGB_PORT, LED_RGB_BLUE_PIN, b);
}

bool is_red_led_on() {
    return is_led_on(LED_RED_PORT, LED_RED_PIN);
}

bool toggle_red_led(bool state) {
    return _toggle_led(LED_RED_PORT, LED_RED_PIN, state);
}

bool is_led_on(uint_fast8_t port, uint_fast16_t pin) {
    return MAP_GPIO_getInputPinValue(port, pin) == GPIO_INPUT_PIN_HIGH;
}

static bool _toggle_led(uint_fast8_t port, uint_fast16_t pin, bool state) {
    if (state == is_led_on(port, pin)) {
        return true;
    }

    if (state) {
        MAP_GPIO_setOutputHighOnPin(port, pin);
    } else {
        MAP_GPIO_setOutputLowOnPin(port, pin);
    }

    return state == is_led_on(port, pin);
}
