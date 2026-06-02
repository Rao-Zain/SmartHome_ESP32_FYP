#ifndef CONFIG_H
#define CONFIG_H

// ==================== WiFi Configuration ====================
#define WIFI_SSID "SmartHome-ESP32"
#define WIFI_PASSWORD "home1234"
#define WIFI_CHANNEL 1
#define MAX_CONNECTIONS 4

// ==================== Pin Configuration ====================
// OLED Display (I2C)
#define OLED_SDA 8
#define OLED_SCL 9
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_ADDRESS 0x3C

// DHT11 Sensor
#define DHT_PIN 10
#define DHT_TYPE DHT11

// MQ-7 Gas Sensor (Analog)
#define MQ7_PIN 4

// Magnetic Door Sensor
#define DOOR_PIN 5

// Relay Pins (Active LOW)
#define RELAY_1_PIN 11
#define RELAY_2_PIN 12
#define RELAY_3_PIN 13
#define RELAY_4_PIN 14
#define NUM_RELAYS 4

// Buzzer (Piezo Speaker)
#define BUZZER_PIN 16
#define BUZZER_VOLUME 100  // Duty cycle % (0-255 for tone volume)

// Onboard RGB LED (WS2812 on GPIO 48 for ESP32-S3-DevKitM-1)
#define RGB_LED_PIN 48
#define RGB_LED_COUNT 1

// ==================== Sound Track Numbers ====================
// Mapped to different tone patterns for buzzer
//
// -- System --
#define SOUND_STARTUP          1   // Startup melody
// -- Door --
#define SOUND_DOOR_OPEN        2   // Double beep
#define SOUND_DOOR_CLOSE       3   // Single short beep
// -- Light 1 --
#define SOUND_LIGHT1_ON        4   // Rising tone
#define SOUND_LIGHT1_OFF       5   // Falling tone
// -- Light 2 --
#define SOUND_LIGHT2_ON        6   // Rising tone (higher)
#define SOUND_LIGHT2_OFF       7   // Falling tone (higher)
// -- Fan --
#define SOUND_FAN_ON           8   // Two-tone rising
#define SOUND_FAN_OFF          9   // Two-tone falling
// -- Appliance --
#define SOUND_APPLIANCE_ON    10   // Success chime
#define SOUND_APPLIANCE_OFF   11   // Power down tone
// -- Gas Alerts --
#define SOUND_GAS_WARNING     12   // Warning beep pattern
#define SOUND_GAS_DANGER      13   // Urgent siren pattern
// -- Temperature Alerts --
#define SOUND_TEMP_HIGH       14   // High pitch alarm
#define SOUND_TEMP_LOW        15   // Low pitch alert

#define SOUND_TOTAL_TRACKS    15

// Relay -> sound mapping (index 0-3, each has ON and OFF track)
#define RELAY_0_SOUND_ON   SOUND_LIGHT1_ON
#define RELAY_0_SOUND_OFF  SOUND_LIGHT1_OFF
#define RELAY_1_SOUND_ON   SOUND_LIGHT2_ON
#define RELAY_1_SOUND_OFF  SOUND_LIGHT2_OFF
#define RELAY_2_SOUND_ON   SOUND_FAN_ON
#define RELAY_2_SOUND_OFF  SOUND_FAN_OFF
#define RELAY_3_SOUND_ON   SOUND_APPLIANCE_ON
#define RELAY_3_SOUND_OFF  SOUND_APPLIANCE_OFF

// ==================== Thresholds ====================
#define GAS_WARNING_THRESHOLD  2000
#define GAS_DANGER_THRESHOLD   2500
#define TEMP_HIGH_THRESHOLD    40.0f   // Celsius
#define TEMP_LOW_THRESHOLD     5.0f    // Celsius

// ==================== Timing (ms) ====================
#define SENSOR_READ_INTERVAL       2000
#define DISPLAY_UPDATE_INTERVAL    3000
#define DISPLAY_PAGE_INTERVAL      4000
#define GAS_ALARM_REPEAT_INTERVAL  8000  // Repeat danger siren every 8s

// ==================== Relay Labels ====================
#define RELAY_1_LABEL "Light 1"
#define RELAY_2_LABEL "Light 2"
#define RELAY_3_LABEL "Fan"
#define RELAY_4_LABEL "Appliance"

#endif
