#include "../include/services/BuzzerService.h"

BuzzerService::BuzzerService(int pin, int frequencyHz)
    : pin(pin),
      frequencyHz(frequencyHz),
      active(false),
      endMs(0)
{
}

void BuzzerService::begin()
{
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void BuzzerService::start(unsigned long durationMs)
{
    tone(pin, frequencyHz);
    active = true;
    endMs = millis() + durationMs;
}

void BuzzerService::update()
{
    if (active && millis() >= endMs)
    {
        noTone(pin);
        digitalWrite(pin, LOW);
        active = false;
    }
}

bool BuzzerService::isActive() const
{
    return active;
}
