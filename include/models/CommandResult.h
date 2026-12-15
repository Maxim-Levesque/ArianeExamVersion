#pragma once

#include <Arduino.h>

// Resultat du traitement d'une commande recue (iteration 10).
// Sert a construire l'ACK publie sur le topic des acks.
struct CommandResult
{
    String command;
    bool success;
    String message;
    unsigned long timestamp;
};
