#include "../include/services/MqttService.h"
#include "../include/services/JsonService.h"

MqttService *MqttService::instance = nullptr;

MqttService::MqttService(WifiService &wifi,
                         CommandRouter &router,
                         const char *host,
                         int port,
                         const char *clientId,
                         const char *username,
                         const char *password,
                         const char *topicObservations,
                         const char *topicCommands,
                         const char *topicAcks,
                         unsigned long reconnectIntervalMs)
    : wifi(wifi),
      router(router),
      host(host),
      port(port),
      clientId(clientId),
      username(username),
      password(password),
      topicObservations(topicObservations),
      topicCommands(topicCommands),
      topicAcks(topicAcks),
      reconnectIntervalMs(reconnectIntervalMs),
      lastAttemptMs(0),
      client(wifiClient)
{
    instance = this;
}

void MqttService::begin()
{
    client.setServer(host, port);
    client.setCallback(callbackTrampoline);
    client.setBufferSize(512);
}

void MqttService::update()
{
    if (!wifi.isConnected())
    {
        return;
    }

    if (!client.connected())
    {
        if (millis() - lastAttemptMs >= reconnectIntervalMs)
        {
            lastAttemptMs = millis();
            reconnect();
        }
        return;
    }

    client.loop();
}

void MqttService::reconnect()
{
    Serial.println("[MQTT] Tentative de connexion...");

    if (client.connect(clientId, username, password))
    {
        Serial.println("[MQTT] Connecte au broker.");
        client.subscribe(topicCommands);
        Serial.print("[MQTT] Abonne a : ");
        Serial.println(topicCommands);
    }
    else
    {
        Serial.print("[MQTT] Echec, code : ");
        Serial.println(client.state());
    }
}

bool MqttService::isConnected()
{
    return client.connected();
}

bool MqttService::publishObservation(const String &json)
{
    if (!client.connected())
    {
        return false;
    }
    return client.publish(topicObservations, json.c_str());
}

bool MqttService::publishAck(const String &json)
{
    if (!client.connected())
    {
        return false;
    }
    return client.publish(topicAcks, json.c_str());
}

void MqttService::callbackTrampoline(char *topic, byte *payload, unsigned int length)
{
    if (instance != nullptr)
    {
        instance->onMessage(topic, payload, length);
    }
}

void MqttService::onMessage(char *topic, byte *payload, unsigned int length)
{
    String message;
    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    Serial.print("[MQTT] Commande recue : ");
    Serial.println(message);

    CommandResult result = router.handleCommand(message);
    String ack = JsonService::ackToJson(result);
    publishAck(ack);

    Serial.print("[MQTT] ACK publie : ");
    Serial.println(ack);
}
