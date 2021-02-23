#include "stdio.h"
#include "side_buttons.h"
#include "pins.h"
#include "driverlib.h"

/* Initialize GPIOs P1.1 and P1.4 for PushButtons (S1 and S2 switches) */
void initialize_sidebuttons() {
    printf("Initializing GPIOs for PushButtons.\n");
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_LEFT_PORT, SWITCH_LEFT_PIN);
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_RIGHT_PORT, SWITCH_RIGHT_PIN);
}
