#pragma once

#define SERIAL_BAUD_RATE 115200

// Capteur DHT22 (iterations 2 a 6)
#define DHT_PIN 27
#define DHT_TYPE DHT22
#define DHT_INTERVAL_MS 2000

#define TEMPS_MIN -40
#define TEMPS_MAX 80
#define HUMIDITY_MIN 0
#define HUMIDITY_MAX 100

#define STATUS_LED_PIN 2
#define STATUS_LED_INTERVAL_MS 500
#define DIAGNOSTIC_INTERVAL_MS 10000

#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_ADDRESS 0x3C

// Seuils d'etat (iteration 6)
#define HUMIDITY_ALERT_THRESHOLD 60.0
#define HUMIDITY_CRITICAL_THRESHOLD 75.0

// Wi-Fi (iteration 7) : a remplir avec ton reseau 2,4 GHz
#define WIFI_SSID "A_REMPLIR"
#define WIFI_PASSWORD "A_REMPLIR"
#define WIFI_RECONNECT_INTERVAL_MS 5000

// MQTT (iterations 7 et 10)
#define MQTT_HOST "187.6.168.43"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "ariane-station01"
#define MQTT_USERNAME "ariane"
#define MQTT_PASSWORD "A_REMPLIR"
#define MQTT_RECONNECT_INTERVAL_MS 5000

#define MQTT_TOPIC_OBSERVATIONS "ariane/cgrdl/station01/observations"
#define MQTT_TOPIC_COMMANDS "ariane/cgrdl/station01/commands"
#define MQTT_TOPIC_ACKS "ariane/cgrdl/station01/acks"

// Buzzer (iteration 10)
#define BUZZER_PIN 17
#define BUZZER_FREQUENCY_HZ 2000
#define BUZZER_DEFAULT_DURATION_MS 1000
#define BUZZER_MAX_DURATION_MS 5000
