#ifndef TUFFDODGE_BUTTONS_H
#define TUFFDODGE_BUTTONS_H

#include <stdbool.h>

#define BTN_LEFT    0
#define BTN_MIDDLE  1
#define BTN_RIGHT   2 

extern bool prev_left;
extern bool prev_middle;
extern bool prev_right;

void buttons_init(void);

bool btn_left_pressed(void);

bool btn_middle_pressed(void);

bool btn_right_pressed(void);

#endif
