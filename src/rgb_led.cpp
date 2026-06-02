#include "rgb_led.h"
#include "config.h"
#include "sensors.h"
#include "relays.h"
#include <Adafruit_NeoPixel.h>

static Adafruit_NeoPixel pixel(RGB_LED_COUNT, RGB_LED_PIN, NEO_GRB + NEO_KHZ800);

// Blinking states
static bool blinkState = false;
static unsigned long lastBlinkTime = 0;
static const unsigned long BLINK_INTERVAL = 250; // Fast blink for danger
static const unsigned long SLOW_BLINK_INTERVAL = 800; // Slow blink for warning

void rgbLed_init() {
    pixel.begin();
    pixel.setBrightness(50); // 50/255 brightness
    pixel.show(); // Initialize off
    Serial.println("[RGB] LED initialized");
}

static uint32_t getStatusColor() {
    // Priority: Gas Danger > Gas Warning > Temperature Alert > Door > Normal

    unsigned long now = millis();

    // Gas Danger: Flashing RED (highest priority)
    if (sensors_isGasDanger()) {
        if (now - lastBlinkTime >= BLINK_INTERVAL) {
            lastBlinkTime = now;
            blinkState = !blinkState;
        }
        return blinkState ? pixel.Color(255, 0, 0) : pixel.Color(0, 0, 0);
    }

    // Gas Warning: Pulsing ORANGE
    if (sensors_isGasWarning()) {
        if (now - lastBlinkTime >= SLOW_BLINK_INTERVAL) {
            lastBlinkTime = now;
            blinkState = !blinkState;
        }
        return blinkState ? pixel.Color(255, 100, 0) : pixel.Color(50, 20, 0);
    }

    // Temperature High: RED steady
    float temp = sensors_getTemperature();
    if (temp >= TEMP_HIGH_THRESHOLD) {
        return pixel.Color(255, 50, 0);
    }

    // Temperature Low: BLUE
    if (temp > 0 && temp <= TEMP_LOW_THRESHOLD) {
        return pixel.Color(0, 100, 255);
    }

    // Door Open: YELLOW
    if (sensors_isDoorOpen()) {
        return pixel.Color(255, 255, 0);
    }

    // Active Relays indicator: GREEN with intensity based on count
    int activeRelays = relays_getActiveCount();
    if (activeRelays > 0) {
        int brightness = 50 + (activeRelays * 50); // 100, 150, 200, 250
        if (brightness > 255) brightness = 255;
        return pixel.Color(0, brightness, 0);
    }

    // Normal state: Dim GREEN (heartbeat)
    if (now - lastBlinkTime >= 2000) {
        lastBlinkTime = now;
        blinkState = !blinkState;
    }
    return blinkState ? pixel.Color(0, 20, 0) : pixel.Color(0, 10, 0);
}

void rgbLed_update() {
    pixel.setPixelColor(0, getStatusColor());
    pixel.show();
}
