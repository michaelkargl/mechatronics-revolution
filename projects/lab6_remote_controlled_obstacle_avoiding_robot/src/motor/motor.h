#pragma once
#include "driverlib.h"

enum motor_direction {
    NONE = 0,
    FORWARD = 1,
    BACKWARD = 2
};

enum motor {
    BRUSHED_DC_LEFT = 1,
    BRUSHED_DC_RIGHT = 2
};

void initialize_motor();

bool set_motor_speed(
    const enum motor motor,
    const enum motor_direction direction,
    int_fast8_t speed_percent
);

bool stop_motors();
void disconnect_motors();
