#include "shift_register.h"
#include "driver/gpio.h"

void inicijaliziraj_shift_registar(void) {
    gpio_reset_pin(SHIFT_DATA_PIN);
    gpio_reset_pin(SHIFT_LATCH_PIN);
    gpio_reset_pin(SHIFT_CLOCK_PIN);
    
    gpio_set_direction(SHIFT_DATA_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(SHIFT_LATCH_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(SHIFT_CLOCK_PIN, GPIO_MODE_OUTPUT);
    
    posalji_u_shift_registar(0x00);
}

void posalji_u_shift_registar(uint8_t podaci) {
    gpio_set_level(SHIFT_LATCH_PIN, 0);

    for (int i = 7; i >= 0; i--) {

        gpio_set_level(SHIFT_CLOCK_PIN, 0);

        uint8_t bit = (podaci >> i) & 1;
        gpio_set_level(SHIFT_DATA_PIN, bit);

        gpio_set_level(SHIFT_CLOCK_PIN, 1);
    }

    gpio_set_level(SHIFT_LATCH_PIN, 1);
}