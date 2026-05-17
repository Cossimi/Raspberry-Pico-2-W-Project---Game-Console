#include "joystick.h"

#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "pico/stdlib.h"
#include <math.h> 


typedef struct {
    float prev_raw;
    float prev_filt;
} HpfState;

static HpfState hpf_x = {0};
static HpfState hpf_y = {0};

static uint32_t last_move_ms = 0;

static uint16_t adc_read_channel(uint8_t ch) {
    adc_select_input(ch);
    return adc_read();
}

//filtru trece sus
static float hpf_apply(HpfState *s, float raw) {
    float filtered = JOYSTICK_HPF_ALPHA * (s->prev_filt + raw - s->prev_raw);
    s->prev_raw  = raw;
    s->prev_filt = filtered;
    return filtered;
}


void joystick_init(void) {
    adc_init();
    adc_gpio_init(JOYSTICK_PIN_X);
    adc_gpio_init(JOYSTICK_PIN_Y);

    gpio_init(JOYSTICK_PIN_SW);
    gpio_set_dir(JOYSTICK_PIN_SW, GPIO_IN);
    gpio_pull_up(JOYSTICK_PIN_SW);

    float rx = (float)adc_read_channel(JOYSTICK_ADC_CH_X);
    float ry = (float)adc_read_channel(JOYSTICK_ADC_CH_Y);

    hpf_x.prev_raw  = rx;
    hpf_x.prev_filt = 0.0f;
    hpf_y.prev_raw  = ry;
    hpf_y.prev_filt = 0.0f;

    last_move_ms = 0;
}

JoystickEvent joystick_poll(void) {
    JoystickEvent ev = {
        .direction = JOY_DIR_NONE,
        .axis_code = JOYSTICK_NEUTRAL,
        .button    = false
    };

    ev.button = !gpio_get(JOYSTICK_PIN_SW);

    float raw_x = (float)adc_read_channel(JOYSTICK_ADC_CH_X);
    float raw_y = (float)adc_read_channel(JOYSTICK_ADC_CH_Y);

    float fx = hpf_apply(&hpf_x, raw_x);
    float fy = hpf_apply(&hpf_y, raw_y);

    uint32_t now = to_ms_since_boot(get_absolute_time());
    if ((now - last_move_ms) < JOYSTICK_MOVE_INTERVAL_MS) {
        return ev;
    }

    if (fx > (float)JOYSTICK_THRESHOLD) {
        ev.direction = JOY_DIR_RIGHT;
        ev.axis_code = JOYSTICK_RIGHT;
        last_move_ms = now;
    } else if (fx < -(float)JOYSTICK_THRESHOLD) {
        ev.direction = JOY_DIR_LEFT;
        ev.axis_code = JOYSTICK_LEFT;
        last_move_ms = now;
    } else if (fy > (float)JOYSTICK_THRESHOLD) {
        ev.direction = JOY_DIR_DOWN;
        ev.axis_code = JOYSTICK_DOWN;
        last_move_ms = now;
    } else if (fy < -(float)JOYSTICK_THRESHOLD) {
        ev.direction = JOY_DIR_UP;
        ev.axis_code = JOYSTICK_UP;
        last_move_ms = now;
    }

    return ev;
}

uint16_t joystick_raw_x(void) {
    return adc_read_channel(JOYSTICK_ADC_CH_X);
}

uint16_t joystick_raw_y(void) {
    return adc_read_channel(JOYSTICK_ADC_CH_Y);
}
