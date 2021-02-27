#include "bumpers.h"
#include "pins.h"
#include "driverlib.h"
#include "stdio.h"

void initialize_bumpers() {
    printf("Initializing bumpers...");
    uint_fast16_t bumper_pins = SWITCH_BUMPERS_RED 
                              | SWITCH_BUMPERS_GREEN 
                              | SWITCH_BUMPERS_BLUE;
                              
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_BUMPER_PORT, bumper_pins);
}
