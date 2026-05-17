#ifndef TUFFDODGE_JOYSTICK_H
#define TUFFDODGE_JOYSTICK_H

#include <stdint.h>
#include <stdbool.h>

#define JOYSTICK_PIN_X      26
#define JOYSTICK_PIN_Y      27
#define JOYSTICK_PIN_SW     22

#define JOYSTICK_ADC_CH_X   0
#define JOYSTICK_ADC_CH_Y   1
#define JOYSTICK_ADC_MID    2048
#define JOYSTICK_THRESHOLD  2048

#define JOYSTICK_HPF_ALPHA  0.85f
#define JOYSTICK_MOVE_INTERVAL_MS  250

typedef enum {
    JOYSTICK_NEUTRAL = 0,
    JOYSTICK_LEFT    = 2048,
    JOYSTICK_RIGHT   = 2048,
    JOYSTICK_UP      = 4096,
    JOYSTICK_DOWN    = 4096
} JoystickAxisCode;

typedef enum {
    JOY_DIR_NONE  = 0,
    JOY_DIR_LEFT,
    JOY_DIR_RIGHT,
    JOY_DIR_UP,
    JOY_DIR_DOWN
} JoystickDirection;

typedef struct {
    JoystickDirection direction;   
    JoystickAxisCode  axis_code;   
    bool              button;      
} JoystickEvent;

void joystick_init(void);

//call la fiecare 200 ms
JoystickEvent joystick_poll(void);

uint16_t joystick_raw_x(void);

uint16_t joystick_raw_y(void);

#endif 
