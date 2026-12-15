#include "../include/outputs/MqttOutput.h"
#include "../include/services/JsonService.h"

MqttOutput::MqttOutput(MqttService &mqtt, SystemStateService &stateService)
    : mqtt(mqtt),
      stateService(stateService)
{
}

void MqttOutput::begin()
{
    // La connexion est geree par MqttService.
}

bool MqttOutput::send(const SensorData &data)
{
    String json = JsonService::observationToJson(data, stateService.getStateName());
    return mqtt.publishObservation(json);
}

String MqttOutput::getName() const
{
    return "MqttOutput";
}
