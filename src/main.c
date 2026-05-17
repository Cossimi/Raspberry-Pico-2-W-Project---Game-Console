 #include "pico/stdlib.h"
#include "pico/cyw43_arch.h"
#include <stdio.h>

int main(void) {
    stdio_init_all();

    if (cyw43_arch_init()) {
        return -1;
    }

    sleep_ms(2000);

    //test tester
    int count = 0;
    while (1) {
        // LED ON + mesaj serial
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 1);
        printf("[%d] LED ON\n", count);
        sleep_ms(500);

        // LED OFF + mesaj serial
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, 0);
        printf("[%d] LED OFF\n", count);
        sleep_ms(500);

        count++;
    }

    return 0;
}