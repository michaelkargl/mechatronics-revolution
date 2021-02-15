#ifndef SRC_MOTOR_H_
#define SRC_MOTOR_H_

enum motor_direction {
    NONE = 0,
    FORWARD = 1,
    BACKWARD = 2
};


void initialize_motor();

void turn_motors(enum motor_direction direction);
void turn_left_motor(enum motor_direction direction);
void turn_right_motor(enum motor_direction direction);

void stop_left_motor();
void stop_right_motor();
void stop_motors();

#endif /* SRC_MOTOR_H_ */
