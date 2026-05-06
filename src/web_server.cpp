#include "web_server.h"
#include "led.h"
#include "wifi_manager.h"
#include "index_html.h"
#include "comm.h"
#include <ESP8266WebServer.h>

static ESP8266WebServer server(80);

void web_server_init() {
  server.on("/", HTTP_GET, []() {
      server.send_P(200, "text/html", MAIN_page);
  });

  server.on("/config_wifi", HTTP_POST, []() {
      String ssid = server.arg("ssid");
      String pass = server.arg("pass");
      wifi_connect(ssid, pass);
      server.send(200, "text/plain", "Đang thử kết nối WiFi: " + ssid);
  });

  server.on("/led/set", HTTP_GET, []() {
      if (!server.hasArg("pin") || !server.hasArg("state")) {
          server.send(400, "text/plain", "Missing args");
          return;
      }
      uint8_t pin = server.arg("pin").toInt();
      String state = server.arg("state");
      
      if (state == "auto") {
          if (pin == 2) led_set_auto(true);
      } else if (state == "on") {
          led_set(pin, true);
      } else if (state == "off") {
          led_set(pin, false);
      }
      server.send(200, "text/plain", "OK");
  });

  server.on("/sensor", HTTP_GET, []() {
      String json = "{\"temperature\":" + String(current_temperature) + "}";
      server.send(200, "application/json", json);
  });

  server.begin();
  Serial.println("[WEB] HTTP server started");
}

void web_server_loop() {
  server.handleClient();
}
