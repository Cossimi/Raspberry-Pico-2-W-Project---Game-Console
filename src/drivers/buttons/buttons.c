#include "buttons.h"
#include "pico/stdlib.h"

bool prev_left   = true;
bool prev_middle = true;
bool prev_right  = true;


void buttons_init(void) {
    gpio_init(BTN_LEFT);
    gpio_set_dir(BTN_LEFT, GPIO_IN);
    gpio_pull_up(BTN_LEFT);

    gpio_init(BTN_MIDDLE);
    gpio_set_dir(BTN_MIDDLE, GPIO_IN);
    gpio_pull_up(BTN_MIDDLE);

    gpio_init(BTN_RIGHT);
    gpio_set_dir(BTN_RIGHT, GPIO_IN);
    gpio_pull_up(BTN_RIGHT);
}

bool btn_left_pressed(void) {
    return !gpio_get(BTN_LEFT);  
}

bool btn_middle_pressed(void) {
    return !gpio_get(BTN_MIDDLE);
}

bool btn_right_pressed(void) {
    return !gpio_get(BTN_RIGHT);
}
