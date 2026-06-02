#include "display.h"
#include "config.h"
#include "sensors.h"
#include "wifi_manager.h"
#include "relays.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 oled(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
static unsigned long lastPageSwitch = 0;
static int currentPage = 0;
static const int TOTAL_PAGES = 3;

// Drawing helpers
static void drawHeader(const char* title) {
    oled.fillRect(0, 0, 128, 12, SSD1306_WHITE);
    oled.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
    oled.setTextSize(1);
    oled.setCursor((128 - strlen(title) * 6) / 2, 2);
    oled.print(title);
    oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
}

static void drawProgressBar(int x, int y, int width, int height, int value, int maxVal, bool inverse) {
    int fillWidth = (value * width) / maxVal;
    if (fillWidth > width) fillWidth = width;
    if (inverse) {
        oled.fillRect(x, y, width, height, SSD1306_WHITE);
        oled.fillRect(x, y, width - fillWidth, height, SSD1306_BLACK);
    } else {
        oled.drawRect(x, y, width, height, SSD1306_WHITE);
        if (fillWidth > 0) oled.fillRect(x + 1, y + 1, fillWidth - 2, height - 2, SSD1306_WHITE);
    }
}

static void drawIconBox(int x, int y, int w, int h, bool active, const char* label) {
    if (active) {
        oled.fillRoundRect(x, y, w, h, 3, SSD1306_WHITE);
        oled.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
    } else {
        oled.drawRoundRect(x, y, w, h, 3, SSD1306_WHITE);
        oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
    }
    int textX = x + (w - strlen(label) * 6) / 2;
    oled.setCursor(textX, y + (h - 8) / 2);
    oled.print(label);
    oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
}

static void drawValueBox(int x, int y, int w, int h, const char* label, const char* value, bool alert) {
    if (alert) {
        oled.fillRoundRect(x, y, w, h, 2, SSD1306_WHITE);
        oled.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
    } else {
        oled.drawRoundRect(x, y, w, h, 2, SSD1306_WHITE);
        oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
    }
    oled.setTextSize(1);
    oled.setCursor(x + 2, y + 2);
    oled.print(label);
    oled.setTextSize(2);
    int valX = x + (w - strlen(value) * 12) / 2;
    oled.setCursor(valX, y + 14);
    oled.print(value);
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
}

void display_init() {
    Wire.begin(OLED_SDA, OLED_SCL);

    if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
        Serial.println("[Display] SSD1306 allocation failed!");
        return;
    }

    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);

    // Boot animation
    for (int i = 0; i <= 100; i += 10) {
        oled.clearDisplay();
        oled.setCursor(30, 20);
        oled.setTextSize(2);
        oled.print("SMART");
        oled.setCursor(20, 38);
        oled.print("HOME");
        oled.setTextSize(1);
        oled.setCursor(35, 55);
        oled.print("Booting...");
        drawProgressBar(14, 48, 100, 4, i, 100, false);
        oled.display();
        delay(50);
    }

    Serial.println("[Display] Initialized");
}

static void display_pageWifi() {
    drawHeader(" NETWORK ");

    oled.setTextSize(1);
    oled.setCursor(0, 16);
    oled.print("WiFi:");
    oled.setCursor(40, 16);
    oled.print(wifi_getSSID());

    oled.setCursor(0, 28);
    oled.print("IP:");
    oled.setCursor(24, 28);
    oled.print(wifi_getIP());

    oled.setCursor(0, 40);
    oled.print("Clients:");
    int clients = wifi_getClientCount();
    oled.setCursor(54, 40);
    oled.print(clients);

    // Signal strength indicator
    drawProgressBar(70, 40, 55, 8, clients * 20 + 10, 100, false);
}

static void display_pageSensors() {
    drawHeader(" SENSORS ");

    float temp = sensors_getTemperature();
    float hum = sensors_getHumidity();
    int gas = sensors_getGasLevel();

    // Temperature box
    char tempStr[8];
    sprintf(tempStr, "%.0f", temp);
    bool tempAlert = temp >= TEMP_HIGH_THRESHOLD || (temp > 0 && temp <= TEMP_LOW_THRESHOLD);
    drawValueBox(0, 14, 62, 28, "TEMP", tempStr, tempAlert);
    oled.setTextSize(1);
    oled.setCursor(50, 36);
    oled.print("C");

    // Humidity box
    char humStr[8];
    sprintf(humStr, "%.0f", hum);
    drawValueBox(66, 14, 62, 28, "HUM", humStr, false);
    oled.setTextSize(1);
    oled.setCursor(116, 36);
    oled.print("%");

    // Gas level with bar
    oled.setTextSize(1);
    oled.setCursor(0, 46);
    oled.print("Gas:");
    oled.setCursor(30, 46);
    oled.print(gas);
    int gasPercent = (gas * 100) / 3000;
    if (gasPercent > 100) gasPercent = 100;
    drawProgressBar(62, 46, 64, 8, gasPercent, 100, sensors_isGasDanger());

    // Door status
    oled.setCursor(0, 57);
    if (sensors_isDoorOpen()) {
        oled.print("[DOOR OPEN]");
    } else {
        oled.print("[Door OK]");
    }
}

static void display_pageRelays() {
    drawHeader(" DEVICES ");

    // 2x2 grid of relay status boxes
    drawIconBox(2, 14, 60, 22, relays_getState(0), "LIGHT 1");
    drawIconBox(66, 14, 60, 22, relays_getState(1), "LIGHT 2");
    drawIconBox(2, 40, 60, 22, relays_getState(2), "FAN");
    drawIconBox(66, 40, 60, 22, relays_getState(3), "APPLIANCE");
}

void display_update() {
    unsigned long now = millis();

    // Show gas danger on all pages immediately
    if (sensors_isGasDanger()) {
        oled.clearDisplay();
        oled.fillRect(0, 0, 128, 16, SSD1306_WHITE);
        oled.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
        oled.setTextSize(1);
        oled.setCursor(20, 4);
        oled.print("!! DANGER !!");

        oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
        oled.setTextSize(2);
        oled.setCursor(10, 22);
        oled.print("GAS");
        oled.setCursor(10, 42);
        oled.print("LEAK!");

        oled.setTextSize(1);
        oled.setCursor(70, 28);
        oled.print("Lvl:");
        oled.setCursor(70, 40);
        oled.print(sensors_getGasLevel());
        oled.display();
        return;
    }

    if (now - lastPageSwitch < DISPLAY_PAGE_INTERVAL) {
        return;
    }
    lastPageSwitch = now;

    oled.clearDisplay();

    switch (currentPage) {
        case 0: display_pageWifi(); break;
        case 1: display_pageSensors(); break;
        case 2: display_pageRelays(); break;
    }

    // Bottom status bar
    if (sensors_isGasWarning()) {
        oled.fillRect(0, 56, 128, 8, SSD1306_WHITE);
        oled.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
        oled.setCursor(20, 57);
        oled.print("GAS WARNING");
        oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
    } else if (sensors_isDoorOpen()) {
        oled.fillRect(0, 56, 128, 8, SSD1306_WHITE);
        oled.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
        oled.setCursor(30, 57);
        oled.print("DOOR OPEN");
        oled.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
    } else {
        // Page indicator dots
        for (int i = 0; i < TOTAL_PAGES; i++) {
            if (i == currentPage) {
                oled.fillCircle(58 + (i * 8), 60, 2, SSD1306_WHITE);
            } else {
                oled.drawCircle(58 + (i * 8), 60, 2, SSD1306_WHITE);
            }
        }
    }

    oled.display();

    currentPage = (currentPage + 1) % TOTAL_PAGES;
}
