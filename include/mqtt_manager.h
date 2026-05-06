#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>

void mqtt_init();
void mqtt_update();
void mqtt_publish_temperature(const char* tempStr);
void mqtt_publish_light(int val);

#endif
