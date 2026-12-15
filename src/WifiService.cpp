#include "../include/services/WifiService.h"
#include <WiFi.h>

WifiService::WifiService(const char *ssid, const char *password, unsigned long reconnectIntervalMs)
    : ssid(ssid),
      password(password),
      reconnectIntervalMs(reconnectIntervalMs),
      lastAttemptMs(0)
{
}

void WifiService::begin()
{
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    lastAttemptMs = millis();
    Serial.println("[WiFi] Connexion en cours...");
}

void WifiService::update()
{
    if (WiFi.status() == WL_CONNECTED)
    {
        return;
    }

    if (millis() - lastAttemptMs >= reconnectIntervalMs)
    {
        lastAttemptMs = millis();
        Serial.println("[WiFi] Nouvelle tentative de connexion...");
        WiFi.disconnect();
        WiFi.begin(ssid, password);
    }
}

bool WifiService::isConnected() const
{
    return WiFi.status() == WL_CONNECTED;
}
