#include "driverlib.h"

void initialize_onboard_leds();
bool is_led_on(uint_fast8_t port, uint_fast16_t pin);
bool toggle_rgb_led(bool r, bool g, bool b);
bool toggle_red_led(bool state);
bool is_red_led_on();
