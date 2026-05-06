#ifndef LED_H
#define LED_H

#include <Arduino.h>

void led_init();
void led_set(uint8_t pin, bool on);
void led_set_busy(bool is_busy);
void led_set_auto(bool enable);
void led_update();

#endif
