#pragma once

#include <Arduino.h>
#include "../models/ButtonData.h"

class ButtonService
{
private:
    int pin;
    unsigned long debounceMs;
    unsigned long windowMs;

    int lastState;
    unsigned long lastPress;
    unsigned long count;
    unsigned long startTime;

    bool ready;
    ButtonData data;

public:
    ButtonService(int pin, unsigned long debounceMs, unsigned long windowMs);

    void begin();
    void update();

    bool hasResult() const;
    ButtonData consumeResult();
};
