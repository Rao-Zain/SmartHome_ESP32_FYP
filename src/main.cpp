#include <Arduino.h>
#include "config.h"
#include "wifi_manager.h"
#include "sensors.h"
#include "relays.h"
#include "display.h"
#include "web_server.h"
#include "sound_player.h"
#include "rgb_led.h"

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println();
    Serial.println("================================");
    Serial.println("  ESP32-S3 Smart Home System");
    Serial.println("================================");

    rgbLed_init();
    sound_init();
    wifi_init();
    sensors_init();
    relays_init();
    display_init();
    webserver_init();

    Serial.println("[System] All modules initialized");
    Serial.println("================================");
}

void loop() {
    sensors_update();
    display_update();
    sound_update();
    rgbLed_update();
}