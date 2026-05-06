#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>

void wifi_init();
void wifi_update();
void wifi_connect(String ssid, String pass);
bool wifi_is_connected();

#endif
