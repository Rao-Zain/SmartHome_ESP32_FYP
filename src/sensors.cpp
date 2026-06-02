#include "sensors.h"
#include "config.h"
#include "sound_player.h"
#include <DHT.h>

static DHT dht(DHT_PIN, DHT_TYPE);

static float temperature = 0.0;
static float humidity = 0.0;
static int gasLevel = 0;
static bool doorOpen = false;
static bool prevDoorOpen = false;
static bool prevGasWarning = false;
static bool prevGasDanger = false;
static bool prevTempHigh = false;
static bool prevTempLow = false;
static unsigned long lastReadTime = 0;

void sensors_init() {
    dht.begin();
    pinMode(MQ7_PIN, INPUT);
    pinMode(DOOR_PIN, INPUT_PULLUP);

    Serial.println("[Sensors] Initialized");
}

void sensors_update() {
    unsigned long now = millis();
    if (now - lastReadTime < SENSOR_READ_INTERVAL) {
        return;
    }
    lastReadTime = now;

    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (!isnan(t)) temperature = t;
    if (!isnan(h)) humidity = h;

    gasLevel = analogRead(MQ7_PIN);

    bool newDoorState = (digitalRead(DOOR_PIN) == HIGH);
    if (newDoorState != prevDoorOpen) {
        prevDoorOpen = newDoorState;
        doorOpen = newDoorState;
        sound_play(doorOpen ? SOUND_DOOR_OPEN : SOUND_DOOR_CLOSE);
    } else {
        doorOpen = newDoorState;
    }

    bool gasWarn = (gasLevel >= GAS_WARNING_THRESHOLD);
    bool gasDang = (gasLevel >= GAS_DANGER_THRESHOLD);
    if (gasDang && !prevGasDanger) {
        sound_play(SOUND_GAS_DANGER);
    } else if (gasWarn && !prevGasWarning) {
        sound_play(SOUND_GAS_WARNING);
    }
    prevGasWarning = gasWarn;
    prevGasDanger = gasDang;

    bool tempHigh = (temperature >= TEMP_HIGH_THRESHOLD);
    bool tempLow  = (temperature <= TEMP_LOW_THRESHOLD && temperature > 0);
    if (tempHigh && !prevTempHigh) {
        sound_play(SOUND_TEMP_HIGH);
    }
    if (tempLow && !prevTempLow) {
        sound_play(SOUND_TEMP_LOW);
    }
    prevTempHigh = tempHigh;
    prevTempLow = tempLow;
}

float sensors_getTemperature() {
    return temperature;
}

float sensors_getHumidity() {
    return humidity;
}

int sensors_getGasLevel() {
    return gasLevel;
}

bool sensors_isDoorOpen() {
    return doorOpen;
}

bool sensors_isGasWarning() {
    return gasLevel >= GAS_WARNING_THRESHOLD;
}

bool sensors_isGasDanger() {
    return gasLevel >= GAS_DANGER_THRESHOLD;
}
