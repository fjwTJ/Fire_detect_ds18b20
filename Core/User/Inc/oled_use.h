#ifndef __OLED_USE_H
#define __OLED_USE_H

#include "all.h"

void OLED_INITSHOW(void);
void OLED_READSHOW(void);
void Key_Process(void);
void Alarm_Process(void);

extern volatile uint8_t tmp_threshold;
extern volatile uint8_t adc_threshold;
extern volatile uint8_t warning;
extern volatile uint8_t set_mode;

#endif
