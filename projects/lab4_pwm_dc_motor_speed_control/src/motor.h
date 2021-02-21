#ifndef SRC_MOTOR_H_
#define SRC_MOTOR_H_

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

void set_motor_speed(const enum motor_direction direction, int_fast8_t speed_percent);
void turn_motor(enum motor motor, enum motor_direction direction, int_fast8_t speed_percent);
void stop_motor(enum motor motor);

#endif /* SRC_MOTOR_H_ */
