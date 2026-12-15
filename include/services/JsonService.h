#pragma once

#include <Arduino.h>
#include "../models/SensorData.h"
#include "../models/CommandResult.h"
#include "../models/ButtonData.h"

class JsonService
{
public:
    // Observation : {"source":"dht22_temperature","type":"temperature",
    // "value":23.5,"unit":"°C","timestamp":123456,"state":"ACTIF"}
    static String observationToJson(const SensorData &data, const String &stateName);

    // ACK : {"command":"buzzer","success":true,"message":"...","timestamp":123456}
    static String ackToJson(const CommandResult &result);
    
    static String buttonToJson(const ButtonData &data);

    // Lit une commande. Retourne false si le JSON est invalide.
    // hasDuration indique si le champ duration est present.
    static bool parseCommand(const String &payload,
                             String &command,
                             bool &hasDuration,
                             long &duration);

    // Valide un message destine a l'OLED : JSON valide, champ "message" string non vide.
    static bool parseDisplayMessage(const String &payload, String &outMessage);
};
