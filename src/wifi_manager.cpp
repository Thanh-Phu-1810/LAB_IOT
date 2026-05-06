#include "wifi_manager.h"
#include <ESP8266WiFi.h>

static String target_ssid = "";
static String target_pass = "";
static bool request_connect_wifi = false;

void wifi_init() {
    Serial.println("[WIFI] Starting AP Mode...");
    WiFi.mode(WIFI_AP_STA);
    // Tên mạng phát ra, có mật khẩu
    WiFi.softAP("ESP8266_AP", "12345678"); 
    
    Serial.print("[WIFI] AP IP Address: ");
    Serial.println(WiFi.softAPIP());
}

void wifi_connect(String ssid, String pass) {
    target_ssid = ssid;
    target_pass = pass;
    request_connect_wifi = true;
}

bool wifi_is_connected() {
    return WiFi.status() == WL_CONNECTED;
}

void wifi_update() {
    static unsigned long connect_start = 0;
    static bool connecting = false;

    if (request_connect_wifi) {
        request_connect_wifi = false;
        connecting = true;
        connect_start = millis();

        WiFi.disconnect();
        delay(100);
        WiFi.begin(target_ssid.c_str(), target_pass.c_str());
        Serial.printf("[WIFI] Connecting to: %s\n", target_ssid.c_str());
    }

    if (connecting) {
        if (WiFi.status() == WL_CONNECTED) {
            connecting = false;
            Serial.println("[WIFI] Connected! IP: " + WiFi.localIP().toString());
        } else if (millis() - connect_start > 15000) { // Timeout 15s
            connecting = false;
            Serial.printf("[WIFI][ERROR] Timeout! Status: %d\n", WiFi.status());
        }
    }
}
