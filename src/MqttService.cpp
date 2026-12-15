#include "../include/services/MqttService.h"
#include "../include/services/JsonService.h"

MqttService *MqttService::instance = nullptr;

MqttService::MqttService(WifiService &wifi,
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
                         unsigned long reconnectIntervalMs)
    : wifi(wifi),
      router(router),
      displayService(displayService),
      host(host),
      port(port),
      clientId(clientId),
      username(username),
      password(password),
      topicObservations(topicObservations),
      topicCommands(topicCommands),
      topicAcks(topicAcks),
      topicButton(topicButton),
      topicDisplayMessage(topicDisplayMessage),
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
    client.setKeepAlive(60);
    client.setSocketTimeout(10);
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
    wifiClient.stop();

    String id = String(clientId) + "-" + WiFi.macAddress();

    Serial.print("[MQTT] Connexion a ");
    Serial.print(host);
    Serial.print(":");
    Serial.println(port);

    if (client.connect(id.c_str(), username, password))
    {
        Serial.println("[MQTT] Connecte au broker.");
        client.subscribe(topicCommands);
        client.subscribe(topicDisplayMessage);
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

bool MqttService::publishButton(const String &json)
{
    if (!client.connected())
    {
        return false;
    }
    return client.publish(topicButton, json.c_str());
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

    String topicStr(topic);

    if (topicStr == topicDisplayMessage)
    {
        Serial.print("[MQTT] Message OLED recu : ");
        Serial.println(message);

        String validatedMessage;
        if (JsonService::parseDisplayMessage(message, validatedMessage))
        {
            displayService.showRemoteMessage(validatedMessage);
            Serial.print("[OLED] Message valide affiche : ");
            Serial.println(validatedMessage);
        }
        else
        {
            Serial.println("[MQTT] Message OLED invalide ignore (dernier etat conserve).");
        }
        return;
    }

    Serial.print("[MQTT] Commande recue : ");
    Serial.println(message);

    CommandResult result = router.handleCommand(message);
    String ack = JsonService::ackToJson(result);
    publishAck(ack);

    Serial.print("[MQTT] ACK publie : ");
    Serial.println(ack);
}
