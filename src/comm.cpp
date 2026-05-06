#include "comm.h"
#include <Arduino.h>
#include "mqtt_manager.h"
#include "wifi_manager.h"

int current_temperature = 0;
static String serialBuffer = "";

void comm_init() {
  Serial.begin(115200);
}

void comm_update() {
  //read serial
  while(Serial.available()){
    char c = Serial.read();
    if (serialBuffer.length() == 0) {
      if(c == 'o') Serial.print('O');
      else if(c == 'a') {
          if (wifi_is_connected()) mqtt_publish_light(0);
      }
      else if(c == 'A') {
          if (wifi_is_connected()) mqtt_publish_light(1);
      }
      else if(c == '!') serialBuffer = "!";
    } else {
      if (c == '#') {
        if(serialBuffer.startsWith("!TEMP:")){
          String tempStr = serialBuffer.substring(6);
          current_temperature = tempStr.toInt(); // Lưu để Web Server hiển thị
          
          // Chỉ đẩy lên MQTT nếu có kết nối WiFi
          if (wifi_is_connected()) {
              mqtt_publish_temperature(tempStr.c_str());
          }
        }
        serialBuffer = "";
      } else {
        serialBuffer += c;
        if (serialBuffer.length() > 50) serialBuffer = "";
      }
    }
  }
}
