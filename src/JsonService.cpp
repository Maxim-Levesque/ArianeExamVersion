#include "../include/services/JsonService.h"
#include <ArduinoJson.h>
#include <math.h>

String JsonService::observationToJson(const SensorData &data, const String &stateName)
{
    JsonDocument doc;

    String source = data.getSource();
    String unit = data.getUnit();

    if (data.getType() == "temperature")
    {
        source = "dht22_temperature";
        unit = "°C";
    }
    else if (data.getType() == "humidity")
    {
        source = "dht22_humidity";
        unit = "%";
    }

    doc["source"] = source;
    doc["type"] = data.getType();
    doc["value"] = data.getValue();
    doc["unit"] = unit;
    doc["timestamp"] = data.getTimestamp();
    doc["state"] = stateName;

    String json;
    serializeJson(doc, json);
    return json;
}

String JsonService::ackToJson(const CommandResult &result)
{
    JsonDocument doc;

    doc["command"] = result.command;
    doc["success"] = result.success;
    doc["message"] = result.message;
    doc["timestamp"] = result.timestamp;

    String json;
    serializeJson(doc, json);
    return json;
}

bool JsonService::parseCommand(const String &payload,
                               String &command,
                               bool &hasDuration,
                               long &duration)
{
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (error)
    {
        return false;
    }

    if (!doc["command"].is<const char *>())
    {
        return false;
    }

    command = doc["command"].as<String>();

    hasDuration = !doc["duration"].isNull();
    duration = 0;

    if (hasDuration)
    {
        if (!doc["duration"].is<long>() && !doc["duration"].is<int>())
        {
            // duration presente mais pas un entier : valeur invalide
            duration = -1;
        }
        else
        {
            duration = doc["duration"].as<long>();
        }
    }

    return true;
}

String JsonService::buttonToJson(const ButtonData &data)
{
    JsonDocument doc;

    doc["count"] = data.count;
    doc["window_ms"] = data.windowMs;
    doc["rate_per_sec"] = roundf(data.ratePerSec * 100.0f) / 100.0f;
    doc["uptime_ms"] = data.uptimeMs;

    String json;
    serializeJson(doc, json);
    return json;
}

bool JsonService::parseDisplayMessage(const String &payload, String &outMessage)
{
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (error)
    {
        return false;
    }

    if (!doc["message"].is<const char *>())
    {
        return false;
    }

    String candidate = doc["message"].as<String>();
    candidate.trim();

    if (candidate.length() == 0)
    {
        return false;
    }

    outMessage = candidate;
    return true;
}
