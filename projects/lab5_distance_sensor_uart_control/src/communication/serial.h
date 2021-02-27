#pragma once

#include "driverlib.h"

void initialize_uart();

char read_uart_frame();
void transmit_frame(uint_fast8_t frame);
// void transmit_float_as_string(float value);
// void transmit_string(char string[10]);

bool can_read_uart_frame();
bool can_transmit_frame();

