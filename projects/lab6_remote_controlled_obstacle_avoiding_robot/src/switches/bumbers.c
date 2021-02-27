#include "bumpers.h"
#include "pins.h"
#include "driverlib.h"
#include "stdio.h"

static void _configure_bumper_interrupts(uint_fast16_t bumper_pins) {
    MAP_GPIO_enableInterrupt(SWITCH_BUMPER_PORT, bumper_pins);
    MAP_GPIO_interruptEdgeSelect(SWITCH_BUMPER_PORT, bumper_pins, GPIO_HIGH_TO_LOW_TRANSITION);

    Interrupt_enableInterrupt(SWITCH_BUMPER_PORT_INT);
}

void initialize_bumpers() {
    printf("Initializing bumpers...");
    uint_fast16_t bumper_pins = SWITCH_BUMPERS_RED 
                              | SWITCH_BUMPERS_GREEN 
                              | SWITCH_BUMPERS_BLUE;
                              
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_BUMPER_PORT, bumper_pins);
    _configure_bumper_interrupts(bumper_pins);
}
