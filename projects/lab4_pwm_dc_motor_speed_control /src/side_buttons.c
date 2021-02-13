#include "stdio.h"
#include "side_buttons.h"
#include "pins.h"
#include "driverlib.h"

void initialize_sidebuttons() {
    printf("Initializing GPIOs for PushButtons.\n");
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_LEFT_PORT, SWITCH_LEFT_PIN);
    MAP_GPIO_setAsInputPinWithPullUpResistor(SWITCH_RIGHT_PORT, SWITCH_RIGHT_PIN);
}
