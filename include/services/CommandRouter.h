#pragma once

#include <Arduino.h>
#include "../models/CommandResult.h"
#include "BuzzerService.h"

// Analyse et validation des commandes recues (iteration 10).
// Une seule commande supportee : buzzer, duree optionnelle,
// entier positif, maximum defini dans Config.h.
class CommandRouter
{
private:
    BuzzerService &buzzer;

public:
    CommandRouter(BuzzerService &buzzer);

    CommandResult handleCommand(const String &payload);
};
