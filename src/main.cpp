#include <Arduino.h>
#include "led.h"
#include "wifi_manager.h"
#include "web_server.h"
#include "mqtt_manager.h"
#include "comm.h"

void setup() {
  // put your setup code here, to run once:
  led_init();          // Init pins and set busy high
  comm_init();         // Start Serial
  wifi_init();         // Start AP Mode
  web_server_init();   // Start Web Server immediately
  mqtt_init();         // Init MQTT parameters
  
  // finish setup, set busy pin LOW
  led_set_busy(false); 
}

void loop() {
  // put your main code here, to run repeatedly:
  wifi_update();       // handle WiFi connection process
  web_server_loop();   // handle web clients
  mqtt_update();       // handle MQTT (if wifi is connected)
  comm_update();       // read serial
  led_update();        // handle LED auto-blink
  
  delay(10);
}