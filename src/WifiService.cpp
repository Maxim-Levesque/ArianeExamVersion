#include "../include/services/WifiService.h"
#include <WiFiManager.h>
#include <WiFi.h>

WifiService::WifiService(const char *apName, const char *apPassword, unsigned long apTimeoutSec, int skipButtonPin)
    : apName(apName),
      apPassword(apPassword),
      apTimeoutSec(apTimeoutSec),
      skipButtonPin(skipButtonPin),
      connected(false),
      bootPressStartMs(0)
{
}

void WifiService::begin()
{
    pinMode(0, INPUT_PULLUP);
    WiFiManager wm;
    wm.setConfigPortalBlocking(false);

    Serial.println("[WiFi] Connexion au reseau...");

    bool res = false;
    if (apPassword != nullptr && strlen(apPassword) > 0)
    {
        res = wm.autoConnect(apName, apPassword);
    }
    else
    {
        res = wm.autoConnect(apName);
    }

    if (!res && wm.getConfigPortalActive())
    {
        Serial.print("[WiFi] Portail actif : ");
        Serial.println(apName);

        unsigned long startMs = millis();
        while (wm.getConfigPortalActive() && (millis() - startMs < apTimeoutSec * 1000))
        {
            wm.process();
            yield();
        }

        if (wm.getConfigPortalActive())
        {
            wm.stopConfigPortal();
        }
    }

    if (WiFi.status() == WL_CONNECTED)
    {
        WiFi.setSleep(false);
        WiFi.setAutoReconnect(true);
        Serial.print("[WiFi] Connecte. IP : ");
        Serial.println(WiFi.localIP());
        connected = true;
    }
    else
    {
        Serial.println("[WiFi] Hors-ligne.");
        connected = false;
    }
}

void WifiService::update()
{
    connected = (WiFi.status() == WL_CONNECTED);

    if (digitalRead(0) == LOW)
    {
        if (bootPressStartMs == 0)
        {
            bootPressStartMs = millis();
        }
        else if (millis() - bootPressStartMs >= 1000)
        {
            Serial.println("[WiFi] Reinitialisation...");
            WiFiManager wm;
            wm.resetSettings();
            delay(300);
            ESP.restart();
        }
    }
    else
    {
        bootPressStartMs = 0;
    }
}

bool WifiService::isConnected() const
{
    return connected;
}
