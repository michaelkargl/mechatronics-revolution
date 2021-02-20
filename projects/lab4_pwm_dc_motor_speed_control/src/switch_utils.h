#ifndef SRC_SWITCH_UTILS_H_
#define SRC_SWITCH_UTILS_H_

#include "driverlib.h"

void switch_debounce();
bool is_switch_high(uint_fast8_t port, uint_fast16_t pin);
bool is_switch_low(uint_fast8_t port, uint_fast16_t pin);


#endif /* SRC_SWITCH_UTILS_H_ */
