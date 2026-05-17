#ifndef TUFFDODGE_BUZZER_H
#define TUFFDODGE_BUZZER_H

#include <stdint.h>

#define BUZZER_PIN  15

void buzzer_init(void);

void buzzer_beep(uint32_t freq_hz, uint32_t duration_ms);

void buzzer_stop(void);

#endif 