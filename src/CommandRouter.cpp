#include "../include/services/CommandRouter.h"
#include "../include/services/JsonService.h"
#include "../include/config/Config.h"

CommandRouter::CommandRouter(BuzzerService &buzzer)
    : buzzer(buzzer)
{
}

CommandResult CommandRouter::handleCommand(const String &payload)
{
    CommandResult result;
    result.command = "";
    result.success = false;
    result.message = "";
    result.timestamp = millis();

    String command;
    bool hasDuration = false;
    long duration = 0;

    if (!JsonService::parseCommand(payload, command, hasDuration, duration))
    {
        result.message = "JSON invalide";
        return result;
    }

    result.command = command;

    if (command != "buzzer")
    {
        result.message = "Commande inconnue";
        return result;
    }

    long duree = hasDuration ? duration : BUZZER_DEFAULT_DURATION_MS;

    if (duree <= 0 || duree > BUZZER_MAX_DURATION_MS)
    {
        result.message = "Duree invalide";
        return result;
    }

    buzzer.start((unsigned long)duree);
    result.success = true;
    result.message = "Buzzer active";
    return result;
}
