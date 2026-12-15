#pragma once

#include <Arduino.h>

// Connexion Wi-Fi via portail captif WiFiManager.
class WifiService
{
private:
    const char *apName;
    const char *apPassword;
    unsigned long apTimeoutSec;
    int skipButtonPin;
    bool connected;
    unsigned long bootPressStartMs;

public:
    WifiService(
        const char *apName = "Ariane-Config",
        const char *apPassword = nullptr,
        unsigned long apTimeoutSec = 60,
        int skipButtonPin = -1);

    void begin();
    void update();
    bool isConnected() const;
};
