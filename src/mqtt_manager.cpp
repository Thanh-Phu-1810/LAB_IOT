#include "mqtt_manager.h"
#include <ESP8266WiFi.h>
#include "Adafruit_MQTT.h"
#include "Adafruit_MQTT_Client.h"
#include "wifi_manager.h"

//setup Adafruit
#define AIO_SERVER      "io.adafruit.com"
#define AIO_SERVERPORT  1883
//fill your username                   
#define AIO_USERNAME    "username"
//fill your key
#define AIO_KEY         "yourkey"  

//setup MQTT
static WiFiClient client;
static Adafruit_MQTT_Client mqtt(&client, AIO_SERVER, AIO_SERVERPORT, AIO_USERNAME, AIO_KEY);

//setup publish
static Adafruit_MQTT_Publish light_pub = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/light");
static Adafruit_MQTT_Publish temp_pub = Adafruit_MQTT_Publish(&mqtt, AIO_USERNAME "/feeds/temperature");

//setup subcribe
static Adafruit_MQTT_Subscribe light_sub = Adafruit_MQTT_Subscribe(&mqtt, AIO_USERNAME "/feeds/light", MQTT_QOS_1);

static void lightcallback(char* value, uint16_t len){
  if(value[0] == '0') Serial.print('a');
  if(value[0] == '1') Serial.print('A');
}

void mqtt_init() {
  //subscribe light feed
  light_sub.setCallback(lightcallback);
  mqtt.subscribe(&light_sub);
  // Không cố gắng kết nối ở đây để tránh bị chặn.
  Serial.println("[MQTT] Init done. Waiting for WiFi to connect ngầm.");
}

void mqtt_update() {
    if (!wifi_is_connected()) return;

    if (!mqtt.connected()) {
        static unsigned long last_reconnect_attempt = 0;
        if (millis() - last_reconnect_attempt > 5000) { // Thử lại mỗi 5s
            last_reconnect_attempt = millis();
            Serial.print("[MQTT] Connecting to Adafruit IO... ");
            if (mqtt.connect() == 0) { // 0 = connected
                Serial.println("OK!");
            } else {
                Serial.println("Failed!");
                mqtt.disconnect();
            }
        }
    } else {
        // receive packet
        mqtt.processPackets(10);
    }
}

void mqtt_publish_temperature(const char* tempStr) {
    if (mqtt.connected()) {
        temp_pub.publish(tempStr);
    }
}

void mqtt_publish_light(int val) {
    if (mqtt.connected()) {
        light_pub.publish(val);
    }
}
