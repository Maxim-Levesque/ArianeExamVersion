#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "WifiService.h"
#include "CommandRouter.h"
#include "DisplayService.h"

// Connexion MQTT non bloquante (iterations 7, 10 et examen sommatif).
// Publie les observations, l'activite bouton et les ACK ; recoit les commandes et messages OLED.
class MqttService
{
private:
    WifiService &wifi;
    CommandRouter &router;
    DisplayService &displayService;

    const char *host;
    int port;
    const char *clientId;
    const char *username;
    const char *password;
    const char *topicObservations;
    const char *topicCommands;
    const char *topicAcks;
    const char *topicButton;
    const char *topicDisplayMessage;
    unsigned long reconnectIntervalMs;
    unsigned long lastAttemptMs;

    WiFiClient wifiClient;
    PubSubClient client;

    static MqttService *instance;
    static void callbackTrampoline(char *topic, byte *payload, unsigned int length);
    void onMessage(char *topic, byte *payload, unsigned int length);
    void reconnect();

public:
    MqttService(WifiService &wifi,
                CommandRouter &router,
                DisplayService &displayService,
                const char *host,
                int port,
                const char *clientId,
                const char *username,
                const char *password,
                const char *topicObservations,
                const char *topicCommands,
                const char *topicAcks,
                const char *topicButton,
                const char *topicDisplayMessage,
                unsigned long reconnectIntervalMs);

    void begin();
    void update();
    bool isConnected();
    bool publishObservation(const String &json);
    bool publishAck(const String &json);
    bool publishButton(const String &json);
};
