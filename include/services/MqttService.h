#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "WifiService.h"
#include "CommandRouter.h"

// Connexion MQTT non bloquante (iterations 7 et 10).
// Publie les observations et les ACK, recoit les commandes.
class MqttService
{
private:
    WifiService &wifi;
    CommandRouter &router;

    const char *host;
    int port;
    const char *clientId;
    const char *username;
    const char *password;
    const char *topicObservations;
    const char *topicCommands;
    const char *topicAcks;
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
                const char *host,
                int port,
                const char *clientId,
                const char *username,
                const char *password,
                const char *topicObservations,
                const char *topicCommands,
                const char *topicAcks,
                unsigned long reconnectIntervalMs);

    void begin();
    void update();
    bool isConnected();
    bool publishObservation(const String &json);
    bool publishAck(const String &json);
};
