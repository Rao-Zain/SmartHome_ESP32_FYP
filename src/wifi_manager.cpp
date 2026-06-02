#include "wifi_manager.h"
#include "config.h"
#include <WiFi.h>

void wifi_init() {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_SSID, WIFI_PASSWORD, WIFI_CHANNEL, 0, MAX_CONNECTIONS);

    Serial.println("[WiFi] Access Point started");
    Serial.print("[WiFi] SSID: ");
    Serial.println(WIFI_SSID);
    Serial.print("[WiFi] IP: ");
    Serial.println(WiFi.softAPIP());
}

String wifi_getSSID() {
    return String(WIFI_SSID);
}

String wifi_getIP() {
    return WiFi.softAPIP().toString();
}

int wifi_getClientCount() {
    return WiFi.softAPgetStationNum();
}
