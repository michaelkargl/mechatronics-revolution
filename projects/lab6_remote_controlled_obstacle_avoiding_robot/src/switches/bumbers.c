#include "bumpers.h"
#include "pins.h"
#include "driverlib.h"
#include "stdio.h"

static void _configure_bumper_interrupts() {
    MAP_GPIO_enableInterrupt(SWITCH_BUMPER_PORT, SWITCH_BUMPERS_ANY);
    MAP_GPIO_interruptEdgeSelect(SWITCH_BUMPER_PORT, SWITCH_BUMPERS_ANY, GPIO_HIGH_TO_LOW_TRANSITION);

    Interrupt_enableInterrupt(SWITCH_BUMPER_PORT_INT);
}

void initialize_bumpers() {
    printf("Initializing bumpers...");
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_BUMPER_PORT, SWITCH_BUMPERS_ANY);
    _configure_bumper_interrupts();
}
