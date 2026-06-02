#include "sound_player.h"
#include "config.h"
#include "sensors.h"
#include <Preferences.h>

// LEDC channel for buzzer (ESP32 Arduino 3.x API)
#define BUZZER_LEDC_CHANNEL 0
#define BUZZER_LEDC_FREQ    1000
#define BUZZER_LEDC_RES     8

static bool muted = false;
static int currentVolume = BUZZER_VOLUME;
static unsigned long lastPlayTime = 0;
static unsigned long lastGasAlarmTime = 0;
static const unsigned long MIN_PLAY_GAP = 300;
static Preferences soundPrefs;

// Per-relay ON/OFF sound tracks
static const int relaySoundOn[NUM_RELAYS]  = {RELAY_0_SOUND_ON,  RELAY_1_SOUND_ON,  RELAY_2_SOUND_ON,  RELAY_3_SOUND_ON};
static const int relaySoundOff[NUM_RELAYS] = {RELAY_0_SOUND_OFF, RELAY_1_SOUND_OFF, RELAY_2_SOUND_OFF, RELAY_3_SOUND_OFF};

static void loadSettings() {
    soundPrefs.begin("sound", true);
    currentVolume = soundPrefs.getInt("vol", BUZZER_VOLUME);
    muted = soundPrefs.getBool("mute", false);
    soundPrefs.end();
}

static void saveSettings() {
    soundPrefs.begin("sound", false);
    soundPrefs.putInt("vol", currentVolume);
    soundPrefs.putBool("mute", muted);
    soundPrefs.end();
}

// Tone patterns for different sounds (ESP32 Arduino 3.x LEDC API)
static void playTone(int freq, int duration) {
    if (!muted) {
        int duty = map(currentVolume, 0, 100, 0, 255);
        ledcWrite(BUZZER_PIN, duty);
        ledcWriteTone(BUZZER_PIN, freq);
        delay(duration);
        ledcWriteTone(BUZZER_PIN, 0);
    }
}

static void playStartup() {
    playTone(523, 150); delay(50);
    playTone(659, 150); delay(50);
    playTone(784, 150); delay(50);
    playTone(1047, 300);
}

static void playDoorOpen() {
    playTone(880, 100); delay(50);
    playTone(880, 200);
}

static void playDoorClose() {
    playTone(440, 150);
}

static void playLight1On() {
    playTone(600, 80); delay(30);
    playTone(800, 120);
}

static void playLight1Off() {
    playTone(800, 80); delay(30);
    playTone(600, 120);
}

static void playLight2On() {
    playTone(700, 80); delay(30);
    playTone(900, 120);
}

static void playLight2Off() {
    playTone(900, 80); delay(30);
    playTone(700, 120);
}

static void playFanOn() {
    playTone(400, 100); delay(50);
    playTone(600, 200);
}

static void playFanOff() {
    playTone(600, 100); delay(50);
    playTone(400, 200);
}

static void playApplianceOn() {
    playTone(1000, 100); delay(50);
    playTone(1200, 150); delay(50);
    playTone(1500, 200);
}

static void playApplianceOff() {
    playTone(1500, 100); delay(50);
    playTone(1200, 150); delay(50);
    playTone(800, 200);
}

static void playGasWarning() {
    for (int i = 0; i < 3; i++) {
        playTone(1000, 200); delay(100);
    }
}

static void playGasDanger() {
    for (int i = 0; i < 5; i++) {
        playTone(1500, 150); delay(50);
        playTone(800, 150); delay(50);
    }
}

static void playTempHigh() {
    for (int i = 0; i < 4; i++) {
        playTone(2000, 100); delay(50);
    }
}

static void playTempLow() {
    for (int i = 0; i < 3; i++) {
        playTone(300, 200); delay(100);
    }
}

void sound_init() {
    // ESP32 Arduino 3.x LEDC API
    ledcAttach(BUZZER_PIN, BUZZER_LEDC_FREQ, BUZZER_LEDC_RES);

    loadSettings();

    Serial.println("[Sound] Buzzer initialized");
    Serial.print("[Sound] Volume: ");
    Serial.print(currentVolume);
    Serial.println(muted ? "% (MUTED)" : "%");

    delay(200);
    sound_play(SOUND_STARTUP);
}

void sound_update() {
    if (muted) return;

    // Repeat gas danger siren periodically while danger persists
    if (sensors_isGasDanger()) {
        unsigned long now = millis();
        if (now - lastGasAlarmTime >= GAS_ALARM_REPEAT_INTERVAL) {
            lastGasAlarmTime = now;
            sound_play(SOUND_GAS_DANGER);
        }
    } else {
        lastGasAlarmTime = 0;
    }
}

void sound_play(int trackNumber) {
    if (trackNumber < 1 || trackNumber > SOUND_TOTAL_TRACKS) return;

    unsigned long now = millis();
    if (now - lastPlayTime < MIN_PLAY_GAP) {
        delay(MIN_PLAY_GAP - (now - lastPlayTime));
    }
    lastPlayTime = millis();

    switch (trackNumber) {
        case SOUND_STARTUP:       playStartup(); break;
        case SOUND_DOOR_OPEN:     playDoorOpen(); break;
        case SOUND_DOOR_CLOSE:    playDoorClose(); break;
        case SOUND_LIGHT1_ON:     playLight1On(); break;
        case SOUND_LIGHT1_OFF:    playLight1Off(); break;
        case SOUND_LIGHT2_ON:     playLight2On(); break;
        case SOUND_LIGHT2_OFF:    playLight2Off(); break;
        case SOUND_FAN_ON:        playFanOn(); break;
        case SOUND_FAN_OFF:       playFanOff(); break;
        case SOUND_APPLIANCE_ON:  playApplianceOn(); break;
        case SOUND_APPLIANCE_OFF: playApplianceOff(); break;
        case SOUND_GAS_WARNING:   playGasWarning(); break;
        case SOUND_GAS_DANGER:    playGasDanger(); break;
        case SOUND_TEMP_HIGH:     playTempHigh(); break;
        case SOUND_TEMP_LOW:      playTempLow(); break;
    }

    Serial.print("[Sound] Playing track ");
    Serial.println(trackNumber);
}

void sound_playRelay(int relayIndex, bool state) {
    if (relayIndex < 0 || relayIndex >= NUM_RELAYS) return;
    sound_play(state ? relaySoundOn[relayIndex] : relaySoundOff[relayIndex]);
}

void sound_setVolume(int volume) {
    if (volume < 0) volume = 0;
    if (volume > 100) volume = 100;
    currentVolume = volume;
    saveSettings();
    Serial.print("[Sound] Volume set to ");
    Serial.println(currentVolume);
}

int sound_getVolume() {
    return currentVolume;
}

void sound_setMute(bool m) {
    muted = m;
    saveSettings();
    Serial.print("[Sound] Mute ");
    Serial.println(muted ? "ON" : "OFF");
}

bool sound_isMuted() {
    return muted;
}

bool sound_isAvailable() {
    return true; // Buzzer is always available if hardware connected
}
