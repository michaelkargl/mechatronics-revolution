#include "driverlib.h"

void initialize_onboard_leds();
bool is_led_on(uint_fast8_t port, uint_fast16_t pin);
bool toggle_led(uint_fast8_t port, uint_fast16_t pin, bool state);
