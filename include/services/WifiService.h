#pragma once

#include <Arduino.h>

// Connexion Wi-Fi non bloquante avec reconnexion periodique (iteration 7).
class WifiService
{
private:
    const char *ssid;
    const char *password;
    unsigned long reconnectIntervalMs;
    unsigned long lastAttemptMs;

public:
    WifiService(const char *ssid, const char *password, unsigned long reconnectIntervalMs);

    void begin();
    void update();
    bool isConnected() const;
};
