#include "relays.h"
#include "config.h"
#include "sound_player.h"
#include <Preferences.h>

static const int relayPins[NUM_RELAYS] = {RELAY_1_PIN, RELAY_2_PIN, RELAY_3_PIN, RELAY_4_PIN};
static bool relayStates[NUM_RELAYS] = {false, false, false, false};
static Preferences prefs;

void relays_init() {
    for (int i = 0; i < NUM_RELAYS; i++) {
        pinMode(relayPins[i], OUTPUT);
        digitalWrite(relayPins[i], HIGH); // Active LOW: HIGH = OFF
    }

    relays_loadStates();

    for (int i = 0; i < NUM_RELAYS; i++) {
        digitalWrite(relayPins[i], relayStates[i] ? LOW : HIGH);
    }

    Serial.println("[Relays] Initialized");
}

void relays_toggle(int relayIndex) {
    if (relayIndex < 0 || relayIndex >= NUM_RELAYS) return;
    relayStates[relayIndex] = !relayStates[relayIndex];
    digitalWrite(relayPins[relayIndex], relayStates[relayIndex] ? LOW : HIGH);
    sound_playRelay(relayIndex, relayStates[relayIndex]);
    relays_saveStates();
}

void relays_setState(int relayIndex, bool state) {
    if (relayIndex < 0 || relayIndex >= NUM_RELAYS) return;
    if (relayStates[relayIndex] != state) {
        sound_playRelay(relayIndex, state);
    }
    relayStates[relayIndex] = state;
    digitalWrite(relayPins[relayIndex], state ? LOW : HIGH);
    relays_saveStates();
}

bool relays_getState(int relayIndex) {
    if (relayIndex < 0 || relayIndex >= NUM_RELAYS) return false;
    return relayStates[relayIndex];
}

int relays_getActiveCount() {
    int count = 0;
    for (int i = 0; i < NUM_RELAYS; i++) {
        if (relayStates[i]) count++;
    }
    return count;
}

void relays_saveStates() {
    prefs.begin("relays", false);
    for (int i = 0; i < NUM_RELAYS; i++) {
        String key = "r" + String(i);
        prefs.putBool(key.c_str(), relayStates[i]);
    }
    prefs.end();
}

void relays_loadStates() {
    prefs.begin("relays", true);
    for (int i = 0; i < NUM_RELAYS; i++) {
        String key = "r" + String(i);
        relayStates[i] = prefs.getBool(key.c_str(), false);
    }
    prefs.end();
    Serial.println("[Relays] States loaded from NVS");
}
