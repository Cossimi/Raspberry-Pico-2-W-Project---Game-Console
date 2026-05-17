#include "buzzer.h"

#include "hardware/pwm.h"
#include "hardware/gpio.h"
#include <pico/time.h>

void buzzer_init(void) {
    gpio_set_function(BUZZER_PIN, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(BUZZER_PIN);
    pwm_set_enabled(slice, false);
}

void buzzer_beep(uint32_t freq_hz, uint32_t duration_ms) {
    if (freq_hz == 0) return;

    uint slice   = pwm_gpio_to_slice_num(BUZZER_PIN);
    uint channel = pwm_gpio_to_channel(BUZZER_PIN);

    uint32_t wrap = (125000000u / freq_hz) - 1u;
    if (wrap > 65535u) {
 
        pwm_set_clkdiv(slice, 16.0f);
        wrap = (125000000u / 16u / freq_hz) - 1u;
    } else {
        pwm_set_clkdiv(slice, 1.0f);
    }

    pwm_set_wrap(slice, (uint16_t)wrap);
    pwm_set_chan_level(slice, channel, (uint16_t)(wrap / 2u)); 
    pwm_set_enabled(slice, true);

    sleep_ms(duration_ms);

    pwm_set_enabled(slice, false);
}

void buzzer_stop(void) {
    uint slice = pwm_gpio_to_slice_num(BUZZER_PIN);
    pwm_set_enabled(slice, false);
}
