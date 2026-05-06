#include "led.h"

static bool led2_auto_blink = false;
static unsigned long last_blink_time = 0;
static bool led2_internal_state = false;

void led_init() { 
    pinMode(2, OUTPUT);
    pinMode(5, OUTPUT);
    digitalWrite(5, HIGH); // busy pin HIGH
    digitalWrite(2, HIGH); // LED 2 mặc định tắt (Active LOW)
}

void led_set(uint8_t pin, bool on) {
    if (pin == 2) {
        led2_auto_blink = false; // Tắt chế độ auto nếu điều khiển tay
        digitalWrite(pin, on ? LOW : HIGH); // LED 2 trên NodeMCU là Active LOW
    } else {
        digitalWrite(pin, on ? HIGH : LOW);
    }
}

void led_set_busy(bool is_busy) {
    digitalWrite(5, is_busy ? HIGH : LOW);
}

void led_set_auto(bool enable) {
    led2_auto_blink = enable;
}

void led_update() {
    if (led2_auto_blink) {
        if (millis() - last_blink_time >= 50) {
            last_blink_time = millis();
            led2_internal_state = !led2_internal_state;
            digitalWrite(2, led2_internal_state ? HIGH : LOW);
        }
    }
}
