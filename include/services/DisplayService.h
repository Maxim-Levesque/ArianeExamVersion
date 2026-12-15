#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include "../models/SensorData.h"

#define ICON_ACTIVITY_WIDTH 16
#define ICON_ACTIVITY_HEIGHT 16

class DisplayService
{
private:
    Adafruit_SSD1306 display;
    bool ready;
    bool hasValidMessage;
    String lastValidMessage;

public:
    DisplayService();

    void begin();
    bool isReady() const;

    void showMessage(const String &line1, const String &line2);
    void showObservation(const SensorData &data);
    void showRemoteMessage(const String &message);
};
