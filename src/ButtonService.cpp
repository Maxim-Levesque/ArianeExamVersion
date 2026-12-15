//Une partie de ce code provien de mon projet SmartTime 
#include "../include/services/ButtonService.h"

ButtonService::ButtonService(int pin, unsigned long debounceMs, unsigned long windowMs)
    : pin(pin),
      debounceMs(debounceMs),
      windowMs(windowMs),
      lastState(HIGH),
      lastPress(0),
      count(0),
      startTime(0),
      ready(false)
{
    data.count = 0;
    data.windowMs = windowMs;
    data.ratePerSec = 0;
    data.uptimeMs = 0;
}

void ButtonService::begin()
{
    pinMode(pin, INPUT_PULLUP);
    lastState = digitalRead(pin);
    startTime = millis();
    count = 0;
    ready = false;
}

void ButtonService::update()
{
    unsigned long now = millis();
    int state = digitalRead(pin);

    if (lastState == HIGH && state == LOW)
    {
        if (now - lastPress >= debounceMs)
        {
            lastPress = now;
            count++;
            Serial.print("[Bouton] Appuis : ");
            Serial.println(count);
        }
    }
    lastState = state;

    if (now - startTime >= windowMs)
    {
        data.count = count;
        data.windowMs = windowMs;
        data.ratePerSec = (float)count / (windowMs / 1000.0);
        data.uptimeMs = now;
        ready = true;

        Serial.print("[Bouton] Fin periode : ");
        Serial.print(data.count);
        Serial.print(" appuis (");
        Serial.print(data.ratePerSec, 2);
        Serial.println(" /s)");

        count = 0;
        startTime = now;
    }
}

bool ButtonService::hasResult() const
{
    return ready;
}

ButtonData ButtonService::consumeResult()
{
    ready = false;
    return data;
}
