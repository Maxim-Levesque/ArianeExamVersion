/**
 * @file main.cpp
 * @brief Point d'entree de l'application Ariane, iterations 0 a 13.
 *
 * Station de capteurs DHT22 (temperature et humidite) avec :
 * - validation des donnees et gestion d'etat ACTIF, ALERTE, CRITIQUE,
 *   ERREUR selon l'humidite (iterations 0 a 6);
 * - publication MQTT des observations en JSON (iteration 7);
 * - reception de la commande buzzer et publication des ACK
 *   (iteration 10), buzzer non bloquant sur GPIO 17.
 *
 * Node-RED recoit, valide, route et enregistre dans InfluxDB
 * (iterations 8 et 9). Grafana affiche temperature, humidite et
 * etat du systeme. Tout est non bloquant, aucun delay() dans loop().
 *
 * Avant de compiler, remplir dans include/config/Config.h :
 * WIFI_SSID, WIFI_PASSWORD et MQTT_PASSWORD.
 */

#include <Arduino.h>

#include "../include/config/Config.h"
#include "../include/core/Application.h"
#include "../include/inputs/DhtInput.h"
#include "../include/outputs/SerialOutput.h"
#include "../include/outputs/OledOutput.h"
#include "../include/outputs/MqttOutput.h"
#include "../include/services/DisplayService.h"
#include "../include/services/SystemStateService.h"
#include "../include/services/WifiService.h"
#include "../include/services/MqttService.h"
#include "../include/services/BuzzerService.h"
#include "../include/services/CommandRouter.h"
#include "../include/services/ButtonService.h"
#include "../include/services/JsonService.h"
#include "../include/tasks/StatusLedTask.h"

SystemStateService stateService(
    HUMIDITY_ALERT_THRESHOLD,
    HUMIDITY_CRITICAL_THRESHOLD);

Application app(
    DIAGNOSTIC_INTERVAL_MS,
    stateService);

DhtInput dhtInput(
    "dht22",
    DHT_PIN,
    DHT_TYPE,
    DHT_INTERVAL_MS);

SerialOutput serialOutput;
DisplayService displayService;
OledOutput oledOutput(displayService);

WifiService wifiService(
    WIFI_AP_NAME,
    WIFI_AP_PASSWORD,
    WIFI_AP_TIMEOUT_SEC);

BuzzerService buzzerService(
    BUZZER_PIN,
    BUZZER_FREQUENCY_HZ);

CommandRouter commandRouter(buzzerService);

ButtonService buttonService(
    BUTTON_PIN,
    BUTTON_DEBOUNCE_MS,
    BUTTON_WINDOW_MS);

MqttService mqttService(
    wifiService,
    commandRouter,
    displayService,
    MQTT_HOST,
    MQTT_PORT,
    MQTT_CLIENT_ID,
    MQTT_USERNAME,
    MQTT_PASSWORD,
    MQTT_TOPIC_OBSERVATIONS,
    MQTT_TOPIC_COMMANDS,
    MQTT_TOPIC_ACKS,
    MQTT_TOPIC_BUTTON,
    MQTT_TOPIC_DISPLAY_MESSAGE,
    MQTT_RECONNECT_INTERVAL_MS);

MqttOutput mqttOutput(mqttService, stateService);

StatusLedTask statusLed(
    STATUS_LED_PIN,
    STATUS_LED_INTERVAL_MS);

void setup()
{
    Serial.begin(SERIAL_BAUD_RATE);

    app.addInput(&dhtInput);
    app.addOutput(&serialOutput);
    app.addOutput(&oledOutput);
    app.addOutput(&mqttOutput);

    wifiService.begin();
    buzzerService.begin();
    buttonService.begin();
    mqttService.begin();
    app.begin();
    statusLed.begin();

    Serial.println("Ariane démarrée !");
}

void loop()
{
    wifiService.update();
    mqttService.update();
    buzzerService.update();
    buttonService.update();

    if (buttonService.hasResult())
    {
        ButtonData data = buttonService.consumeResult();
        String json = JsonService::buttonToJson(data);
        if (mqttService.publishButton(json))
        {
            Serial.print("[MQTT] Bouton publie : ");
            Serial.println(json);
        }
    }

    app.update();
    statusLed.update();
}
