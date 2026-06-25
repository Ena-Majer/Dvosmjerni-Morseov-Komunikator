#ifndef SHIFT_REGISTER_H
#define SHIFT_REGISTER_H

#include <stdint.h>

#define SHIFT_DATA_PIN  25  
#define SHIFT_LATCH_PIN 26  
#define SHIFT_CLOCK_PIN 27  


void inicijaliziraj_shift_registar(void);
void posalji_u_shift_registar(uint8_t podaci);

#endif 