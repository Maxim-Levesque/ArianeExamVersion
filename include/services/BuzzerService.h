#pragma once

#include <Arduino.h>

// Buzzer non bloquant (iteration 10) : tone() demarre le son,
// update() l'arrete quand la duree est ecoulee, sans delay().
class BuzzerService
{
private:
    int pin;
    int frequencyHz;
    bool active;
    unsigned long endMs;

public:
    BuzzerService(int pin, int frequencyHz);

    void begin();
    void start(unsigned long durationMs);
    void update();
    bool isActive() const;
};
